/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate_ops.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-idry <hel-idry@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 19:18:02 by khafaouz          #+#    #+#             */
/*   Updated: 2026/12/14 20:00:38 by hel-idry         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	ft_rotate(t_list **stack)
{
	t_list	*tmp;
	t_list	*current;

	if (!(*stack) || (*stack)->next == NULL)
		return ;
	tmp = *stack;
	*stack = tmp->next;
	tmp->next = NULL;
	current = *stack;
	while (current->next != NULL)
		current = current->next;
	current->next = tmp;
}

void	ra(t_stack *stack)
{
	ft_rotate(&stack->stack_a);
	if (stack->show_ops)
		ft_printf(1, "ra\n");
	stack->ops[RA]++;
}

void	rb(t_stack *stack)
{
	ft_rotate(&stack->stack_b);
	if (stack->show_ops)
		ft_printf(1, "rb\n");
	stack->ops[RB]++;
}

void	rr(t_stack *stack)
{
	ft_rotate(&stack->stack_a);
	ft_rotate(&stack->stack_b);
	if (stack->show_ops)
		ft_printf(1, "rr\n");
	stack->ops[RR]++;
}
