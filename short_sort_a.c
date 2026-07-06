/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   short_sort_a.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ecallisa <ecallisa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/02 18:11:38 by eguedes-          #+#    #+#             */
/*   Updated: 2026/07/06 16:24:22 by ecallisa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sort_3_a_bg(t_stack **a, t_stack **b, t_dispatch *d)
{
	int	n1;
	int	n2;
	int	n3;

	n1 = (*a)->index;
	n2 = (*a)->next->index;
	n3 = (*a)->next->next->index;
	if (n2 > n3)
	{
		dispatcher(get_op(OP_SA), d, a, b);
		dispatcher(get_op(OP_RA), d, a, b);
		dispatcher(get_op(OP_SA), d, a, b);
		dispatcher(get_op(OP_RRA), d, a, b);
		dispatcher(get_op(OP_SA), d, a, b);
	}
	else if (n1 > n3)
	{
		dispatcher(get_op(OP_SA), d, a, b);
		dispatcher(get_op(OP_RA), d, a, b);
		dispatcher(get_op(OP_SA), d, a, b);
		dispatcher(get_op(OP_RRA), d, a, b);
	}
	else
		dispatcher(get_op(OP_SA), d, a, b);
}

static void	sort_3_a_sm(t_stack **a, t_stack **b, t_dispatch *d)
{
	int	n1;
	int	n2;
	int	n3;

	n1 = (*a)->index;
	n2 = (*a)->next->index;
	n3 = (*a)->next->next->index;
	if (n2 > n3 && n1 > n3)
	{
		dispatcher(get_op(OP_RA), d, a, b);
		dispatcher(get_op(OP_SA), d, a, b);
		dispatcher(get_op(OP_RRA), d, a, b);
		dispatcher(get_op(OP_SA), d, a, b);
	}
	else if (n2 > n3 && n1 < n3)
	{
		dispatcher(get_op(OP_RA), d, a, b);
		dispatcher(get_op(OP_SA), d, a, b);
		dispatcher(get_op(OP_RRA), d, a, b);
	}
}

void	short_sort_a(t_stack **a, t_stack **b, int size, t_dispatch *d)
{
	if (size == 3)
	{
		if ((*a)->index > (*a)->next->index)
			sort_3_a_bg(a, b, d);
		else
			sort_3_a_sm(a, b, d);
	}
	else if (size == 2 && (*a)->index > (*a)->next->index)
		dispatcher(get_op(OP_SA), d, a, b);
}
