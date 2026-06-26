/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rev_rotate.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 15:14:26 by eguedes-          #+#    #+#             */
/*   Updated: 2026/06/18 16:24:06 by eguedes-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_stack	*get_sec_last_node(t_stack *node)
{
	t_stack	*aux;

	if (!node)
		return (NULL);
	aux = node;
	while (aux->next->next != NULL)
		aux = aux->next;
	return (aux);
}

static void	rev_rotate(t_stack **top)
{
	t_stack	*sec_last;
	t_stack	*last;

	if (!top || !*top || !((*top)->next))
		return ;
	sec_last = get_sec_last_node(*top);
	last = sec_last->next;
	sec_last->next = NULL;
	last->next = *top;
	*top = last;
}

void	rra(t_stack **stack_a, t_stack **stack_b)
{
	(void)stack_b;
	rev_rotate(stack_a);
}

void	rrb(t_stack **stack_a, t_stack **stack_b)
{
	(void)stack_a;
	rev_rotate(stack_b);
}

void	rrr(t_stack **stack_a, t_stack **stack_b)
{
	rev_rotate(stack_a);
	rev_rotate(stack_b);
}
