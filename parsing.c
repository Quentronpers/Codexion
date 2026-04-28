/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qdecross <qdecross@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 10:40:38 by qdecross          #+#    #+#             */
/*   Updated: 2026/04/28 09:30:10 by qdecross         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "coders/codexion.h"
#include "coders/struct.h"

static int	safe_atoi(const char *str, size_t *result)
{
	size_t	res;
	size_t	i;
	size_t	max_val;

	res = 0;
	i = 0;
	max_val = (size_t)-1;
	while (str[i] >= '0' && str[i] <= '9')
	{
		if (res > (max_val - (str[i] - '0')) / 10)
			return (1);
		res = (res * 10) + (str[i] - '0');
		i++;
	}
	*result = res;
	return (0);
}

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
	if (safe_atoi(av[1], &args->number_of_coders) != 0
		|| safe_atoi(av[2], &args->time_to_burnout) != 0
		|| safe_atoi(av[3], &args->time_to_compile) != 0
		|| safe_atoi(av[4], &args->time_to_debug) != 0
		|| safe_atoi(av[5], &args->time_to_refactor) != 0
		|| safe_atoi(av[6], &args->number_of_compiles_required) != 0
		|| safe_atoi(av[7], &args->dongle_cooldown) != 0)
		return (1);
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
		fprintf(stderr, "Numbers must be greater than 0, and fit in size_t");
		return (1);
	}
	return (0);
}
