/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 14:12:28 by eguedes-          #+#    #+#             */
/*   Updated: 2026/06/28 11:46:03 by eguedes-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rotate(t_stack **top)
{
	t_stack	*first;
	t_stack	*last;

	if (!top || !*top || !((*top)->next))
		return ;
	first = *top;
	last = get_last_node(*top);
	*top = first->next;
	last->next = first;
	first->next = NULL;
}

void	ra(t_stack **stack_a, t_stack **stack_b)
{
	(void)stack_b;
	rotate(stack_a);
}

void	rb(t_stack **stack_a, t_stack **stack_b)
{
	(void)stack_a;
	rotate(stack_b);
}

void	rr(t_stack **stack_a, t_stack **stack_b)
{
	rotate(stack_a);
	rotate(stack_b);
}
