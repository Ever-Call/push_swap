/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   turk_calc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/18 19:06:32 by eguedes-          #+#    #+#             */
/*   Updated: 2026/06/28 14:13:48 by eguedes-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

t_stack	*get_min_node(t_stack *stack)
{
	t_stack	*min;

	if (!stack)
		return (NULL);
	min = stack;
	while (stack)
	{
		if (stack->nbr < min->nbr)
			min = stack;
		stack = stack->next;
	}
	return (min);
}

t_stack	*get_max_node(t_stack *stack)
{
	t_stack	*max;

	if (!stack)
		return (NULL);
	max = stack;
	while (stack)
	{
		if (stack->nbr > max->nbr)
			max = stack;
		stack = stack->next;
	}
	return (max);
}

t_stack	*get_cheapest_node(t_stack *stack)
{
	t_stack	*cheapest;
	t_stack	*aux;
	int		min_cost;
	int		cost_a;
	int		cost_b;

	aux = stack;
	min_cost = INT_MAX;
	cheapest = NULL;
	while (aux)
	{
		cost_a = aux->cost_a;
		if (cost_a < 0)
			cost_a = cost_a * -1;
		cost_b = 0;
		if (cost_b < 0)
			cost_b = cost_b * -1;
		if ((cost_a + cost_b) < min_cost)
		{
			min_cost = cost_a + cost_b;
			cheapest = aux;
		}
		aux = aux->next;
	}
	return (cheapest);
}

void	set_target_in_b(t_stack *stack_a, t_stack *stack_b)
{
	t_stack	*current_a;
	t_stack	*current_b;
	t_stack	*target;
	long	close_small;

	current_a = stack_a;
	while (current_a)
	{
		close_small = LONG_MIN;
		target = NULL;
		current_b = stack_b;
		while (current_b)
		{
			if (current_b->nbr < current_a->nbr && current_b->nbr > close_small)
			{
				close_small = current_b->nbr;
				target = current_b;
			}
			current_b = current_b->next;
		}
		if (target == NULL)
			target = get_max_node(stack_b);
		current_a->target = target;
		current_a = current_a->next;
	}
}
