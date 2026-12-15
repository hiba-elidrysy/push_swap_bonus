/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   show_bench.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-idry <hel-idry@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 00:13:16 by hel-idry          #+#    #+#             */
/*   Updated: 2026/12/14 22:16:28 by hel-idry         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	show_disorder(float disorder)
{
	int	nbr;

	ft_printf(2, "[bench] disorder:  ");
	nbr = (int)(disorder * 10000);
	if (nbr / 100 < 10)
		ft_printf(2, "0");
	ft_printf(2, "%d.", nbr / 100);
	if (nbr % 100 < 10)
		ft_printf(2, "0");
	ft_printf(2, "%d%%\n", nbr % 100);
}

void	show_strategy(t_stack *stack)
{
	float	disorder;

	disorder = stack->disorder;
	ft_printf(2, "[bench] strategy:  ");
	if (stack->algo == NO_FLAG || stack->algo == ADAPTIVE)
	{
		ft_printf(2, "Adaptive / ");
		if (disorder < 0.2)
			ft_printf(2, "O(n²)\n");
		else if (disorder < 0.5)
			ft_printf(2, "O(n√n)\n");
		else
			ft_printf(2, "O(n log n)\n");
	}
	else if (stack->algo == SIMPLE)
		ft_printf(2, "Simple / O(n²)\n");
	else if (stack->algo == MEDIUM)
		ft_printf(2, "Medium / O(n√n)\n");
	else
		ft_printf(2, "Complex / O(n log n)\n");
}

int	count_total_ops(int *ops)
{
	int	i;
	int	total_ops;

	i = 0;
	total_ops = 0;
	while (i < 11)
		total_ops += ops[i++];
	return (total_ops);
}

void	show_bench(t_stack *stack)
{
	float	disorder;
	int		total_ops;

	disorder = stack->disorder;
	show_disorder(disorder);
	show_strategy(stack);
	total_ops = count_total_ops(stack->ops);
	ft_printf(2, "[bench] total_ops:  %d\n", total_ops);
	ft_printf(2, "[bench] sa:  %d  sb:  %d  ss:  %d  pa:  %d  pb:  %d\n",
		stack->ops[SA], stack->ops[SB], stack->ops[SS],
		stack->ops[PA], stack->ops[PB]);
	ft_printf(2,
		"[bench] ra:  %d  rb:  %d  rr:  %d  rra:  %d  rrb:  %d  rrr:  %d\n",
		stack->ops[RA], stack->ops[RB], stack->ops[RR], stack->ops[RRA],
		stack->ops[RRB], stack->ops[RRR]);
}
