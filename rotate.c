/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 14:12:28 by eguedes-          #+#    #+#             */
/*   Updated: 2026/06/19 15:36:14 by eguedes-         ###   ########.fr       */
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
	first->next = NULL;
	last->next = first;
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
