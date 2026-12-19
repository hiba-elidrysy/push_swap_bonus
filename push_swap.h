/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-idry <hel-idry@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 23:39:42 by hel-idry          #+#    #+#             */
/*   Updated: 2026/12/19 01:51:55 by hel-idry         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <stdio.h>
# include <stddef.h>
# include <unistd.h>
# include <limits.h>
# include "ft_printf/ft_printf.h"
# include "bonus/get_next_line_bonus.h"

typedef struct s_list
{
	int				data;
	int				index;
	int				digit;
	struct s_list	*next;
}	t_list;

typedef enum e_mode
{
	SA,
	SB,
	SS,
	PA,
	PB,
	RA,
	RB,
	RR,
	RRA,
	RRB,
	RRR
}	t_mode;

typedef enum e_flags
{
	ADAPTIVE,
	SIMPLE,
	MEDIUM,
	COMPLEX,
	BENCH,
	NO_FLAG
}	t_flags;

typedef struct s_stack
{
	t_list	*stack_a;
	t_list	*stack_b;
	float	disorder;
	int		count;
	int		show_ops;
	int		*flags;
	int		*pos;
	int		*ops;
	t_flags	algo;
}	t_stack;

typedef struct s_chuck_info
{
	int	chunks;
	int	chunk_size;
	int	start;
	int	end;
}	t_chunk_info;

// helper functions
int		ft_strcmp(const char *s1, const char *s2);
int		ft_strlen(const char *str);

// extracting flags
int		find_flags(int *flags, int argc, char **argv);
void	find_flags_pos(int *pos, int argc, char **argv);
int		is_there_args(int *pos, int argc);

// select which algo to work with
t_flags	which_alog(int *flags, int *pos);

// checking the args if they are valid or no
int		is_valid(int *pos, int argc, char **argv);

// joining all the args of numbers into one string
char	*ft_strjoin(int *pos, int argc, char **argv);

// splitting the joined args
char	**ft_split(char *str, int *count);

// creating the integers table
int		extract_values(char **splited, int **num, int count);

// detect the duplicates
int		is_dup(int *num, int count);

// everything related to the manipulation of the linked list
t_list	*create_list(int *tab, int size);
void	add_back_node(t_list **head, t_list *new);
void	free_list(t_list *head);
void	show_list(t_list *list);
int		list_size(t_list *list);

// for the freeing
void	free_splited(char **splited);
void	free_stack(t_stack *stack);

// showing the bench
void	show_bench(t_stack *stack);
float	calculate_disorder(t_stack *stack);

// operations
void	sa(t_stack *stack);
void	sb(t_stack *stack);
void	ss(t_stack *stack);

void	pa(t_stack *stack);
void	pb(t_stack *stack);

void	ra(t_stack *stack);
void	rb(t_stack *stack);
void	rr(t_stack *stack);

void	rra(t_stack *stack);
void	rrb(t_stack *stack);
void	rrr(t_stack *stack);

//sorting
void	ft_sorting(t_stack *stack);
//simple
void	simple_sort(t_stack *stack);
//medium
void	medium_sort(t_stack *stack);;
// adaptive
void	mode_adaptive(t_stack *stack);
//complex
void	complex_sort(t_stack *stack);
//small sort
void	small_sort(t_stack *stack);
//sorting helpers
void	indexation(t_list **list);
void	choose_rotation_b(t_stack *stack, t_list *list, int pos);
void	choose_rotation_a(t_stack *stack, t_list *list, int pos);
int		find_min_pos(t_list *stack, int min);
int		find_max_pos(t_list *stack, int max);
//bonus
int		which_op(t_stack *stack, char *op);
void	ok_or_ko(t_stack *stack);

#endif