#include "push_swap.h"
// a stack já vai estar organizado com indices que representam a posição correta deles
void	quicksort_a(t_stack **stack_a, t_stack **stack_b, int size)
{
	int	count_pb;
	int	count_ra;
	int median;
	// talvez seria melhor nem usar o create index aqui
	// create_index(*stack_a);// seria melhor iniciar a lista já com os indices em vez de iniciar nos algoritmos de ordenação
	count_pb = 0;
	count_ra = 0;
	median = get(*stack_a, size);
	if (size <= 3)
		short_sort_a(stack_a);
	while(size > 0)
	{
		if ((*stack_a)->index < median && ++count_pb) // pivo fica
			pb(stack_a, stack_b);
		else if (stack_a->index >= median && ++count_ra)
			ra(stack_a, stack_b);
		size--;
	}
	while(count_ra-- > 0) // count_ra vai ser negativo depois de ser comparado com >0, mas não tem problema
		rra(stack_a, stack_b); // o numero de rra vai ser no maximo n/2 para corrigir o bloco e colocar no topo
	quicksort_a(stack_a, stack_b, size - count_pb)
	quicksort_b(stack_a, stack_b, count_pb)
}

void	quicksort_b(t_stack **stack_a, t_stack **stack_b, int size)
{
	int	count_pa;
	int	count_rb;
	// talvez seria melhor nem usar o create index aqui
	// create_index(*stack_a);// seria melhor iniciar a lista já com os indices em vez de iniciar nos algoritmos de ordenação
	count_pa = 0;
	count_rb = 0;
	median = get(*stack_b, size);
	if (size <= 3)
		short_sort_b(stack_a);
		return;
	while(size > 0)
	{
		if (stack_b->index > median && ++count_pa) // pivo fica
			pa(stack_a, stack_b);
		else if (stack_b->index <= median && ++count_rb)
			rb(stack_a, stack_b);
		size--;
	}
	while(count_rb-- > 0) // count_ra vai ser negativo depois de ser comparado com >0, mas não tem problema
		rrb(stack_a, stack_b); // o numero de rra vai ser no maximo n/2 para corrigir o bloco e colocar no topo
	quicksort_a(stack_a, stack_b, count_pa)
	quicksort_b(stack_a, stack_b, size - count_pa)
}

t_stack	*get_median(t_stack *stack, int size) // por enquanto o calcula da mediana se usa indices
{
	t_stack	lower;
	t_stack	max;

	if (!stack) // eu acho que este caso é impossivel de acontecer
		return (NULL);
	lower = stack;
	max = stack;
	if (!stack->next) // este caso nem deveria ser executado, quem deveria cuidar disto é próprio quicksort
		return	((lower->index + max->index)/2)
	while(stack && --size > 0)// é importante que se use pre-decrementação em size, ele inicia size -1
	{
		if (lower->index >  stack->next->index)
			lower = stack->next;
		if (max->index < stack->next->index)
			max = stack->next;
		stack = stack->next;
	}
	return ((lower->index + max->index)/2)
}

void	short_sort_a(t_stack **stack_a, int size)
{
	int	node_1;
	int	node_2;
	int	node_3;

	if (size == 3)
	{
		node_1 = (*stack_a)->index
		node_2 = (*stack_a)->next->index;
		node_3 = (*stack_a)->next->next->index;
		if (node_1 > node_2 && node_2 > node_3) 
		{
			sa(stack_a, stack_b);
			ra(stack_a, stack_b);
			sa(stack_a, stack_b);
			rra(stack_a, stack_b);
			sa(stack_a, stack_b);
		}
		else if (node_1 > node_2 && node_2 < node_3 && node_1 > node_3)
		{
			sa(stack_a, stack_b);
			ra(stack_a, stack_b);
			sa(stack_a, stack_b);
			rra(stack_a, stack_b);
		}
		else if (node_1 < node_2 && node_2 > node_3 && node_1 > node_3)
		{
			ra(stack_a, stack_b);
			sa(stack_a, stack_b);
			rra(stack_a, stack_b);
			sa(stack_a, stack_b);
		}
		else if (node_1 > node_2 && node_2 < node_3 && node_1 < node_3)
			sa(stack_a, stack_b);
		else if (node_1 < node_2 && node_2 > node_3 && node_1 < node_3)
		{
			ra(stack_a, stack_b);
			sa(stack_a, stack_b);
			rra(stack_a, stack_b);
		}
	}
	if (size == 2)
	{
		if ((*stack)->index > (*stack)->index)
			sa(stack_a, stack_b);
	}
}

