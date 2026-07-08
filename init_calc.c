/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_calc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ecallisa <ecallisa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 16:57:14 by eguedes-          #+#    #+#             */
/*   Updated: 2026/07/08 14:08:39 by ecallisa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	calc_disorder(t_stack **stack_a, size_t *mistakes, size_t *total_pairs)
{
	t_stack	*i;
	t_stack	*j;

	i = *stack_a;
	while (i)
	{
		j = i->next;
		while (j)
		{
			*total_pairs += 1;
			if (i->nbr > j->nbr)
			{
				*mistakes += 1;
			}
			j = j->next;
		}
		i = i->next;
	}
}

float	compute_disorder(t_stack **stack_a)
{
	size_t	mistakes;
	size_t	total_pairs;

	mistakes = 0;
	total_pairs = 0;
	calc_disorder(stack_a, &mistakes, &total_pairs);
	return ((float)mistakes / (float)total_pairs);
}

static t_stack	*get_highest(t_stack *stack_a)
{
	t_stack	*highest;
	t_stack	*aux;
	int		max_value;

	aux = stack_a;
	highest = NULL;
	while (aux)
	{
		if (aux->index == -1)
		{
			if (highest == NULL || aux->nbr > max_value)
			{
				max_value = aux->nbr;
				highest = aux;
			}
		}
		aux = aux->next;
	}
	return (highest);
}

void	create_index(t_stack *stack_a)
{
	size_t	size;
	t_stack	*highest;

	size = ft_lstsize(stack_a);
	while (size > 0)
	{
		highest = get_highest(stack_a);
		if (highest)
			highest->index = size;
		else
			break ;
		size--;
	}
}
