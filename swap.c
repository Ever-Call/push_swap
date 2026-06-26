/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 12:55:28 by eguedes-          #+#    #+#             */
/*   Updated: 2026/06/18 16:19:59 by eguedes-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	swap_nodes(t_stack **top)
{
	t_stack	*first;
	t_stack	*second;

	if (!top || !*top || !(*top)->next)
		return ;
	first = *top;
	second = first->next;
	first->next = second->next;
	second->next = first;
	*top = second;
}

void	sa(t_stack **stack_a, t_stack **stack_b)
{
	(void)stack_b;
	swap_nodes(stack_a);
}

void	sb(t_stack **stack_a, t_stack **stack_b)
{
	(void)stack_a;
	swap_nodes(stack_b);
}

void	ss(t_stack **stack_a, t_stack **stack_b)
{
	swap_nodes(stack_a);
	swap_nodes(stack_b);
}
