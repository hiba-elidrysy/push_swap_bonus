/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-idry <hel-idry@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 17:51:06 by hel-idry          #+#    #+#             */
/*   Updated: 2026/12/14 21:02:01 by hel-idry         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"
#include "get_next_line.h"

char *extract_op(char *op)
{
	int len;
	int i;
	char *tmp;
	char *extracted_op;

	len = 0;
	tmp = op;
	while(*tmp && *tmp != '\n')
	{
		len++;
		tmp++;
	}
	extracted_op = malloc (len + 1);
	if (!extracted_op)
		return (NULL);
	extracted_op[len] = '\0';
	i = 0;
	while (*op && *op != '\n')
		extracted_op[i++] = *op++;
	free()
	return (extracted_op);
}

int	which_op(t_stack *stack, char *op)
{
	if(!ft_strcmp(op, "pa"))
		pa(stack);
	else if (!ft_strcmp(op, "pb"))
		pb(stack);
	else if (!ft_strcmp(op, "sa"))
		sa(stack);
	else if (!ft_strcmp(op, "sb"))
		sb(stack);
	else if (!ft_strcmp(op, "ss"))
		ss(stack);
	else if (!ft_strcmp(op, "ra"))
		ra(stack);
	else if (!ft_strcmp(op, "rb"))
		rb(stack);
	else if (!ft_strcmp(op, "rr"))
		rr(stack);
	else if (!ft_strcmp(op, "rra"))
		rra(stack);
	else if (!ft_strcmp(op, "rrb"))
		rrb(stack);
	else if (!ft_strcmp(op, "rrr"))
		rrr(stack);
	else
		return (0);
	return (1);
}

void	OK_or_KO(t_stack *stack)
{
	if (!calculate_disorder(stack))
		ft_printf(1,"OK");
	else
		ft_printf(1, "KO");
}

int	checker(t_stack *stack)
{
	char	*op;
	char	*to_del;

	op = malloc(1);
	while(op)
	{
		to_del = op;
		op = get_next_line(0);
		free(to_del);
		if(op)
		{
			to_del = op;
			op = extract_op(op);
			free(to_del);
		}
		if(!which_op(stack, op))
		{
			if(!op)
				break ;
			else
			{
				free(op);
				return (0);
			}
		}
	}
	OK_or_KO(stack);
	free(op);
	return (1);
}

static int	init_stack(t_stack *stack)
{
	int	i;

	stack->stack_a = NULL;
	stack->stack_b = NULL;
	stack->count = 0;
	stack->show_ops = 0;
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

static int	load_stack(t_stack *stack, int argc, char **argv)
{
	char	**splited;
	int		*num;

	if (!is_valid(stack->pos, argc, argv))
		return (0);
	splited = ft_split(ft_strjoin(stack->pos, argc, argv), &stack->count);
	if (!extract_values(splited, &num, stack->count))
		return (0);
	if (!is_dup(num, stack->count))
		return (0);
	stack->stack_a = create_list(num, stack->count);
	stack->disorder = calculate_disorder(stack);
	if (stack->disorder == 0)
	{
		free(num);
		return (1);
	}
	free(num);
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
		return (0);
	}
	if(!checker(&stack))
	{
		ft_printf(2, "Error\n");
		free_stack(&stack);
		return (0);
	}
	free_stack(&stack);
	return (0);
}

