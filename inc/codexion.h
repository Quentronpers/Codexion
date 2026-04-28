/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qdecross <qdecross@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 10:17:37 by qdecross          #+#    #+#             */
/*   Updated: 2026/04/27 14:10:58 by qdecross         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <stdio.h>
# include <string.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>
# include "struct.h"

int			parsing(int argc, char **argv, t_arguments *args);
void		struct_initializer(void *s, size_t n);
size_t		get_time_in_ms(void);
size_t		check_death(t_data *data);
void		print_action(t_coder *coder, char *action);
void		*coder_routine(void *arg);
int			monitoring(t_data *data, pthread_t *monitor_thread);
void		release_dongle(t_coder *coder, t_dongle *dongle);
void		acquire_dongle(t_coder *coder, t_dongle *dongle);
int			cmp_fifo(t_request *a, t_request *b);
int			cmp_edf(t_request *a, t_request *b);
int			print_error(char *error);
t_request	pop_request(t_heap *heap);
void		push_request(t_heap *heap, t_request new_req);
void		clean_simulation(t_data *data);

#endif