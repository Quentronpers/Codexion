/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qdecross <qdecross@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 13:40:54 by qdecross          #+#    #+#             */
/*   Updated: 2026/04/27 10:51:00 by qdecross         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "coders/codexion.h"
#include "coders/struct.h"

void	struct_initializer(void *s, size_t n)
{
	unsigned char	*tmp;

	tmp = (unsigned char *) s;
	while (n > 0)
	{
		*(tmp++) = 0;
		n--;
	}
}

size_t	get_time_in_ms(void)
{
	struct timeval	timestamp;
	size_t			formatted_time;

	gettimeofday(&timestamp, NULL);
	formatted_time = (timestamp.tv_sec * 1000) + (timestamp.tv_usec / 1000);
	return (formatted_time);
}

size_t	check_death(t_data *data)
{
	size_t	status;

	pthread_mutex_lock(&data->death_lock);
	status = data->is_dead;
	pthread_mutex_unlock(&data->death_lock);
	return (status);
}

void	print_action(t_coder *coder, char *action)
{
	size_t	time_passed;

	time_passed = 0;
	pthread_mutex_lock(&coder->data->lock_print);
	if (check_death(coder->data) == 0)
	{
		time_passed = get_time_in_ms() - coder->data->beginning_time;
		printf("%zums - Coder [%zu] %s\n", time_passed, coder->coder_id,
			action);
	}
	pthread_mutex_unlock(&coder->data->lock_print);
}

int	print_error(char *error)
{
	fprintf(stderr, "%s", error);
	return (1);
}
