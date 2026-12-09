NAME	= push_swap
CC		= cc
CFLAGS	= -Wall -Wextra -Werror

SRCS	= main.c \
		  parsing.c \
		  flags.c \
		  node_utils.c \
		  stack_check.c \
		  stack_info.c \
		  operations.c \
		  actions_a.c \
		  actions_b.c \
		  actions_both.c \
		  sort.c \
		  sort_simple.c \
		  sort_medium.c \
		  medium_utils.c \
		  sort_complex.c \
		  sort_complex_utils.c \
		  utils.c \
		  bench_utils.c \
		  print_bench.c

OBJS	= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
