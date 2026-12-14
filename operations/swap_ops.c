/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap_ops.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-idry <hel-idry@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 19:18:06 by khafaouz          #+#    #+#             */
/*   Updated: 2026/12/14 20:00:56 by hel-idry         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	ft_swap(t_list **stack)
{
	t_list	*first;
	t_list	*second;
	t_list	*third;

	if (!(*stack) || (*stack)->next == NULL)
		return ;
	second = (*stack)->next;
	first = *stack;
	third = second->next;
	second->next = first;
	first->next = third;
	*stack = second;
}

void	sa(t_stack *stack)
{
	ft_swap(&stack->stack_a);
	if (stack->show_ops)
		ft_printf(1, "sa\n");
	stack->ops[SA]++;
}

void	sb(t_stack *stack)
{
	ft_swap(&stack->stack_b);
	if (stack->show_ops)
		ft_printf(1, "sb\n");
	stack->ops[SB]++;
}

void	ss(t_stack *stack)
{
	ft_swap(&stack->stack_a);
	ft_swap(&stack->stack_b);
	if (stack->show_ops)
		ft_printf(1, "ss\n");
	stack->ops[SS]++;
}
