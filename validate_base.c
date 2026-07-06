/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_base.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ecallisa <ecallisa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 11:05:02 by eguedes-          #+#    #+#             */
/*   Updated: 2026/07/06 18:00:00 by ecallisa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	validate_dup(t_stack **stack_a, t_stack **stack_b, char **split)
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
			{
				free_split(split);
				exit_error(stack_a, stack_b);
			}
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
