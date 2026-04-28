/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qdecross <qdecross@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 13:54:47 by qdecross          #+#    #+#             */
/*   Updated: 2026/04/28 10:32:06 by qdecross         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "inc/codexion.h"
#include "inc/struct.h"

static void	action_compile(t_coder *coder)
{
	pthread_mutex_lock(&coder->time_lock);
	coder->last_compile_time = get_time_in_ms();
	coder->nb_compilations += 1;
	pthread_mutex_unlock(&coder->time_lock);
	print_action(coder, "is compiling");
	usleep(coder->data->rules->time_to_compile * 1000);
}

static void	action_debug(t_coder *coder)
{
	print_action(coder, "is debugging");
	usleep(coder->data->rules->time_to_debug * 1000);
}

static void	action_refactor(t_coder *coder)
{
	print_action(coder, "is refactoring");
	usleep(coder->data->rules->time_to_refactor * 1000);
}

static void	take_dongle(t_coder *coder)
{
	if (coder->coder_id % 2 == 0)
	{
		acquire_dongle(coder, coder->right_dongle);
		print_action(coder, "has taken a dongle");
		acquire_dongle(coder, coder->left_dongle);
		print_action(coder, "has taken a dongle");
	}
	else
	{
		acquire_dongle(coder, coder->left_dongle);
		print_action(coder, "has taken a dongle");
		acquire_dongle(coder, coder->right_dongle);
		print_action(coder, "has taken a dongle");
	}
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	if (coder->coder_id % 2 == 0)
		usleep(1000);
	while (!check_death(coder->data))
	{
		take_dongle(coder);
		action_compile(coder);
		release_dongle(coder, coder->left_dongle);
		release_dongle(coder, coder->right_dongle);
		action_debug(coder);
		action_refactor(coder);
	}
	return (NULL);
}
