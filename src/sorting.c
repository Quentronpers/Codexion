/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sorting.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qdecross <qdecross@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 08:36:59 by qdecross          #+#    #+#             */
/*   Updated: 2026/04/28 10:32:06 by qdecross         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "inc/codexion.h"
#include "inc/struct.h"

int	cmp_fifo(t_request *a, t_request *b)
{
	if (a->arrival_time < b->arrival_time)
	{
		return (1);
	}
	return (0);
}

int	cmp_edf(t_request *a, t_request *b)
{
	if (a->deadline < b->deadline)
	{
		return (1);
	}
	else if (a->deadline == b->deadline)
	{
		if (a->arrival_time < b->arrival_time)
			return (1);
	}
	return (0);
}

void	push_request(t_heap *heap, t_request new_req)
{
	size_t		current_idx;
	size_t		parent_idx;
	t_request	temp;

	current_idx = heap->queue_size;
	heap->req_tab[current_idx] = new_req;
	heap->queue_size++;
	while (current_idx > 0)
	{
		parent_idx = (current_idx - 1) / 2;
		if (heap->sorting(&heap->req_tab[current_idx],
				&heap->req_tab[parent_idx]) != 0)
		{
			temp = heap->req_tab[current_idx];
			heap->req_tab[current_idx] = heap->req_tab[parent_idx];
			heap->req_tab[parent_idx] = temp;
			current_idx = parent_idx;
		}
		else
			break ;
	}
}

t_request	pop_request(t_heap *heap)
{
	t_request	poped_request;

	poped_request = heap->req_tab[0];
	heap->req_tab[0] = heap->req_tab[1];
	heap->queue_size--;
	return (poped_request);
}
