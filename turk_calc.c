/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   turk_calc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/18 19:06:32 by eguedes-          #+#    #+#             */
/*   Updated: 2026/06/27 15:36:58 by eguedes-         ###   ########.fr       */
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
	int		min_cost;
	int		cost_a;
	int		cost_b;

	cheapest = stack;
	min_cost = INT_MAX;
	while (stack)
	{
		cost_a = stack->cost_a;
		if (cost_a < 0)
			cost_a = cost_a * -1;
		cost_b = stack->cost_b;
		if (cost_b < 0)
			cost_b = cost_b * -1;
		if ((cost_a + cost_b) < min_cost)
		{
			min_cost = cost_a + cost_b;
			cheapest = stack;
		}
		stack = stack->next;
		printf("DEBUG: Cheapest nbr: %d | Cost A: %d | Cost B: %d\n", 
			cheapest->nbr, cheapest->cost_a, cheapest->cost_b);
	}

	return (cheapest);
}

void	calculate_cost(t_stack **stack_a, t_stack **stack_b)
{
	int		size_a;
	int		size_b;
	t_stack	*current;

	size_a = ft_lstsize(*stack_a);
	size_b = ft_lstsize(*stack_b);
	current = *stack_a;
	while (current)
	{
		current->cost_a = current->pos;
		if (current->pos > size_a / 2)
			current->cost_a = (size_a - current->pos) * -1;
		current->cost_b = current->target->pos;
		if (current->target->pos > size_b / 2)
			current->cost_b = (size_b - current->target->pos) * -1;
		current = current->next;
	}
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
