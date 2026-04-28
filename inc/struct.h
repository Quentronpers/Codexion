/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   struct.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qdecross <qdecross@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 11:35:52 by qdecross          #+#    #+#             */
/*   Updated: 2026/04/27 10:47:01 by qdecross         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STRUCT_H
# define STRUCT_H

# include <pthread.h>

typedef struct s_arguments
{
	size_t	number_of_coders;
	size_t	time_to_burnout;
	size_t	time_to_compile;
	size_t	time_to_debug;
	size_t	time_to_refactor;
	size_t	number_of_compiles_required;
	size_t	dongle_cooldown;
	char	*scheduler;
}	t_arguments;

typedef struct s_request
{
	size_t	coder_id;
	size_t	arrival_time;
	size_t	deadline;
}	t_request;

typedef struct s_heap
{
	t_request	*req_tab;
	size_t		queue_size;
	size_t		max_queue_size;
	int			(*sorting)(t_request*, t_request*);
}	t_heap;

typedef struct s_dongle
{
	pthread_mutex_t	lock;
	size_t			available_after;
	t_heap			*wait_queue;
	pthread_cond_t	cond;
	size_t			is_available;
}	t_dongle;

typedef struct s_coder
{
	size_t			coder_id;
	pthread_t		thread;
	size_t			nb_compilations;
	size_t			last_compile_time;
	pthread_mutex_t	time_lock;
	t_dongle		*left_dongle;
	t_dongle		*right_dongle;
	struct s_data	*data;
}	t_coder;

typedef struct s_data
{
	t_arguments		*rules;
	size_t			beginning_time;
	size_t			is_dead;
	pthread_mutex_t	lock_print;
	pthread_mutex_t	death_lock;
	t_dongle		*dongles;
	t_coder			*coders;
}	t_data;


#endif