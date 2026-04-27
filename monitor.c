/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qdecross <qdecross@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 15:31:49 by qdecross          #+#    #+#             */
/*   Updated: 2026/04/27 13:53:14 by qdecross         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "coders/codexion.h"
#include "coders/struct.h"

static int	is_finished(t_data *data, size_t finished_coders)
{
	size_t	i;

	i = 0;
	if (finished_coders == data->rules->number_of_coders)
	{
		pthread_mutex_lock(&data->death_lock);
		data->is_dead = 1;
		pthread_mutex_unlock(&data->death_lock);
		printf("Simulation finished: All coders reached the target.\n");
		while (i < data->rules->number_of_coders)
		{
			pthread_cond_broadcast(&data->dongles[i].cond);
			i++;
		}
		return (1);
	}
	return (0);
}

static int	burnout_check(t_data *data, size_t i)
{
	size_t	j;

	j = 0;
	if (get_time_in_ms() - data->coders[i].last_compile_time
		>= data->rules->time_to_burnout)
	{
		print_action(&data->coders[i], "died");
		pthread_mutex_lock(&data->death_lock);
		data->is_dead = 1;
		pthread_mutex_unlock(&data->death_lock);
		pthread_mutex_unlock(&data->coders[i].time_lock);
		while (j < data->rules->number_of_coders)
		{
			pthread_cond_broadcast(&data->dongles[j].cond);
			j++;
		}
		return (1);
	}
	return (0);
}

static void	*monitor_routine(void *arg)
{
	size_t	i;
	size_t	finished_coders;
	t_data	*data;

	data = (t_data *)arg;
	while (1)
	{
		i = 0;
		finished_coders = 0;
		while (i < data->rules->number_of_coders)
		{
			pthread_mutex_lock(&data->coders[i].time_lock);
			if (data->coders[i].nb_compilations
				>= data->rules->number_of_compiles_required)
				finished_coders++;
			if (burnout_check(data, i) != 0)
				return (NULL);
			pthread_mutex_unlock(&data->coders[i].time_lock);
			i++;
		}
		if (is_finished(data, finished_coders) != 0)
			return (NULL);
		usleep(500);
	}
	return (NULL);
}

int	monitoring(t_data *data, pthread_t *monitor_thread)
{
	if (pthread_create(monitor_thread,
			NULL,
			&monitor_routine,
			data) != 0)
	{
		fprintf(stderr, "Error durring monitor threads creation\n");
		return (1);
	}
	return (0);
}
