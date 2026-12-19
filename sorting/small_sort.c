/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   small_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-idry <hel-idry@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 00:12:37 by hel-idry          #+#    #+#             */
/*   Updated: 2026/12/19 01:00:48 by hel-idry         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	small_sort(t_stack *stack)
{
	if (stack->count == 2)
		sa(stack);
	else if (stack->disorder == 1)
	{
		sa(stack);
		rra(stack);
	}
	else if (stack->disorder <= 0.34)
	{
		if (find_min_pos(stack->stack_a, stack->stack_a->data) == 1)
			sa(stack);
		else
		{
			ra(stack);
			sa(stack);
			rra(stack);
		}
	}
	else
	{
		if (find_min_pos(stack->stack_a, stack->stack_a->data) == 2)
			rra(stack);
		else
			ra(stack);
	}
}
