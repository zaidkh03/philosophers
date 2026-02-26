# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: zalkhali <zalkhali@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/11 22:17:09 by zalkhali          #+#    #+#              #
#    Updated: 2025/10/22 14:32:19 by zalkhali         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = philo
CC = cc
CFLAGS = -Wall -Werror -Wextra
RM = rm -rf

SRC_DIR = src
OBJ_DIR = obj

SRCS =   main.c parse.c time.c utils.c init.c print.c cleanup.c routine.c forks.c monitor.c run.c
SRC	= $(addprefix $(SRC_DIR)/,$(SRCS))
OBJS = $(addprefix $(OBJ_DIR)/,$(SRCS:.c=.o))


all: $(NAME)

$(NAME): $(OBJS) 
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@
clean:
	$(RM) $(OBJ_DIR)
fclean: clean
	$(RM) $(NAME) $(OBJ_DIR)
re: fclean all

.PHONY: all clean fclean re
