/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qdecross <qdecross@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 10:17:32 by qdecross          #+#    #+#             */
/*   Updated: 2026/04/23 11:36:35 by qdecross         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "coders/codexion.h"
#include "coders/struct.h"

void	data_mutex_initialisation(t_data *data)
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
	size_t			i;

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
	return (0);
}
