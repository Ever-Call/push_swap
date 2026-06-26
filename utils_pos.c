/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_pos.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/18 19:06:32 by eguedes-          #+#    #+#             */
/*   Updated: 2026/06/19 16:19:33 by eguedes-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	set_positions(t_stack *stack)
{
	int		i;
	t_stack	*current;

	i = 0;
	current = stack;
	while (current)
	{
		current->pos = i;
		current = current->next;
		i++;
	}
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

int	get_max_value(t_stack *stack)
{
	t_stack	*node;

	node = get_max_node(stack);
	if (!node)
		return (INT_MIN);
	return (node->nbr);
}

void	set_target_in_b(t_stack *stack_a, t_stack *stack_b)
{
	t_stack	*current_a;
	t_stack	*current_b;
	t_stack	*target;
	long	closest_smaller;

	current_a = stack_a;
	while (current_a)
	{
		closest_smaller = LONG_MIN;
		target = NULL;
		current_b = stack_b;
		while (current_b)
		{
			if (current_b->nbr < current_a->nbr && 
				current_b->nbr > closest_smaller)
			{
				closest_smaller = current_b->nbr;
				target = current_b;
			}
			current_b = current_b->next;
		}
		get_max_value(stack_b);
		current_a->target = target;
		current_a = current_a->next;
	}
}

t_stack	*get_highest_node(t_stack *stack)
{
	t_stack	*highest;

	if (!stack)
		return (NULL);
	highest = stack;
	while (stack)
	{
		if (stack->nbr > highest->nbr)
			highest = stack;
		stack = stack->next;
	}
	return (highest);
}
