/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_base.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 11:05:02 by eguedes-          #+#    #+#             */
/*   Updated: 2026/06/18 11:08:52 by eguedes-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	validate_dup(t_stack **stack_a, t_stack **stack_b)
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
				exit_error(stack_a, stack_b);
			aux = aux->next;
		}
		current = current->next;
	}
	return (1);
}
/*
int	validate_num(t_stack **stack_a, t_stack **stack_b)
{
	t_stack	*aux;

	aux = *stack_a;
	while (aux)
	{
		if (ft_isdigit(aux->nbr) == 0)
			exit_error(stack_a, stack_b);
		aux = aux->next;
	}
	return (1);
}*/
