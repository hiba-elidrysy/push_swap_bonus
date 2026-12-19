/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sorting.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-idry <hel-idry@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 14:21:13 by hel-idry          #+#    #+#             */
/*   Updated: 2026/12/19 00:24:06 by hel-idry         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	ft_sorting(t_stack *stack)
{
	if ((stack->algo == ADAPTIVE || stack->algo == NO_FLAG)
		&& list_size(stack->stack_a) <= 3)
		small_sort(stack);
	else if ((stack->algo == ADAPTIVE || stack->algo == NO_FLAG)
		&& list_size(stack->stack_a) <= 5)
		simple_sort(stack);
	else if (stack->algo == ADAPTIVE || stack->algo == NO_FLAG)
		mode_adaptive(stack);
	else if (stack->algo == SIMPLE)
		simple_sort(stack);
	else if (stack->algo == MEDIUM)
		medium_sort(stack);
	else
		complex_sort(stack);
}
