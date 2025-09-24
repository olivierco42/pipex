# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: olcoste <olcoste@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/05/19 12:20:08 by olcoste           #+#    #+#              #
#    Updated: 2023/06/01 12:47:14 by olcoste          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = pipex

CC		= gcc

CFLAGS	= -Wall -Wextra -Werror -g3

SRC_PATH = ./src/

OBJS_PATH = ./object/

PRINTF_PATH = ./printf

SRC		=	ft_env_path.c \
				ft_lib_modif.c \
				ft_path.c \
				pipex.c \
				ft_assign_clean.c

HEADER_PRINTF = $(PRINTF_PATH)/printf.h

OBJS := $(SRC:.c=.o)

SRCS = $(addprefix $(SRC_PATH), $(SRC))

OBJSPLUSFOLD = $(addprefix $(OBJS_PATH), $(OBJS))


RM             := rm -rf
MAKEFLAGS    += --no-print-directory

all: $(NAME)

$(NAME): $(OBJSPLUSFOLD)
		$(CC) $(CFLAGS) $(OBJSPLUSFOLD)  printf/libftprintf.a -o $(NAME) 

$(PRINTF):
	make -C $(PRINTF_PATH)

$(OBJS_PATH)%.o :$(SRC_PATH)%.c $(HEADER) $(HEADER_PRINTF)
	make -C $(PRINTF_PATH)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJSPLUSFOLD)
	make clean -C $(PRINTF_PATH)

fclean: clean
		$(RM) $(NAME)
		make fclean -C $(PRINTF_PATH)

re: 
		$(MAKE) fclean
		$(MAKE) all
		$(MAKE) fclean $(PRINTF_PATH)
		$(MAKE) all $(PRINTF_PATH)


.PHONY: all clean fclean re