/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-idry <hel-idry@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 19:10:20 by khafaouz          #+#    #+#             */
/*   Updated: 2026/12/14 16:58:32 by hel-idry         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	simple_sort(t_stack *stack)
{
	int	min_pos;
	int	min;

	while (stack->stack_a != NULL)
	{
		min = stack->stack_a->data;
		min_pos = find_min_pos(stack->stack_a, min);
		choose_rotation_a(stack, stack->stack_a, min_pos);
		pb(stack);
	}
	while (stack->stack_b != NULL)
		pa(stack);
}
