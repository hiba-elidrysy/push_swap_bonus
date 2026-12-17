/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-idry <hel-idry@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 19:51:07 by khafaouz          #+#    #+#             */
/*   Updated: 2026/12/17 22:31:48 by hel-idry         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	mode_adaptive(t_stack *stack)
{
	if (stack->disorder < 0.2)
		simple_sort(stack);
	else if (stack->disorder < 0.5)
		medium_sort(stack);
	else
		complex_sort(stack);
}
