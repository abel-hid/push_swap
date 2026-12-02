# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: abel-hid <abel-hid@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/05/16 01:48:07 by abel-hid          #+#    #+#              #
#    Updated: 2023/05/18 20:12:20 by abel-hid         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= push_swap
BONUS_NAME	= checker

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -Iinclude
RM			= rm -rf
OBJ_DIR		= obj

SHARED_SRCS	= src/shared/stack.c \
			  src/shared/stack_ops.c \
			  src/shared/parse.c \
			  src/shared/validate.c \
			  src/shared/string_utils.c \
			  src/shared/split.c

SRCS		= $(SHARED_SRCS) \
			  src/push_swap/main.c \
			  src/push_swap/ops_swap_push.c \
			  src/push_swap/ops_rotate.c \
			  src/push_swap/sort_small.c \
			  src/push_swap/chunks.c \
			  src/push_swap/sort_large.c

BONUS_SRCS	= $(SHARED_SRCS) \
			  src/checker/checker_bonus.c \
			  src/checker/get_next_line_bonus.c

HEADERS		= include/push_swap.h include/checker_bonus.h

OBJS		= $(SRCS:%.c=$(OBJ_DIR)/%.o)
BONUS_OBJS	= $(BONUS_SRCS:%.c=$(OBJ_DIR)/%.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $@

bonus: $(BONUS_NAME)

$(BONUS_NAME): $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(BONUS_OBJS) -o $@

$(OBJ_DIR)/%.o: %.c $(HEADERS)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJ_DIR)

fclean: clean
	$(RM) $(NAME) $(BONUS_NAME)

re: fclean all

.PHONY: all bonus clean fclean re
