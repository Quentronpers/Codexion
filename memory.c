/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   memory.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qdecross <qdecross@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 14:09:00 by qdecross          #+#    #+#             */
/*   Updated: 2026/04/27 14:10:01 by qdecross         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "coders/codexion.h"
#include "coders/struct.h"

void	clean_simulation(t_data *data)
{
	size_t	i;

	if (!data)
		return ;
	i = 0;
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
	pthread_mutex_destroy(&data->lock_print);
	pthread_mutex_destroy(&data->death_lock);
	if (data->coders)
		free(data->coders);
	if (data->dongles)
		free(data->dongles);
}
