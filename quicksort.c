/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quicksort.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/26 16:32:04 by eguedes-          #+#    #+#             */
/*   Updated: 2026/06/27 12:35:23 by eguedes-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	comp_stack_ab(t_stack *stack_a, t_stack *stack_b, t_dispatch *d)
{
	size_t	pivot;
	size_t	total;

	total = ft_lstsize(stack_a) + ft_lstsize(stack_b);
	pivot = total / 2;
	if (stack_a->index < pivot)
	{
		dispatcher(get_op(OP_PB), d, stack_a, stack_b);
		return (1);
	}
	return (0);
}

void	r(t_stack **a, t_stack **b, t_dispatch *d)
{
	t_stack	*la;
	t_stack	*lb;

	la = get_last_node(a);
	lb = get_last_node(b);
	if ((*a)->index > la->index && (*b)->index < lb->index)
		dispatcher(get_op(OP_RR), d, a, b);
	else if ((*a)->index > la->index)
		dispatcher(get_op(OP_RA), d, a, b);
	else if ((*b)->index < lb->index)
		dispatcher(get_op(OP_RB), d, a, b);
}

void	quicksort(t_stack **stack_a, t_stack **stack_b, t_dispatch *d)
{
	int		len_a;
	int		len_b;
	t_stack	*l_a;
	t_stack	*l_b;

	len_a = ft_lstsize(*stack_a);
	len_b = ft_lstsize(*stack_b);
	while (len_a > len_b)
	{
		l_a = get_last_node(stack_a);
		l_b = get_last_node(stack_b);
		r(stack_a, stack_b, d);
		if (comp_stack_ab(*stack_a, *stack_b, d) == 1)
		{
			len_a--;
			len_b++;
		}
		else
			dispatcher(get_op(OP_RA), d, stack_a, stack_b);
		dispatcher(get_op(OP_RA), d, stack_a, stack_b);
	}
}
