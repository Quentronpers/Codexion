/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qdecross <qdecross@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 15:31:49 by qdecross          #+#    #+#             */
/*   Updated: 2026/04/24 10:29:40 by qdecross         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "coders/codexion.h"
#include "coders/struct.h"

static void	*monitor_routine(void *arg)
{
	size_t	i;
	t_data	*data;

	data = (t_data *)arg;
	i = 0;
	while (1)
	{
		pthread_mutex_lock(&data->coders[i].time_lock);
		if (get_time_in_ms() - data->coders[i].last_compile_time
			>= data->rules->time_to_burnout)
		{
			printf("Coder [%zu] is burning out\n", data->coders[i].coder_id);
			pthread_mutex_lock(&data->death_lock);
			data->is_dead = 1;
			pthread_mutex_unlock(&data->death_lock);
			pthread_mutex_unlock(&data->coders[i].time_lock);
			return (NULL);
		}
		pthread_mutex_unlock(&data->coders[i].time_lock);
		i++;
		if (i == data->rules->number_of_coders)
			i = 0;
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
