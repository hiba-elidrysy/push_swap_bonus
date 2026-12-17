/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_helpers.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-idry <hel-idry@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 21:18:00 by hel-idry          #+#    #+#             */
/*   Updated: 2026/12/17 02:11:18 by hel-idry         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int	which_op(t_stack *stack, char *op)
{
	if (!ft_strcmp(op, "pa\n"))
		pa(stack);
	else if (!ft_strcmp(op, "pb\n"))
		pb(stack);
	else if (!ft_strcmp(op, "sa\n"))
		sa(stack);
	else if (!ft_strcmp(op, "sb\n"))
		sb(stack);
	else if (!ft_strcmp(op, "ss\n"))
		ss(stack);
	else if (!ft_strcmp(op, "ra\n"))
		ra(stack);
	else if (!ft_strcmp(op, "rb\n"))
		rb(stack);
	else if (!ft_strcmp(op, "rr\n"))
		rr(stack);
	else if (!ft_strcmp(op, "rra\n"))
		rra(stack);
	else if (!ft_strcmp(op, "rrb\n"))
		rrb(stack);
	else if (!ft_strcmp(op, "rrr\n"))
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
