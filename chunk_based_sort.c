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

// função parecido dentro selection_sort.c!! este só mexe na stack_b
void	rb_or_rrb_n_times(t_stack **a, t_stack **b, int n, t_dispatch *d)
{
	while (n > 0)
	{
		dispatcher(get_op(OP_RB), d, a, b);//rb(a, NULL);
		n--;
	}
	while (n < 0)
	{
		dispatcher(get_op(OP_RRB), d, a, b);//rrb(a, NULL);
		n++;
	}
}


// short_path diferente do selection_sort!! este só mexe na stack_b
static void	short_path(t_stack **b, t_stack **a, t_stack **targ, t_dispatch *d)
{
	t_stack	*aux;
	int		count_rb;
	int		count_rrb;

	count_rb = 0;
	count_rrb = 0;
	aux = *b;
	while (aux != *targ && ++count_rb)
		aux = aux->next;
	aux = *targ;
	while (aux && (-(--count_rrb)))
		aux = aux->next;
	if (count_rb < (-count_rrb))
		rb_or_rrb_n_times(a, b, count_rb, d);
	else
		rb_or_rrb_n_times(a, b, count_rrb, d);
}

static void	ra_to_head(t_stack **a, t_stack **b, t_stack **targ, t_dispatch *d)
{
	t_stack	*aux;
	int		count_ra;

	count_ra = 0;
	aux = *a;
	while (aux != *targ && ++count_ra)
		aux = aux->next;
	while (count_ra > 0 && count_ra--)
		dispatcher(get_op(OP_RA), d, a, b);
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
		short_path(b, a, &max, d);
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
				ra_to_head(stack_a, stack_b, &aux, d);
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
