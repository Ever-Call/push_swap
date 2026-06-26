/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_three.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 15:18:34 by eguedes-          #+#    #+#             */
/*   Updated: 2026/06/19 16:36:43 by eguedes-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_three(t_stack **stack_a, t_dispatch *d)
{
	t_stack *highest;

	highest = get_highest_node(*stack_a);
		if (*stack_a == highest)
			dispatcher(get_op(OP_RA), d, stack_a, NULL);
		else if ((*stack_a)->next == highest)
			dispatcher(get_op(OP_RRA), d, stack_a, NULL);
	if ((*stack_a)->nbr > (*stack_a)->next->nbr)
		dispatcher(get_op(OP_SA), d, stack_a, NULL);
}
