NAME = push_swap

SRCS =	dispatcher.c ft_split.c init_calc.c \
		init_stack.c push_swap.c push.c rev_rotate.c rotate.c \
		swap.c turk_calc.c turk_sort.c turk_utils.c\
		turk_utils2.c utils_stack.c utils.c utils2.c \
		validate_base.c selection_sort.c chunk_based_sort.c \
		quicksort.c short_sort_a.c short_sort_b.c short_sort_b_utils.c \
		mini_printf.c

OBJS = $(SRCS:.c=.o)

CC = cc
CFLAGS = -Wall -Wextra -Werror -g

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
