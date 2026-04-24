/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qdecross <qdecross@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 10:17:37 by qdecross          #+#    #+#             */
/*   Updated: 2026/04/24 11:11:20 by qdecross         ###   ########.fr       */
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

int		parsing(int argc, char **argv, t_arguments *args);
void	struct_initializer(void *s, size_t n);
size_t	get_time_in_ms(void);
size_t	check_death(t_data *data);
void	print_action(t_coder *coder, char *action);
void	*coder_routine(void *arg);
int		monitoring(t_data *data, pthread_t *monitor_thread);

#endif