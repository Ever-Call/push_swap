/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   turk_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/27 11:42:07 by eguedes-          #+#    #+#             */
/*   Updated: 2026/06/28 14:46:56 by eguedes-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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
	int	size_a;

	size_a = ft_lstsize(*a);
	while (*a != cheapest)
	{
		if (cheapest->pos <= size_a / 2)
			dispatcher(get_op(OP_RA), d, a, NULL);
		else
			dispatcher(get_op(OP_RRA), d, a, NULL);
	}
}

void	finish_b(t_stack **b, t_stack *cheapest, t_dispatch *d)
{
	int		size_b;
	t_stack	*target;

	target = cheapest->target;
	size_b = ft_lstsize(*b);
	while (*b != target)
	{
		if (target->pos <= size_b / 2)
			dispatcher(get_op(OP_RB), d, NULL, b);
		else
			dispatcher(get_op(OP_RRB), d, NULL, b);
	}
}

void	move_cheapest(t_stack **a, t_stack **b, t_dispatch *d)
{
	t_stack	*cheapest;

	cheapest = get_cheapest_node(*a);
	if (!cheapest)
		return ;
	rotate_both(a, b, cheapest, d);
	finish_a(a, cheapest, d);
	finish_b(b, cheapest, d);
	if (ft_lstsize(*a) > 0)
		dispatcher(get_op(OP_PB), d, a, b);
}

void	calculate_cost(t_stack **stack_a, t_stack **stack_b)
{
	int		size_a;
	int		size_b;
	t_stack	*current;

	size_a = ft_lstsize(*stack_a);
	size_b = ft_lstsize(*stack_b);
	current = *stack_a;
	while (current)
	{
		current->cost_a = current->pos;
		if (current->pos > size_a / 2)
			current->cost_a = (current->pos - size_a);
		current->cost_b = current->target->pos;
		if (current->target->pos > size_b / 2)
			current->cost_b = (current->target->pos - size_b);
		current = current->next;
	}
}
