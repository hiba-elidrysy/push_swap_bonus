NAME = push_swap

BONUS = checker

CC = cc

RM = rm -f

CFLAGS = -Wall -Wextra -Werror

SRC = 	push_swap.c \
		bench/show_bench.c bench/calculate_disorder.c \
		list/init_list.c \
		operations/push_ops.c operations/reverse_rotate_ops.c operations/rotate_ops.c operations/swap_ops.c \
		parsing/build_total.c parsing/check_args.c parsing/extract_numbers.c parsing/flags.c parsing/freeing.c parsing/helpers.c parsing/split.c \
		sorting/complex_sort.c sorting/indexation.c sorting/sorting.c \
		sorting/simple_sort.c sorting/medium_sort.c sorting/adaptive.c sorting/sorting_helpers.c sorting/small_sort.c \
		ft_printf/ft_printf.c ft_printf/ft_handle_format.c

SRC_BONUS = bench/calculate_disorder.c \
			list/init_list.c \
			operations/push_ops.c operations/reverse_rotate_ops.c operations/rotate_ops.c operations/swap_ops.c \
			parsing/build_total.c parsing/check_args.c parsing/extract_numbers.c parsing/freeing.c parsing/helpers.c parsing/split.c \
			ft_printf/ft_printf.c ft_printf/ft_handle_format.c \
			bonus/checker_bonus.c bonus/get_next_line_bonus.c bonus/get_next_line_utils_bonus.c bonus/checker_helpers_bonus.c

HEADER = push_swap.h bonus/get_next_line_bonus.h ft_printf/ft_printf.h

OBJ = $(SRC:.c=.o)

OBJ_BONUS = $(SRC_BONUS:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $@

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

bonus: $(BONUS)

$(BONUS): $(OBJ_BONUS)
	$(CC) $(CFLAGS) $(OBJ_BONUS) -o $@

clean:
	$(RM) $(OBJ) $(OBJ_BONUS)

fclean: clean
	$(RM) $(NAME) $(BONUS)

re: fclean all

.PHONY: all clean fclean re