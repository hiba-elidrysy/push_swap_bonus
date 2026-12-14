/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: khaoulalinux <khaoulalinux@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 19:51:07 by khafaouz          #+#    #+#             */
/*   Updated: 2026/12/13 23:27:24 by khaoulalinu      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	mode_adaptive(t_stack *stack)
{
	float	disorder;

	disorder = calculate_disorder(stack);
	if (disorder < 0.2)
		simple_sort(stack);
	else if (disorder < 0.5)
		medium_sort(stack);
	else
		complex_sort(stack);
}
