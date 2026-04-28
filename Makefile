# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: qdecross <qdecross@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/04/22 09:37:40 by qdecross          #+#    #+#              #
#    Updated: 2026/04/28 10:34:48 by qdecross         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC          = cc
CC_FLAGS    = -Wall -Wextra -Werror -MMD -MP -pthread

NAME        = codexion
INC         = inc/codexion.h\
			  inc/struct.h
SRC         = src/main.c\
			  src/parsing.c\
			  src/tools.c\
			  src/simulation.c\
			  src/monitor.c\
			  src/dongle_tools.c\
			  src/sorting.c\
			  src/memory.c
INCLUDES    = -I.

OBJ         = $(SRC:%.c=obj/%.o)
DEP         = $(SRC:%.c=obj/%.d)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CC_FLAGS) $(OBJ) -o $(NAME)

obj/%.o: %.c 
	@mkdir -p $(dir $@)
	$(CC) $(CC_FLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -rf obj

fclean: clean
	rm -rf $(NAME)

re: fclean all

-include $(DEP)

.PHONY: all clean fclean re