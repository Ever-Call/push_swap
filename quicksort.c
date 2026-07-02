/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quicksort.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/02 16:05:29 by eguedes-          #+#    #+#             */
/*   Updated: 2026/07/02 16:33:24 by eguedes-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	quicksort_b(t_stack **a, t_stack **b, int size, t_dispatch *d);
int 	*get_median(t_stack *stack, int size);
void	short_sort_a(t_stack **a, t_stack **b, int size, t_dispatch *d);
void	short_sort_b(t_stack **a, t_stack **b, int size, t_dispatch *d);

void	quicksort_a(t_stack **a, t_stack **b, int size, t_dispatch *d)
{
	int count_pb;
	int count_ra;
	int median;
	int size_aux;
	
	count_pb = 0;
	count_ra = 0;
	size_aux = size;
	median = get(*a, size);
	if (size_aux <= 3)
	{
		short_sort_a(a, b, size, d);
		return;
	}
	while(size_aux > 0)
	{
		if ((*a)->index < median && ++count_pb) // pivo fica
			dispatcher(get_op(OP_PB), d, a, b);// pb(stack_a, stack_b);
		else if ((*a)->index >= median && ++count_ra)
			dispatcher(get_op(OP_RA), d, a, b);// ra(stack_a, stack_b);
		size_aux--;
	}
	if (size < ft_lstsize(*a)) // Isto serve para não gastar movimentos na primeira divisção de elementos entre as duas stacks
	{
		while(count_ra-- > 0) // count_ra vai ser negativo depois de ser comparado com >0, mas não tem problema
			dispatcher(get_op(OP_RRA), d,*a,*b);// rra(stack_a, stack_b); // o numero de rra vai ser no maximo n/2 para corrigir o bloco e colocar no topo
	}
	quicksort_a(a, b, size - count_pb, d);
	quicksort_b(a, b, count_pb, d);
}

void	quicksort_b(t_stack **stack_a, t_stack **stack_b, int size, t_dispatch *d)
{
	int count_pa;
	int count_rb;
	int size_aux;
	int	median;
	// talvez seria melhor nem usar o create index aqui
	// create_index(*stack_a);// seria melhor iniciar a lista já com os indices em vez de iniciar nos algoritmos de ordenação
	count_pa = 0;
	count_rb = 0;
	size_aux = size;
	median = get_median(*stack_b, size);
	if (size_aux <= 3)
	{
		short_sort_b(stack_a, stack_b, size, d);
		return;
	}
	while(size_aux > 0)
	{
		if ((*stack_b)->index > median && ++count_pa) // pivo fica
			dispatcher(get_op(OP_PA), d, stack_a, stack_b);// pa(stack_a, stack_b);
		else if ((*stack_b)->index <= median && ++count_rb)
			dispatcher(get_op(OP_RB), d, stack_a, stack_b);// rb(stack_a, stack_b);
		size_aux--;
	}
	while(count_rb-- > 0) // count_ra vai ser negativo depois de ser comparado com >0, mas não tem problema
		dispatcher(get_op(OP_RRB), d, stack_a, stack_b);// rrb(stack_a, stack_b); // o numero de rra vai ser no maximo n/2 para corrigir o bloco e colocar no topo
	quicksort_a(stack_a, stack_b, count_pa, d);
	quicksort_b(stack_a, stack_b, size - count_pa, d);
}

int *get_median(t_stack *stack, int size)// por enquanto o calcula da mediana se usa indices
{
	t_stack *lower;
	t_stack *max;

	lower = stack;
	max = stack;
	while(stack && --size > 0)// é importante que se use pre-decrementação em size, ele inicia size -1
	{
		if (lower->index > stack->next->index)
			lower = stack->next;
		if (max->index < stack->next->index)
			max = stack->next;
		stack = stack->next;
	}
	return ((lower->index + max->index)/2);
}

void	short_sort_a(t_stack **stack_a, t_stack **stack_b, int size, t_dispatch *d)
{
	int node_1;
	int node_2;
	int node_3;

	if (size == 3)
	{
		node_1 = (*stack_a)->index;
		node_2 = (*stack_a)->next->index;
		node_3 = (*stack_a)->next->next->index;
		if (node_1 > node_2 && node_2 > node_3) 
		{
			dispatcher(get_op(OP_SA), d, stack_a, stack_b);// sa(stack_a, stack_b);
			dispatcher(get_op(OP_RA), d, stack_a, stack_b);// ra(stack_a, stack_b);
			dispatcher(get_op(OP_SA), d, stack_a, stack_b);// sa(stack_a, stack_b);
			dispatcher(get_op(OP_RRA), d, stack_a, stack_b);// rra(stack_a, stack_b);
			dispatcher(get_op(OP_SA), d, stack_a, stack_b);// sa(stack_a, stack_b);
		}
		else if (node_1 > node_2 && node_2 < node_3 && node_1 > node_3)
		{
			dispatcher(get_op(OP_SA), d, stack_a, stack_b);// sa(stack_a, stack_b);
			dispatcher(get_op(OP_RA), d, stack_a, stack_b);// ra(stack_a, stack_b);
			dispatcher(get_op(OP_SA), d, stack_a, stack_b);// sa(stack_a, stack_b);
			dispatcher(get_op(OP_RRA), d, stack_a, stack_b);// rra(stack_a, stack_b);
		}
		else if (node_1 < node_2 && node_2 > node_3 && node_1 > node_3)
		{
			dispatcher(get_op(OP_RA), d, stack_a, stack_b);// ra(stack_a, stack_b);
			dispatcher(get_op(OP_SA), d, stack_a, stack_b);// sa(stack_a, stack_b);
			dispatcher(get_op(OP_RRA), d, stack_a, stack_b);// rra(stack_a, stack_b);
			dispatcher(get_op(OP_SA), d, stack_a, stack_b);// sa(stack_a, stack_b);
		}
		else if (node_1 > node_2 && node_2 < node_3 && node_1 < node_3)
			sa(stack_a, stack_b);
		else if (node_1 < node_2 && node_2 > node_3 && node_1 < node_3)
		{
			dispatcher(get_op(OP_RA), d, stack_a, stack_b);// ra(stack_a, stack_b);
			dispatcher(get_op(OP_SA), d, stack_a, stack_b);// sa(stack_a, stack_b);
			dispatcher(get_op(OP_RRA), d, stack_a, stack_b);// rra(stack_a, stack_b);
		}
	}
	if (size == 2)
	{
		if ((*stack_a)->index > (*stack_a)->index)
			dispatcher(get_op(OP_SA), d, stack_a, stack_b);// sa(stack_a, stack_b);
	}
}

void	short_sort_b(t_stack **stack_a, t_stack **stack_b, int size, t_dispatch *d)
{
	int node_1;
	int node_2;
	int node_3;

	if (size == 3)
	{
		node_1 = (*stack_b)->index;
		node_2 = (*stack_b)->next->index;
		node_3 = (*stack_b)->next->next->index;
		if (node_1 > node_2 && node_2 > node_3) 
		{
			dispatcher(get_op(OP_PA), d, stack_a, stack_b);// pa(stack_a, stack_b);
			dispatcher(get_op(OP_PA), d, stack_a, stack_b);// pa(stack_a, stack_b);
			dispatcher(get_op(OP_PA), d, stack_a, stack_b);// pa(stack_a, stack_b);
		}
		else if (node_1 > node_2 && node_2 < node_3 && node_1 > node_3)
		{
			dispatcher(get_op(OP_PA), d, stack_a, stack_b);// pa(stack_a, stack_b);
			dispatcher(get_op(OP_SB), d, stack_a, stack_b);// sb(stack_a, stack_b);
			dispatcher(get_op(OP_PA), d, stack_a, stack_b);// pa(stack_a, stack_b);
			dispatcher(get_op(OP_PA), d, stack_a, stack_b);// pa(stack_a, stack_b);
		}
		else if (node_1 < node_2 && node_2 > node_3 && node_1 > node_3)
		{
			dispatcher(get_op(OP_SB), d, stack_a, stack_b);// sb(stack_a, stack_b);
			dispatcher(get_op(OP_PA), d, stack_a, stack_b);// pa(stack_a, stack_b);
			dispatcher(get_op(OP_PA), d, stack_a, stack_b);// pa(stack_a, stack_b);
			dispatcher(get_op(OP_PA), d, stack_a, stack_b);// pa(stack_a, stack_b);
		}
		else if (node_1 > node_2 && node_2 < node_3 && node_1 < node_3)
		{
			dispatcher(get_op(OP_RB), d, stack_a, stack_b);// rb(stack_a, stack_b);
			dispatcher(get_op(OP_RB), d, stack_a, stack_b);// rb(stack_a, stack_b);
			dispatcher(get_op(OP_PA), d, stack_a, stack_b);// pa(stack_a, stack_b);
			dispatcher(get_op(OP_RRB), d, stack_a, stack_b);// rrb(stack_a, stack_b);
			dispatcher(get_op(OP_RRB), d, stack_a, stack_b);// rrb(stack_a, stack_b);
			dispatcher(get_op(OP_PA), d, stack_a, stack_b);// pa(stack_a, stack_b);
			dispatcher(get_op(OP_PA), d, stack_a, stack_b);// pa(stack_a, stack_b);
		}
		else if (node_1 < node_2 && node_2 > node_3 && node_1 < node_3)
		{
			dispatcher(get_op(OP_RB), d, stack_a, stack_b);// rb(stack_a, stack_b);
			dispatcher(get_op(OP_PA), d, stack_a, stack_b);// pa(stack_a, stack_b);
			dispatcher(get_op(OP_PA), d, stack_a, stack_b);// pa(stack_a, stack_b);
			dispatcher(get_op(OP_RRB), d, stack_a, stack_b);// rrb(stack_a, stack_b);
			dispatcher(get_op(OP_PA), d, stack_a, stack_b);// pa(stack_a, stack_b);
		}
		else if (node_1 < node_2 && node_2 < node_3)
		{
			dispatcher(get_op(OP_RB), d, stack_a, stack_b);// rb(stack_a, stack_b);
			dispatcher(get_op(OP_RB), d, stack_a, stack_b);// rb(stack_a, stack_b);
			dispatcher(get_op(OP_PA), d, stack_a, stack_b);// pa(stack_a, stack_b);
			dispatcher(get_op(OP_RRB), d, stack_a, stack_b);// rrb(stack_a, stack_b);
			dispatcher(get_op(OP_PA), d, stack_a, stack_b);// pa(stack_a, stack_b);
			dispatcher(get_op(OP_RRB), d, stack_a, stack_b);// rrb(stack_a, stack_b);
			dispatcher(get_op(OP_PA), d, stack_a, stack_b);// pa(stack_a, stack_b);
		}
	}
	if (size == 2)
	{
		if ((*stack_b)->index < (*stack_b)->next->index)
			dispatcher(get_op(OP_SB), d, stack_a, stack_b);// sa(stack_a, stack_b);
		dispatcher(get_op(OP_PA), d, stack_a, stack_b);
		dispatcher(get_op(OP_PA), d, stack_a, stack_b);
	}
	if (size == 1)
		dispatcher(get_op(OP_PA), d, stack_a, stack_b);
}
