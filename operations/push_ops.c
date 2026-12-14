/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_ops.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-idry <hel-idry@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 19:17:50 by khafaouz          #+#    #+#             */
/*   Updated: 2026/12/14 19:59:52 by hel-idry         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	ft_push(t_list **stack_a, t_list **stack_b)
{
	t_list	*tmp;

	if (!(*stack_b))
		return ;
	tmp = *stack_b;
	*stack_b = tmp->next;
	tmp->next = *stack_a;
	*stack_a = tmp;
}

void	pa(t_stack *stack)
{
	ft_push(&stack->stack_a, &stack->stack_b);
	if (stack->show_ops)
		ft_printf(1, "pa\n");
	stack->ops[PA]++;
}

void	pb(t_stack *stack)
{
	ft_push(&stack->stack_b, &stack->stack_a);
	if (stack->show_ops)
		ft_printf(1, "pb\n");
	stack->ops[PB]++;
}
