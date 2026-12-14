/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate_ops.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-idry <hel-idry@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 19:17:57 by khafaouz          #+#    #+#             */
/*   Updated: 2026/12/14 20:00:14 by hel-idry         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	ft_reverse_rotate(t_list **stack)
{
	t_list	*current;
	t_list	*previous;

	current = *stack;
	if (!current || !current->next)
		return ;
	while (current->next != NULL)
	{
		previous = current;
		current = current->next;
	}
	previous->next = NULL;
	current->next = *stack;
	*stack = current;
}

void	rra(t_stack *stack)
{
	ft_reverse_rotate(&stack->stack_a);
	if (stack->show_ops)
		ft_printf(1, "rra\n");
	stack->ops[RRA]++;
}

void	rrb(t_stack *stack)
{
	ft_reverse_rotate(&stack->stack_b);
	if (stack->show_ops)
		ft_printf(1, "rrb\n");
	stack->ops[RRB]++;
}

void	rrr(t_stack *stack)
{
	ft_reverse_rotate(&stack->stack_a);
	ft_reverse_rotate(&stack->stack_b);
	if (stack->show_ops)
		ft_printf(1, "rrr\n");
	stack->ops[RRR]++;
}
