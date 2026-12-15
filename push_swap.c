/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-idry <hel-idry@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 23:39:39 by hel-idry          #+#    #+#             */
/*   Updated: 2026/12/15 03:50:25 by hel-idry         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	init_stack(t_stack *stack)
{
	int	i;

	stack->stack_a = NULL;
	stack->stack_b = NULL;
	stack->count = 0;
	stack->show_ops = 1;
	stack->disorder = 0;
	stack->algo = NO_FLAG;
	stack->flags = malloc(6 * sizeof(int));
	stack->pos = malloc (2 * sizeof(int));
	stack->ops = malloc(11 * sizeof(int));
	if (!stack->ops || !stack->flags || !stack->pos)
		return (0);
	i = 0;
	while (i < 6)
		stack->flags[i++] = 0;
	i = 0;
	while (i < 2)
		stack->pos[i++] = 0;
	i = 0;
	while (i < 11)
		stack->ops[i++] = 0;
	return (1);
}

static int	about_flags(t_stack *stack, int argc, char **argv)
{
	if (!find_flags(stack->flags, argc, argv))
		return (0);
	find_flags_pos(stack->pos, argc, argv);
	if (!is_there_args(stack->pos, argc))
		return (0);
	return (1);
}

static int	load_stack(t_stack *stack, int argc, char **argv)
{
	char	**splited;
	int		*num;

	if (!about_flags(stack, argc, argv))
		return (0);
	if (!is_valid(stack->pos, argc, argv))
		return (0);
	splited = ft_split(ft_strjoin(stack->pos, argc, argv), &stack->count);
	if (!extract_values(splited, &num, stack->count))
		return (0);
	if (!is_dup(num, stack->count))
		return (0);
	stack->algo = which_alog(stack->flags, stack->pos);
	stack->stack_a = create_list(num, stack->count);
	indexation(&stack->stack_a);
	if (stack->count > 1)
		stack->disorder = calculate_disorder(stack);
	if (stack->disorder == 0)
	{
		free(num);
		return (1);
	}
	free(num);
	ft_sorting(stack);
	return (1);
}

int	main(int argc, char **argv)
{
	t_stack	stack;

	if (argc < 2)
		return (0);
	if (!init_stack(&stack))
		return (0);
	if (!load_stack(&stack, argc, argv))
	{
		ft_printf(2, "Error\n");
		free_stack(&stack);
		return (1);
	}
	if (stack.flags[4])
		show_bench(&stack);
	free_stack(&stack);
	return (0);
}
