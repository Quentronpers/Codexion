/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qdecross <qdecross@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 10:17:32 by qdecross          #+#    #+#             */
/*   Updated: 2026/04/23 13:49:22 by qdecross         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "coders/codexion.h"
#include "coders/struct.h"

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
		i++;
	}
}

static void	data_mutex_initialisation(t_data *data)
{
	size_t	i;

	i = 0;
	pthread_mutex_init(&data->lock_print, NULL);
	while (i < data->rules->number_of_coders)
	{
		pthread_mutex_init(&data->dongles[i], NULL);
		i++;
	}
}

int	main(int argc, char **argv)
{
	t_arguments		args;
	t_data			data;

	struct_initializer(&args, sizeof(t_arguments));
	struct_initializer(&data, sizeof(t_data));
	if (parsing(argc, argv, &args) != 0)
		return (1);
	data.rules = &args;
	data.coders = malloc(sizeof(t_coder) * args.number_of_coders);
	data.dongles = malloc(sizeof(pthread_mutex_t) * args.number_of_coders);
	if (!data.coders || !data.dongles)
	{
		fprintf(stderr, "Memory allocation failed\n");
		return (1);
	}
	data_mutex_initialisation(&data);
	coders_initialisation(&data);
	return (0);
}
