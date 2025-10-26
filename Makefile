# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: gcassi-d <gcassi-d@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/09/18 10:37:50 by gcassi-d          #+#    #+#              #
#    Updated: 2025/10/20 19:20:14 by gcassi-d         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME=pipex
SRCS=ft_split.c ft_strjoin.c ft_strlen.c ft_strnstr.c main.c
OBJS=${SRCS:.c=.o}
CC=cc
CFLAGS=-Wall -Wextra -Werror

all: ${NAME}

%.o: %.c
	${CC} ${CFLAGS} -c $< -o $@  

${NAME}: ${OBJS}
	${CC} ${CFLAGS} -o ${NAME} ${OBJS}

clean:
	rm -f ${OBJS}

fclean: clean
	rm -f ${NAME}

re: fclean all

.PHONY: all clean fclean re