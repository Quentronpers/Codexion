/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   memory.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qdecross <qdecross@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 14:09:00 by qdecross          #+#    #+#             */
/*   Updated: 2026/04/29 09:31:34 by qdecross         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "inc/codexion.h"
#include "inc/struct.h"

int	data_initialisation(t_data *data, t_arguments *args)
{
	data->rules = args;
	data->coders = malloc(sizeof(t_coder) * args->number_of_coders);
	data->dongles = malloc(sizeof(t_dongle) * args->number_of_coders);
	if (!data->coders || !data->dongles)
		return (print_error("Memory allocation failed\n"));
	struct_initializer(data->coders, sizeof(t_coder) * args->number_of_coders);
	struct_initializer(data->dongles,
		sizeof(t_dongle) * args->number_of_coders);
	data->beginning_time = get_time_in_ms();
	pthread_mutex_init(&data->lock_print, NULL);
	pthread_mutex_init(&data->death_lock, NULL);
	return (0);
}

int	data_dongle_initialisation(t_data *data, size_t i)
{
	while (i < data->rules->number_of_coders)
	{
		pthread_mutex_init(&data->dongles[i].lock, NULL);
		pthread_cond_init(&data->dongles[i].cond, NULL);
		data->dongles[i].is_available = 1;
		data->dongles[i].available_after = 0;
		data->dongles[i].wait_queue = malloc(sizeof(t_heap) * 1);
		if (!data->dongles[i].wait_queue)
			return (print_error("Memory allocation failed\n"));
		struct_initializer(data->dongles[i].wait_queue, sizeof(t_heap));
		data->dongles[i].wait_queue->req_tab = malloc(sizeof(t_request) * 2);
		if (!data->dongles[i].wait_queue->req_tab)
			return (print_error("Memory allocation failed\n"));
		struct_initializer(data->dongles[i].wait_queue->req_tab,
			sizeof(t_request) * 2);
		data->dongles[i].wait_queue->queue_size = 0;
		data->dongles[i].wait_queue->max_queue_size = 2;
		if (strcmp(data->rules->scheduler, "fifo") == 0)
			data->dongles[i].wait_queue->sorting = cmp_fifo;
		else
			data->dongles[i].wait_queue->sorting = cmp_edf;
		i++;
	}
	return (0);
}

static void	cleaning_loop(t_data *data, size_t i)
{
	while (i < data->rules->number_of_coders)
	{
		pthread_mutex_destroy(&data->coders[i].time_lock);
		pthread_mutex_destroy(&data->dongles[i].lock);
		pthread_cond_destroy(&data->dongles[i].cond);
		if (data->dongles[i].wait_queue)
		{
			if (data->dongles[i].wait_queue->req_tab)
				free(data->dongles[i].wait_queue->req_tab);
			free(data->dongles[i].wait_queue);
		}
		i++;
	}
}

void	clean_simulation(t_data *data)
{
	size_t	i;

	if (!data)
		return ;
	i = 0;
	if (data->coders && data->dongles)
	{
		cleaning_loop(data, i);
	}
	pthread_mutex_destroy(&data->lock_print);
	pthread_mutex_destroy(&data->death_lock);
	if (data->coders)
		free(data->coders);
	if (data->dongles)
		free(data->dongles);
}
