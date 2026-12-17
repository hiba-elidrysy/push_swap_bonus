/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-idry <hel-idry@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 09:42:40 by hel-idry          #+#    #+#             */
/*   Updated: 2026/12/17 20:40:07 by hel-idry         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static int	count_digits(int index)
{
	int	count;

	count = 0;
	while (index > 0)
	{
		index /= 2;
		count++;
	}
	return (count);
}

static void	extract_digit(t_list **list)
{
	t_list	*tmp;

	tmp = *list;
	while (tmp)
	{
		tmp->digit = tmp->index % 2;
		tmp->index /= 2;
		tmp = tmp->next;
	}
}

static int	count_zeros(t_stack *stack)
{
	int		count;
	t_list	*tmp;

	tmp = stack->stack_a;
	count = 0;
	while (tmp)
	{
		if (tmp->digit == 0)
			count++;
		tmp = tmp->next;
	}
	return (count);
}

void	complex_sort(t_stack *stack)
{
	int	count;
	int	zeros;

	indexation(&stack->stack_a);
	count = count_digits(stack->count);
	while (count)
	{
		extract_digit(&stack->stack_a);
		zeros = count_zeros(stack);
		while (zeros)
		{
			if (stack->stack_a->digit == 0)
			{
				pb(stack);
				zeros--;
			}
			else
				ra(stack);
		}
		while (stack->stack_b)
			pa(stack);
		count--;
	}
	while (stack->stack_b)
		pa(stack);
}
