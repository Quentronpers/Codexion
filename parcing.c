/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parcing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qdecross <qdecross@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 10:40:38 by qdecross          #+#    #+#             */
/*   Updated: 2026/04/22 15:52:45 by qdecross         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "coders/codexion.h"
#include "coders/struct.h"

static int	parsing_int(int ac, char **av)
{
	int	i;
	int	j;

	i = 1;
	while (i < (ac - 1))
	{
		j = 0;
		if (av[i][j] == '\0')
			return (1);
		while (av[i][j])
		{
			while (av[i][j] == ' ')
				j++;
			while (av[i][j] == '+')
				j++;
			if ((av[i][j] < '0') || (av[i][j] > '9'))
				return (1);
			while ((av[i][j] >= '0') && (av[i][j] <= '9'))
				j++;
			if (av[i][j])
				return (1);
		}
		i++;
	}
	return (0);
}

static int	parsing_scheduler(char *scheduler)
{
	if (strcmp(scheduler, "fifo") != 0 && strcmp(scheduler, "edf") != 0)
		return (1);
	return (0);
}

static int	args_filler(char **av, t_arguments *args)
{
	args->number_of_coders = atoi(av[1]);
	args->time_to_burnout = atoi(av[2]);
	args->time_to_compile = atoi(av[3]);
	args->time_to_debug = atoi(av[4]);
	args->time_to_refactor = atoi(av[5]);
	args->number_of_compiles_required = atoi(av[6]);
	args->dongle_cooldown = atoi(av[7]);
	args->scheduler = av[8];
	if (args->number_of_coders == 0
		|| args->time_to_burnout == 0
		|| args->time_to_compile == 0
		|| args->time_to_debug == 0
		|| args->time_to_refactor == 0
		|| args->number_of_compiles_required == 0
		|| args->dongle_cooldown == 0)
		return (1);
	return (0);
}

int	parsing(int ac, char **av, t_arguments *args)
{
	if (ac != 9)
	{
		fprintf(stderr, "Wrong number of arguments");
		return (1);
	}
	else if (parsing_int(ac, av) != 0)
	{
		fprintf(stderr, "All arguments except Scheduler must be numbers");
		return (1);
	}
	else if (parsing_scheduler(av[8]) != 0)
	{
		fprintf(stderr, "Scheduler must be 'fifo' or 'edf'");
		return (1);
	}
	else if (args_filler(av, args) != 0)
	{
		fprintf(stderr, "All numbers must be positivs and greater than 0");
		return (1);
	}
	return (0);
}
