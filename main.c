/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qdecross <qdecross@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 10:17:32 by qdecross          #+#    #+#             */
/*   Updated: 2026/04/28 07:57:09 by qdecross         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "coders/codexion.h"
#include "coders/struct.h"

static int	launch_simulation(t_data *data)
{
	size_t		i;
	pthread_t	monitor_thread;

	i = 0;
	while (i < data->rules->number_of_coders)
	{
		if (pthread_create(&data->coders[i].thread,
				NULL,
				&coder_routine,
				&data->coders[i]) != 0)
		{
			fprintf(stderr, "Error durring threads creation\n");
			return (1);
		}
		i++;
	}
	monitoring(data, &monitor_thread);
	pthread_join(monitor_thread, NULL);
	i = 0;
	while (i < data->rules->number_of_coders)
	{
		pthread_join(data->coders[i].thread, NULL);
		i++;
	}
	return (0);
}

static void	coders_initialisation(t_data *data)
{
	size_t	i;
	size_t	nb_coder;

	i = 0;
	nb_coder = data->rules->number_of_coders;
	while (i < nb_coder)
	{
		data->coders[i].coder_id = i + 1;
		pthread_mutex_init(&data->coders[i].time_lock, NULL);
		data->coders[i].left_dongle = &data->dongles[i];
		data->coders[i].right_dongle = &data->dongles[(i + 1) % nb_coder];
		data->coders[i].data = data;
		data->coders[i].last_compile_time = data->beginning_time;
		data->coders[i].nb_compilations = 0;
		i++;
	}
}

static int	data_initialisation(t_data *data, t_arguments *args)
{
	data->rules = args;
	data->coders = malloc(sizeof(t_coder) * args->number_of_coders);
	data->dongles = malloc(sizeof(t_dongle) * args->number_of_coders);
	if (!data->coders || !data->dongles)
		return (print_error("Memory allocation failed\n"));
	data->beginning_time = get_time_in_ms();
	pthread_mutex_init(&data->lock_print, NULL);
	pthread_mutex_init(&data->death_lock, NULL);
	return (0);
}


static int	data_dongle_initialisation(t_data *data)
{
	size_t	i;

	i = 0;
	while (i < data->rules->number_of_coders)
	{
		pthread_mutex_init(&data->dongles[i].lock, NULL);
		pthread_cond_init(&data->dongles[i].cond, NULL);
		data->dongles[i].is_available = 1;
		data->dongles[i].available_after = 0;
		data->dongles[i].wait_queue = malloc(sizeof(t_heap) * 1);
		if (!data->dongles[i].wait_queue)
			return (print_error("Memory allocation failed\n"));
		data->dongles[i].wait_queue->req_tab = malloc(sizeof(t_request) * 2);
		if (!data->dongles[i].wait_queue->req_tab)
			return (print_error("Memory allocation failed\n"));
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

int	main(int argc, char **argv)
{
	t_arguments		args;
	t_data			data;

	struct_initializer(&args, sizeof(t_arguments));
	struct_initializer(&data, sizeof(t_data));
	if (parsing(argc, argv, &args) != 0)
		return (1);
	if (data_initialisation(&data, &args) != 0
		|| data_dongle_initialisation(&data) != 0)
		return (1);
	coders_initialisation(&data);
	if (launch_simulation(&data) != 0)
	{
		clean_simulation(&data);
		return (1);
	}
	clean_simulation(&data);
	return (0);
}
