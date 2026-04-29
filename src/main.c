/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qdecross <qdecross@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 10:17:32 by qdecross          #+#    #+#             */
/*   Updated: 2026/04/29 09:30:17 by qdecross         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "inc/codexion.h"
#include "inc/struct.h"

static void	stop_and_join_threads(t_data *data, size_t count)
{
	size_t	j;

	pthread_mutex_lock(&data->death_lock);
	data->is_dead = 1;
	pthread_mutex_unlock(&data->death_lock);
	j = 0;
	while (j < data->rules->number_of_coders)
	{
		pthread_cond_broadcast(&data->dongles[j].cond);
		j++;
	}
	j = 0;
	while (j < count)
	{
		pthread_join(data->coders[j].thread, NULL);
		j++;
	}
}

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
			stop_and_join_threads(data, i);
			return (1);
		}
		i++;
	}
	if (monitoring(data, &monitor_thread) != 0)
	{
		stop_and_join_threads(data, i);
		return (1);
	}
	pthread_join(monitor_thread, NULL);
	stop_and_join_threads(data, i);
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

int	main(int argc, char **argv)
{
	t_arguments		args;
	t_data			data;
	size_t			i;

	i = 0;
	struct_initializer(&args, sizeof(t_arguments));
	struct_initializer(&data, sizeof(t_data));
	if (parsing(argc, argv, &args) != 0)
		return (1);
	if (data_initialisation(&data, &args) != 0
		|| data_dongle_initialisation(&data, i) != 0)
	{
		clean_simulation(&data);
		return (1);
	}
	coders_initialisation(&data);
	if (launch_simulation(&data) != 0)
	{
		clean_simulation(&data);
		return (1);
	}
	clean_simulation(&data);
	return (0);
}
