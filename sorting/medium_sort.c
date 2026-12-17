/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-idry <hel-idry@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 20:03:22 by khafaouz          #+#    #+#             */
/*   Updated: 2026/12/17 20:52:40 by hel-idry         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static int	total_chunks(t_stack *stack)
{
	int	size;
	int	chunks;

	size = list_size(stack->stack_a);
	chunks = 1;
	while (chunks * chunks <= size)
		chunks++;
	if (size % chunks != 0)
		chunks++;
	return (chunks);
}

static int	calculate_chunk_size(t_stack *stack)
{
	int	chunks;
	int	chunk_size;
	int	size;

	size = list_size(stack->stack_a);
	chunks = total_chunks(stack);
	chunk_size = (size / chunks);
	if (size % chunks != 0)
		chunk_size++;
	return (chunk_size);
}

static void	sorting_chunks(t_stack *stack)
{
	int	max_pos;
	int	max;

	while (stack->stack_b != NULL)
	{
		max = stack->stack_b->data;
		max_pos = find_max_pos(stack->stack_b, max);
		choose_rotation_b(stack, stack->stack_b, max_pos);
		pa(stack);
	}
}

void	medium_sort(t_stack *stack)
{
	int				k;
	t_chunk_info	chunk;

	chunk.chunks = total_chunks(stack);
	chunk.chunk_size = calculate_chunk_size(stack);
	chunk.start = 0;
	while (chunk.chunks > 0)
	{
		k = 0;
		chunk.end = chunk.start + chunk.chunk_size - 1;
		while (k < chunk.chunk_size && stack->stack_a != NULL)
		{
			if (stack->stack_a->index >= chunk.start
				&& stack->stack_a->index <= chunk.end)
			{
				pb(stack);
				k++;
			}
			else
				ra(stack);
		}
		chunk.start = chunk.end + 1;
		chunk.chunks--;
	}
	sorting_chunks(stack);
}
