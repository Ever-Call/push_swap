/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   short_sort_b_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/02 18:43:22 by eguedes-          #+#    #+#             */
/*   Updated: 2026/07/02 18:43:54 by eguedes-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_3_b_gt_rot(t_stack **a, t_stack **b, t_dispatch *d)
{
	dispatcher(get_op(OP_RB), d, a, b);
	dispatcher(get_op(OP_RB), d, a, b);
	dispatcher(get_op(OP_PA), d, a, b);
	dispatcher(get_op(OP_RRB), d, a, b);
	dispatcher(get_op(OP_RRB), d, a, b);
	dispatcher(get_op(OP_PA), d, a, b);
	dispatcher(get_op(OP_PA), d, a, b);
}

void	sort_3_b_lt_rot(t_stack **a, t_stack **b, t_dispatch *d)
{
	dispatcher(get_op(OP_RB), d, a, b);
	dispatcher(get_op(OP_RB), d, a, b);
	dispatcher(get_op(OP_PA), d, a, b);
	dispatcher(get_op(OP_RRB), d, a, b);
	dispatcher(get_op(OP_PA), d, a, b);
	dispatcher(get_op(OP_RRB), d, a, b);
	dispatcher(get_op(OP_PA), d, a, b);
}

void	sort_3_b_lt_sb(t_stack **a, t_stack **b, t_dispatch *d)
{
	dispatcher(get_op(OP_SB), d, a, b);
	dispatcher(get_op(OP_PA), d, a, b);
	dispatcher(get_op(OP_PA), d, a, b);
	dispatcher(get_op(OP_PA), d, a, b);
}

void	sort_3_b_gt(t_stack **a, t_stack **b, t_dispatch *d)
{
	int	n1;
	int	n2;
	int	n3;

	n1 = (*b)->index;
	n2 = (*b)->next->index;
	n3 = (*b)->next->next->index;
	if (n2 > n3)
	{
		dispatcher(get_op(OP_PA), d, a, b);
		dispatcher(get_op(OP_PA), d, a, b);
		dispatcher(get_op(OP_PA), d, a, b);
	}
	else if (n1 > n3)
	{
		dispatcher(get_op(OP_PA), d, a, b);
		dispatcher(get_op(OP_SB), d, a, b);
		dispatcher(get_op(OP_PA), d, a, b);
		dispatcher(get_op(OP_PA), d, a, b);
	}
	else
		sort_3_b_gt_rot(a, b, d);
}

void	sort_3_b_lt(t_stack **a, t_stack **b, t_dispatch *d)
{
	int	n1;
	int	n2;
	int	n3;

	n1 = (*b)->index;
	n2 = (*b)->next->index;
	n3 = (*b)->next->next->index;
	if (n2 > n3 && n1 > n3)
		sort_3_b_lt_sb(a, b, d);
	else if (n2 > n3)
	{
		dispatcher(get_op(OP_RB), d, a, b);
		dispatcher(get_op(OP_PA), d, a, b);
		dispatcher(get_op(OP_PA), d, a, b);
		dispatcher(get_op(OP_RRB), d, a, b);
		dispatcher(get_op(OP_PA), d, a, b);
	}
	else
		sort_3_b_lt_rot(a, b, d);
}
