/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qdecross <qdecross@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 13:54:47 by qdecross          #+#    #+#             */
/*   Updated: 2026/04/23 16:06:48 by qdecross         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "coders/codexion.h"
#include "coders/struct.h"

static void	action_compile(t_coder *coder)
{
	pthread_mutex_lock(&coder->time_lock);
	coder->last_compile_time = get_time_in_ms();
	coder->nb_compilations += 1;
	pthread_mutex_unlock(&coder->time_lock);
	printf("Coder [%zu] is compiling\n", coder->coder_id);
	usleep(coder->data->rules->time_to_compile * 1000);
}

static void	action_debug(t_coder *coder)
{
	printf("Coder [%zu] is debugging\n", coder->coder_id);
	usleep(coder->data->rules->time_to_debug * 1000);
}

static void	action_refactor(t_coder *coder)
{
	printf("Coder [%zu] is refactoring\n", coder->coder_id);
	usleep(coder->data->rules->time_to_refactor * 1000);
}

static void	take_dongle(t_coder *coder)
{
	if (coder->coder_id % 2 == 0)
	{
		pthread_mutex_lock(coder->right_dongle);
		printf("Coder [%zu] took his right dongle\n", coder->coder_id);
		pthread_mutex_lock(coder->left_dongle);
		printf("Coder [%zu] took his left dongle\n", coder->coder_id);
	}
	else
	{
		pthread_mutex_lock(coder->left_dongle);
		printf("Coder [%zu] took his left dongle\n", coder->coder_id);
		pthread_mutex_lock(coder->right_dongle);
		printf("Coder [%zu] took his right dongle\n", coder->coder_id);
	}
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	while (1)
	{
		take_dongle(coder);
		action_compile(coder);
		pthread_mutex_unlock(coder->left_dongle);
		printf("Coder [%zu] freed his left dongle\n", coder->coder_id);
		pthread_mutex_unlock(coder->right_dongle);
		printf("Coder [%zu] freed his right dongle\n", coder->coder_id);
		action_debug(coder);
		action_refactor(coder);
	}
	return (NULL);
}
