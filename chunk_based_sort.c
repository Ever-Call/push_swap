/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunk_based_sort.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/01 16:52:14 by eguedes-          #+#    #+#             */
/*   Updated: 2026/07/02 16:51:44 by eguedes-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ra_to_head(t_stack **stack, t_stack **target, t_dispatch *d)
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

//Pense bem: o seu objetivo final é que a stack_a termine perfeitamente ordenada. Como a stack_b 
//está cheia, o que você precisa fazer é sempre procurar o maior número absoluto de toda a stack_b 
//e mandá-lo para a stack_a. Como você mandou os números para a stack_b em chunks, os maiores 
//números já estarão "boiando" perto do topo, o que faz com que você gaste pouquíssimas rotações 
//para achá-los.

// void	selection_sort_max_for_chunk(t_stack **stack_a, t_stack **stack_b, int chunk) versão 1
// {
// 	t_stack	*aux;
// 	t_stack	*max;
// 	int		group;
// 	int		i;
	
// 	// por intuição, eu não tenho certeza, o algoritmo vai dar push de um chunk até que todos nós do mesmo grupo tenham ido para stack_a e só aí atulizamos o group, e nunca este algoritmos vai "andar" em outro chunk antes que os passos anteriores tenham sido completado.
// 	while (*stack_b) // serve apenas para verificar se nossa lista esta vazia
// 	{
// 		i = 0;
// 		max = *stack_b; // (*stack_b) == *stack_b
// 		group = (*stack_b)->pos;
// 		aux = (*stack_b)->next;
// 		while (aux) // isto só vai achar o maior indice dentro dentro do chunk, olhando para toda a stack_b
// 		{
// 			if (aux->pos == group && max->pos == group && max->index < aux->index)
// 			{
// 				max = aux;
// 				i++;
// 			}
// 			aux = aux->next;
// 			if (i == chunk)
// 			{
// 				group = (*stack_b)->pos;
// 				break;
// 			}
// 		}
// 		short_path_to_head_in_one_stack(stack_b, &max); // esta func rotaciona a stack de forma eficiente olhando para apenas 1 stack
// 		pa(stack_a, stack_b);
// 	}
// 	pa_n_times(stack_a, stack_b, ft_lstsize(*stack_b));
// }

void	selection_sort_max_for_chunk(t_stack **a, t_stack **b, t_dispatch *d)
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

void	chunk(t_stack **stack_a, t_stack **stack_b, t_dispatch *d)
{
	int		chunk;
	t_stack	*aux;
	int		range;
	int		i;

	range = 0;
	i = 0;
	aux = *stack_a;
	chunk = ft_sqrt(ft_lstsize(*stack_a));
	while(*stack_a)
	{
		while(aux && i < chunk + range)
		{
			if (aux->index >= range && aux->index <= chunk + range)
			{
				ra_to_head(stack_a, &aux, d);
				dispatcher(get_op(OP_PB), d, stack_a, stack_b);
				aux = *stack_a;
				i++;
				continue;
			}
			aux = aux->next;
		}
		aux = *stack_a;
		range = i;
	}
	selection_sort_max_for_chunk(stack_a, stack_b, d);
	write(1, "chunk", 5);
}
