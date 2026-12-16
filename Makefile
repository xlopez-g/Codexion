# **************************************************************************** #
#                                                                              #
#                                                          :::      ::::::::   #
#   Makefile                                             :+:      :+:    :+:   #
#                                                      +:+ +:+         +:+     #
#   By: xlopez-g <xlopez-g@student.42urduliz.com>    +#+  +:+       +#+        #
#                                                  +#+#+#+#+#+   +#+           #
#   Created: 0026/04/27 12:41:36 by #                   #+#    #+#             #
#   Updated: 2026/12/16 15:38:53 by xlopez-g           ###   ########.fr       #
#                                                                              #
# **************************************************************************** #

NAME = codexion
CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread -Icoders

SRCS = coders/simulation.c coders/getters.c coders/time.c \
		coders/utils.c coders/min_heap.c coders/dongle_management.c \
		coders/dongle_creation.c coders/coder_actions.c \
		coders/monitor.c coders/coders.c coders/destruction.c \
		coders/parser.c coders/dongle_management2.c \
		coders/dongle_management3.c coders/main.c
	   
OBJS = $(SRCS:.c=.o)

all: $(NAME)


$(NAME): $(OBJS) 
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re