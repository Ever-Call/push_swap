/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   turk_sort.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/27 11:55:14 by eguedes-          #+#    #+#             */
/*   Updated: 2026/07/02 16:52:16 by eguedes-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sort_a_to_b(t_stack **a, t_stack **b, t_dispatch *d)
{
	if (ft_lstsize(*a) > 3)
	{
		dispatcher(get_op(OP_PB), d, a, b);
		dispatcher(get_op(OP_PB), d, a, b);
	}
	while (ft_lstsize(*a) > 3)
	{
		set_positions(*a);
		set_positions(*b);
		set_target_in_b(*a, *b);
		calculate_cost(a, b);
		move_cheapest(a, b, d);
		set_positions(*a);
		set_positions(*b);
	}
}

static void	sort_b_to_a(t_stack **a, t_stack **b, t_dispatch *d)
{
	t_stack	*target;
	int		size_a;

	while (*b)
	{
		set_positions(*a);
		set_positions(*b);
		set_target_in_a(*a, *b);
		target = (*b)->target;
		size_a = ft_lstsize(*a);
		while (*a != target)
		{
			if (target->pos <= size_a / 2)
				dispatcher(get_op(OP_RA), d, a, b);
			else
				dispatcher(get_op(OP_RRA), d, a, b);
		}
		dispatcher(get_op(OP_PA), d, a, b);
	}
}

void	set_positions(t_stack *a)
{
	int		i;

	i = 0;
	while (a)
	{
		a->pos = i;
		i++;
		a = a->next;
	}
}

static void	align_final(t_stack **a, t_dispatch *d)
{
	t_stack	*min_node;
	int		size;

	set_positions(*a);
	min_node = get_min_node(*a);
	size = ft_lstsize(*a);
	while ((*a)->nbr != min_node->nbr)
	{
		if (min_node->pos <= size / 2)
			dispatcher(get_op(OP_RA), d, a, NULL);
		else
			dispatcher(get_op(OP_RRA), d, a, NULL);
	}
}

void	turk_sort(t_stack **a, t_stack **b, t_dispatch *d)
{
	sort_a_to_b(a, b, d);
	sort_three(a, d);
	sort_b_to_a(a, b, d);
	align_final(a, d);
	write(1, "turk", 4);
}
