/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sorting_helpers.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-idry <hel-idry@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:51:50 by hel-idry          #+#    #+#             */
/*   Updated: 2026/12/14 17:19:52 by hel-idry         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	choose_rotation_a(t_stack *stack, t_list *list, int min_pos)
{
	int	size;

	size = list_size(list);
	if (min_pos > size / 2)
	{
		size = (size - min_pos);
		while (size > 0)
		{
			rra(stack);
			size--;
		}
	}
	else
	{
		while (min_pos > 0)
		{
			ra(stack);
			min_pos--;
		}
	}
}

void	choose_rotation_b(t_stack *stack, t_list *list, int min_pos)
{
	int	size;

	size = list_size(list);
	if (min_pos > size / 2)
	{
		size = (size - min_pos);
		while (size > 0)
		{
			rrb(stack);
			size--;
		}
	}
	else
	{
		while (min_pos > 0)
		{
			rb(stack);
			min_pos--;
		}
	}
}

int	find_min_pos(t_list *stack, int min)
{
	t_list	*current;
	int		i;
	int		pos;
	int		size;

	i = 0;
	size = list_size(stack);
	pos = 0;
	current = stack;
	while (current != NULL && i < size)
	{
		if (current->data < min)
		{
			min = current->data;
			pos = i;
		}
		current = current->next;
		i++;
	}
	return (pos);
}

int	find_max_pos(t_list *stack, int max)
{
	t_list	*current;
	int		i;
	int		pos;
	int		size;

	i = 0;
	size = list_size(stack);
	pos = 0;
	current = stack;
	while (current != NULL && i < size)
	{
		if (current->data > max)
		{
			max = current->data;
			pos = i;
		}
		current = current->next;
		i++;
	}
	return (pos);
}
