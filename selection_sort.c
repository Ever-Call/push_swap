/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   selection_sort.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/27 14:34:09 by eguedes-          #+#    #+#             */
/*   Updated: 2026/06/27 14:54:27 by eguedes-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
// simple case
// esta função não deve ser testada com 1 nó
// ela encontra o caminho mais curto para uma unico stack para target
// e esta função nunca deveria ser chamada se tiver apeanas 1 nó, fazer na main um if
void	ra_or_rra_n_times(t_stack **stack_a, int n)
{
	while (n > 0)
	{
		ra(stack_a, NULL);
		n--;
	}
	while (n < 0)
	{
		rra(stack_a, NULL);
		n++;
	}
}

void	pa_n_times(t_stack **stack_a, t_stack **stack_b, int n)
{
	while(n > 0)
	{
		pa(stack_a, stack_b);
		n--;
	}
}

void	short_path_to_head_in_one_stack(t_stack **stack, t_stack **target)// problema com target
{
	t_stack	*aux;
	int		count_ra;
	int		count_rra;

	count_ra = 0;
	count_rra = 0;
	aux = *stack;	// head
	while (aux != *target && ++count_ra) // seria como fazer ra
		aux = aux->next;
	aux = *target;
	while (aux && (-(--count_rra))) // vai dar errado se tivermos uma lista de apenas 1 node
		aux = aux->next;
	if (count_ra < (-count_rra))
		ra_or_rra_n_times(stack, count_ra);
	else
		ra_or_rra_n_times(stack, count_rra);
}

void	selection_sort(t_stack **stack_a, t_stack **stack_b)
{
	t_stack	*aux_1;
	t_stack	*aux_2;
	t_stack	*min;

	aux_1 = *stack_a;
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
		short_path_to_head_in_one_stack(stack_a, &min); // esta func rotaciona a stack de forma eficiente olhando para apenas 1 stack
		pb(stack_a, stack_b);
		aux_1 = *stack_a; // isso porque demos um push no head da stack A, entao precisamos atualizar
	}
	pa_n_times(stack_a, stack_b, ft_lstsize(*stack_b));
}