/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   turk_utils2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/27 12:10:51 by eguedes-          #+#    #+#             */
/*   Updated: 2026/06/27 14:03:55 by eguedes-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	set_target_in_a(t_stack *stack_a, t_stack *stack_b)
{
	t_stack	*current_a;
	t_stack	*current_b;
	t_stack	*target;
	long	close_large;

	current_b = stack_b;
	while (current_b)
	{
		close_large = INT_MAX;
		target = NULL;
		current_a = stack_a;
		while (current_a)
		{
			if (current_a->nbr < current_b->nbr && current_a->nbr > close_large)
			{
				close_large = current_a->nbr;
				target = current_a;
			}
			current_a = current_a->next;
		}
		if (target == NULL)
			target = get_max_node(stack_a);
		current_b->target = target;
		current_b = current_b->next;
	}
}

void	sort_three(t_stack **stack_a, t_dispatch *d)
{
	t_stack	*highest;

	highest = get_max_node(*stack_a);
	if (*stack_a == highest)
		dispatcher(get_op(OP_RA), d, stack_a, NULL);
	else if ((*stack_a)->next == highest)
		dispatcher(get_op(OP_RRA), d, stack_a, NULL);
	if ((*stack_a)->nbr > (*stack_a)->next->nbr)
		dispatcher(get_op(OP_SA), d, stack_a, NULL);
}
