/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_helpers.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-idry <hel-idry@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 21:18:00 by hel-idry          #+#    #+#             */
/*   Updated: 2026/12/15 03:50:49 by hel-idry         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

char	*extract_op(char **op)
{
	int		len;
	int		i;
	char	*tmp;
	char	*extracted_op;

	len = 0;
	tmp = *op;
	while (*tmp && *tmp != '\n')
	{
		len++;
		tmp++;
	}
	extracted_op = malloc (len + 1);
	if (!extracted_op)
		return (NULL);
	extracted_op[len] = '\0';
	i = 0;
	tmp = *op;
	while (*tmp && *tmp != '\n')
		extracted_op[i++] = *tmp++;
	free(*op);
	return (extracted_op);
}

int	which_op(t_stack *stack, char *op)
{
	if (!ft_strcmp(op, "pa"))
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

void	ok_or_ko(t_stack *stack)
{
	if (stack->count > 1)
		stack->disorder = calculate_disorder(stack);
	if (!stack->disorder && !stack->stack_b)
		ft_printf(1, "OK\n");
	else
		ft_printf(1, "KO\n");
}
