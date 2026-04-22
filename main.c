/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qdecross <qdecross@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 10:17:32 by qdecross          #+#    #+#             */
/*   Updated: 2026/04/22 14:35:49 by qdecross         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "coders/codexion.h"
#include "coders/struct.h"

int	main(int argc, char **argv)
{
	t_arguments	args;

	struct_initializer(&args, sizeof(t_arguments));
	if (parsing(argc, argv, &args) != 0)
		return (1);
	printf("number of coders = %zu", args.number_of_coders);
	return (0);
}

