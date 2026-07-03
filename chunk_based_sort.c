/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunk_based_sort.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/01 16:52:14 by eguedes-          #+#    #+#             */
/*   Updated: 2026/07/03 13:15:16 by eguedes-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	ra_to_head(t_stack **stack, t_stack **target, t_dispatch *d)
{
	t_stack	*aux;
	int		count_ra;

	count_ra = 0;
	aux = *stack;
	while (aux != *target && ++count_ra)
		aux = aux->next;
	while (count_ra > 0 && count_ra--)
		dispatcher(get_op(OP_RA), d, stack, target);
}

static void	selection_sort_max(t_stack **a, t_stack **b, t_dispatch *d)
{
	t_stack	*aux;
	t_stack	*max;

	while (*b)
	{
		max = *b;
		aux = (*b)->next;
		while (aux)
		{
			if (max->nbr < aux->nbr)
				max = aux;
			aux = aux->next;
		}
		short_path_to_head_in_one_stack(b, &max);
		dispatcher(get_op(OP_PA), d, a, b);
	}
}

void	chunk_sort(t_stack **stack_a, t_stack **stack_b, t_dispatch *d)
{
	int		chunk;
	t_stack	*aux;
	int		range;
	int		i;

	range = 0;
	i = 0;
	chunk = ft_sqrt(ft_lstsize(*stack_a));
	while (*stack_a)
	{
		aux = *stack_a;
		while (aux && i < chunk + range)
		{
			if (aux->index >= range && aux->index <= chunk + range && ++i)
			{
				ra_to_head(stack_a, &aux, d);
				dispatcher(get_op(OP_PB), d, stack_a, stack_b);
				aux = *stack_a;
			}
			else
				aux = aux->next;
		}
		range = i;
	}
	selection_sort_max(stack_a, stack_b, d);
}
