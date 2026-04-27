/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_tools.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qdecross <qdecross@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 14:12:18 by qdecross          #+#    #+#             */
/*   Updated: 2026/04/27 13:51:02 by qdecross         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "coders/codexion.h"
#include "coders/struct.h"

static void	sleep_type(t_coder *coder, t_dongle *dongle)
{
	if (dongle->is_available != 1
		|| coder->coder_id != dongle->wait_queue->req_tab[0].coder_id)
		pthread_cond_wait(&dongle->cond, &dongle->lock);
	else
	{
		pthread_mutex_unlock(&dongle->lock);
		usleep(500);
		pthread_mutex_lock(&dongle->lock);
	}
}

void	release_dongle(t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->lock);
	dongle->is_available = 1;
	dongle->available_after = get_time_in_ms()
		+ coder->data->rules->dongle_cooldown;
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->lock);
}

void	acquire_dongle(t_coder *coder, t_dongle *dongle)
{
	t_request	my_request;

	my_request.coder_id = coder->coder_id;
	my_request.arrival_time = get_time_in_ms();
	my_request.deadline = coder->last_compile_time
		+ coder->data->rules->time_to_burnout;
	pthread_mutex_lock(&dongle->lock);
	push_request(dongle->wait_queue, my_request);
	while (1)
	{
		if (check_death(coder->data))
		{
			pthread_mutex_unlock(&dongle->lock);
			return ;
		}
		if (dongle->is_available == 1
			&& get_time_in_ms() > dongle->available_after
			&& coder->coder_id == dongle->wait_queue->req_tab[0].coder_id)
			break ;
		sleep_type(coder, dongle);
	}
	pop_request(dongle->wait_queue);
	dongle->is_available = 0;
	pthread_mutex_unlock(&dongle->lock);
}
