/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calculate_disorder.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: khaoulalinux <khaoulalinux@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 20:02:09 by khafaouz          #+#    #+#             */
/*   Updated: 2026/12/13 23:19:08 by khaoulalinu      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

float	calculate_disorder(t_stack *stack)
{
	int		mistake;
	int		total_pairs;
	t_list	*current;
	t_list	*head;

	mistake = 0;
	total_pairs = 0;
	head = stack->stack_a;
	while (head != NULL)
	{
		current = head->next;
		while (current != NULL)
		{
			total_pairs++;
			if (head->data > current->data)
				mistake++;
			current = current->next;
		}
		head = head->next;
	}
	return ((float)mistake / total_pairs);
}
