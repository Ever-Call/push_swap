/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quicksort.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/02 18:40:40 by eguedes-          #+#    #+#             */
/*   Updated: 2026/07/05 13:21:22 by eguedes-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_median(t_stack *stack, int size)
{
	t_stack	*lower;
	t_stack	*max;

	lower = stack;
	max = stack;
	while (stack && --size > 0)
	{
		if (lower->index > stack->next->index)
			lower = stack->next;
		if (max->index < stack->next->index)
			max = stack->next;
		stack = stack->next;
	}
	return ((lower->index + max->index) / 2);
}

static int	if_size_3(t_stack **a, t_stack **b, int size, t_dispatch *d)
{
	// int	lst_size;

	// lst_size = (int)ft_lstsize(*a);
	if (size <= 3)
	{
		short_sort_a(a, b, size, d);
		return (1);
	}
	return (0);
}

static int	if_size_3b(t_stack **a, t_stack **b, int size, t_dispatch *d)
{
	if (size <= 3)
	{
		short_sort_b(a, b, size, d);
		return (1);
	}
	return (0);
}

void	quicksort(t_stack **a, t_stack **b, int size, t_dispatch *d)
{
	int	count_pb;
	int	count_ra;
	int	median;
	int	size_aux;
	int	original_size;

	count_pb = 0;
	count_ra = 0;
	size_aux = size;
	original_size = ft_lstsize(*a);
	median = get_median(*a, size);
	if (if_size_3(a, b, size, d))
		return ;
	while (size_aux-- > 0)
	{
		if ((*a)->index < median && ++count_pb)
			dispatcher(get_op(OP_PB), d, a, b);
		else if ((*a)->index >= median && ++count_ra)
			dispatcher(get_op(OP_RA), d, a, b);
	}
	if (size < original_size)
		while (count_ra-- > 0)
			dispatcher(get_op(OP_RRA), d, a, b);
	quicksort(a, b, size - count_pb, d);
	quicksort_b(a, b, count_pb, d);
}

void	quicksort_b(t_stack **a, t_stack **b, int size, t_dispatch *d)
{
	int	count_pa;
	int	count_rb;
	int	size_aux;
	int	median;
	int	original_size;

	if (if_size_3b(a, b, size, d))
		return ;
	count_pa = 0;
	count_rb = 0;
	size_aux = size;
	original_size = ft_lstsize(*b);
	median = get_median(*b, size);
	while (size_aux-- > 0)
	{
		if ((*b)->index > median && ++count_pa)
			dispatcher(get_op(OP_PA), d, a, b);
		else if ((*b)->index <= median && ++count_rb)
			dispatcher(get_op(OP_RB), d, a, b);
	}
	if (size < original_size)
		while (count_rb-- > 0)
			dispatcher(get_op(OP_RRB), d, a, b);
	quicksort(a, b, count_pa, d);
	quicksort_b(a, b, size - count_pa, d);
}
