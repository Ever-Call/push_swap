/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   short_sort_b.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/02 18:42:53 by eguedes-          #+#    #+#             */
/*   Updated: 2026/07/02 18:44:11 by eguedes-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	short_sort_b(t_stack **a, t_stack **b, int size, t_dispatch *d)
{
	if (size == 3)
	{
		if ((*b)->index > (*b)->next->index)
			sort_3_b_gt(a, b, d);
		else
			sort_3_b_lt(a, b, d);
	}
	else if (size == 2)
	{
		if ((*b)->index < (*b)->next->index)
			dispatcher(get_op(OP_SB), d, a, b);
		dispatcher(get_op(OP_PA), d, a, b);
		dispatcher(get_op(OP_PA), d, a, b);
	}
	else if (size == 1)
		dispatcher(get_op(OP_PA), d, a, b);
}
