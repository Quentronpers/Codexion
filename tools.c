/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qdecross <qdecross@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 13:40:54 by qdecross          #+#    #+#             */
/*   Updated: 2026/04/23 10:12:13 by qdecross         ###   ########.fr       */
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
