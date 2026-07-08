/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   selection_sort.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ecallisa <ecallisa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/27 14:34:09 by eguedes-          #+#    #+#             */
/*   Updated: 2026/07/08 14:12:00 by ecallisa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	ra_or_rra_n_times(t_stack **a, t_stack **b, int n, t_dispatch *d)
{
	while (n > 0)
	{
		dispatcher(get_op(OP_RA), d, a, b);
		n--;
	}
	while (n < 0)
	{
		dispatcher(get_op(OP_RRA), d, a, b);
		n++;
	}
}

static void	pa_n_times(t_stack **a, t_stack **b, int n, t_dispatch *d)
{
	while (n > 0)
	{
		dispatcher(get_op(OP_PA), d, a, b);
		n--;
	}
}

static void	short_path(t_stack **a, t_stack **b, t_stack **targ, t_dispatch *d)
{
	t_stack	*aux;
	int		count_ra;
	int		count_rra;

	count_ra = 0;
	count_rra = 0;
	aux = *a;
	while (aux != *targ && ++count_ra)
		aux = aux->next;
	aux = *targ;
	while (aux && (-(--count_rra)))
		aux = aux->next;
	if (count_ra < (-count_rra))
		ra_or_rra_n_times(a, b, count_ra, d);
	else
		ra_or_rra_n_times(a, b, count_rra, d);
}

void	selection_sort(t_stack **a, t_stack **b, t_dispatch *d)
{
	t_stack	*aux_1;
	t_stack	*aux_2;
	t_stack	*min;

	if (ft_lstsize(*a) == 3)
	{
		stack_size_three_sort(a, b, d);
		return ;
	}
	aux_1 = *a;
	while (aux_1)
	{
		min = aux_1;
		aux_2 = aux_1->next;
		while (aux_2)
		{
			if (min->nbr > aux_2->nbr)
				min = aux_2;
			aux_2 = aux_2->next;
		}
		short_path(a, b, &min, d);
		dispatcher(get_op(OP_PB), d, a, b);
		aux_1 = *a;
	}
	pa_n_times(a, b, ft_lstsize(*b), d);
}
