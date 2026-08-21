# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: razaccar <razaccar@student.42lausanne.c    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/10/27 15:33:14 by razaccar          #+#    #+#              #
#    Updated: 2026/07/19 05:43:39 by razaccar         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = libft.a

CC = gcc
CFLAGS = -Wall -Wextra -Werror
CPPFLAGS = -I. -Iinclude

SRC_DIR = src
OBJ_DIR = src/obj

SRC = \
	ft_isalpha.c ft_isdigit.c ft_isalnum.c ft_isascii.c	ft_isprint.c		  \
	ft_strlen.c ft_memset.c ft_bzero.c ft_memcpy.c ft_memcpy.c				  \
	ft_memmove.c ft_strlcpy.c ft_strlcat.c ft_toupper.c ft_tolower.c		  \
	ft_strchr.c	ft_strrchr.c ft_strncmp.c ft_memchr.c ft_memcmp.c			  \
	ft_strnstr.c ft_atoi.c ft_calloc.c ft_strdup.c ft_substr.c				  \
	ft_strjoin.c ft_strtrim.c ft_split.c ft_striteri.c ft_strmapi.c			  \
	ft_itoa.c ft_putchar_fd.c ft_putstr_fd.c ft_putendl_fd.c ft_putnbr_fd.c	  \
																			  \
	ft_lstnew.c	ft_lstsize.c ft_lstlast.c ft_lstadd_front.c	ft_lstadd_back.c  \
	ft_lstdelone.c ft_lstclear.c ft_lstiter.c								  \
	ft_lstmap.c																  \
																			  \
	ft_printf.c	ft_format_c.c ft_format_s.c	ft_format_p.c ft_format_d.c		  \
	ft_format_i.c ft_format_u.c	ft_format_pc.c ft_format_x_lower.c			  \
	ft_format_x_upper.c														  \
																			  \
	ft_da.c

OBJ = $(SRC:%.c=$(OBJ_DIR)/%.o)


all: $(NAME)

$(NAME): $(OBJ)
	ar rcs $(NAME) $(OBJ)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all bonus clean fclean re
