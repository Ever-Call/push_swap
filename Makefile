NAME = push_swap

SRCS =	init_calc.c init_stack.c validate_base.c dispatcher.c push.c \
		push_swap.c rotate.c rev_rotate.c swap.c ft_split.c utils.c \
		utils2.c utils_pos.c utils_stack.c sort_three.c

OBJS = $(SRCS:.c=.o)

CC = cc
CFLAGS = -Wall -Wextra -Werror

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
