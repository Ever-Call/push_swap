/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_base.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ecallisa <ecallisa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 11:05:02 by eguedes-          #+#    #+#             */
/*   Updated: 2026/07/08 14:09:53 by ecallisa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	validate_dup(t_stack **stack_a)
{
	t_stack	*current;
	t_stack	*aux;

	current = *stack_a;
	while (current)
	{
		aux = current->next;
		while (aux)
		{
			if (current->nbr == aux->nbr)
				return (0);
			aux = aux->next;
		}
		current = current->next;
	}
	return (1);
}

int	validate_num(char *str)
{
	if (*str == '-' || *str == '+')
		str++;
	if (!*str)
		return (0);
	while (*str)
	{
		if (ft_isdigit(*str) == 0)
			return (0);
		str++;
	}
	return (1);
}

void	stack_size_three_sort(t_stack **a, t_stack **b, t_dispatch *d)
{
	int	node1;
	int	node2;
	int	node3;

	node1 = (*a)->index;
	node2 = (*a)->next->index;
	node3 = (*a)->next->next->index;
	if (node1 < node2 && node2 > node3 && node1 < node3)
	{
		dispatcher(get_op(OP_RA), d, a, b);
		dispatcher(get_op(OP_SA), d, a, b);
		dispatcher(get_op(OP_RRA), d, a, b);
	}
	if (node1 > node2 && node2 < node3 && node1 < node3)
		dispatcher(get_op(OP_SA), d, a, b);
	if (node1 < node2 && node2 > node3 && node1 > node3)
		dispatcher(get_op(OP_RRA), d, a, b);
	if (node1 > node2 && node2 < node3 && node1 > node3)
		dispatcher(get_op(OP_RA), d, a, b);
	if (node1 > node2 && node2 > node3)
	{
		dispatcher(get_op(OP_SA), d, a, b);
		dispatcher(get_op(OP_RRA), d, a, b);
	}
}
