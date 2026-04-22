# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: qdecross <qdecross@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/04/22 09:37:40 by qdecross          #+#    #+#              #
#    Updated: 2026/04/22 09:42:59 by qdecross         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC          = cc
CC_FLAGS    = -Wall -Wextra -Werror -MMD -MP

INC         = codexion.h
NAME        = codexion
INCLUDES    = -I. -I
SRC         = main.c

OBJ         = $(SRC:%.c=obj/%.o)
DEP         = $(SRC:%.c=obj/%.d)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CC_FLAGS) $(OBJ) -o $(NAME)

obj/%.o: %.c 
	@mkdir -p $(dir $@)
	$(CC) $(CC_FLAGS) -c $< -o $@

clean:
	rm -rf obj

fclean: clean
	rm -rf $(NAME)

re: fclean all

.PHONY: all clean fclean re