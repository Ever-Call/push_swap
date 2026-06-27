/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   turk_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/27 11:42:07 by eguedes-          #+#    #+#             */
/*   Updated: 2026/06/27 15:48:59 by eguedes-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

void	rotate_both(t_stack **a, t_stack **b, t_stack *cheapest, t_dispatch *d)
{
	while (cheapest->cost_a > 0 && cheapest->cost_b > 0)
	{
		dispatcher(get_op(OP_RR), d, a, b);
		cheapest->cost_a--;
		cheapest->cost_b--;
	}
	while (cheapest->cost_a < 0 && cheapest->cost_b < 0)
	{
		dispatcher(get_op(OP_RRR), d, a, b);
		cheapest->cost_a++;
		cheapest->cost_b++;
	}
}

void	finish_a(t_stack **a, t_stack *cheapest, t_dispatch *d)
{
	while (cheapest->cost_a > 0)
	{
		dispatcher(get_op(OP_RA), d, a, NULL);
		cheapest->cost_a--;
	}
	while (cheapest->cost_a < 0)
	{
		dispatcher(get_op(OP_RRA), d, a, NULL);
		cheapest->cost_a++;
	}
}

void	finish_b(t_stack **b, t_stack *cheapest, t_dispatch *d)
{
	while (cheapest->cost_b > 0)
	{
		dispatcher(get_op(OP_RB), d, NULL, b);
		cheapest->cost_b--;
	}
	while (cheapest->cost_b < 0)
	{
		dispatcher(get_op(OP_RRB), d, NULL, b);
		cheapest->cost_b++;
	}
}

void	move_cheapest(t_stack **a, t_stack **b, t_dispatch *d)
{
	t_stack	*cheapest;

	cheapest = get_cheapest_node(*a);
	printf("DEBUG: Executando movimento");
	rotate_both(a, b, cheapest, d);
	//finish_a(a, cheapest, d);
	//finish_b(b, cheapest, d);
	dispatcher(get_op(OP_PB), d, a, b);
}