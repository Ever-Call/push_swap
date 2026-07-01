#include "push_swap.h"

int		sqrt(int num);
void	ra_to_head(t_stack **stack, t_stack **target);
void	selection_sort_max_for_chunk(t_stack **stack_a, t_stack **stack_b);// versão 2
void	short_path_to_head_in_one_stack(t_stack **stack, t_stack **target);// problema com target


void	chunk(t_stack **stack_a, t_stack **stack_b)
{
	int	chunk;
	t_stack	*aux;
	int range;
	int	i;

	range = 0;
	i = 0;
	aux = *stack_a;
	chunk = sqrt(ft_lstsize(*stack_a));
	create_index(*stack_a); // eu acho que precisa colocar -1 nos index dos nós antes de poder usar esta função
	while(*stack_a)
	{
		while(aux && i < chunk + range) // como chunk pode não cobrir todos o nós de forma correta, por exemplo em caso em que temos 10 nós a raiz seria 3(arrendodando sempre) no momento que estiver no quarto chunk teremos haverá um problema em 'aux' ele vai fazer NULL->next.
		{
			if (aux->index >= range && aux->index <= chunk + range)
			{
				ra_to_head(stack_a, &aux);
				pb(stack_a);
				aux = *stack_a;
				i++;
				continue;
			}
			aux = aux->next;
		}
		aux = *stack_a;
		range = i;
	}
	selection_sort_max_for_chunk(stack_a, stack_b);
}

int	sqrt(int num)
{
	int	i;

	if (num <= 0)
		return (0);
	i = 1;
	while(1)
	{
		if (i * i == num)
			return (i);
		else if (i * i > num)
			return (i - 1); // retorna um valor aproximado inteiro
		i++;
	}
}

void	ra_to_head(t_stack **stack, t_stack **target)
{
	t_stack	*aux;
	int		count_ra;

	count_ra = 0;
	aux = *stack;	// head
	while (aux != *target && ++count_ra) // seria como fazer ra
		aux = aux->next;
	while (count_ra > 0 && count_ra--)
		ra(stack);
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

void	selection_sort_max_for_chunk(t_stack **stack_a, t_stack **stack_b)// versão 2
{
	t_stack	*aux;
	t_stack	*max;

	while (*stack_b)
	{
		max = *stack_b;
		aux = (*stack_b)->next;
		while (aux)
		{
			if (max->nbr < aux->nbr)
				max = aux;
			aux = aux->next;
		}
		short_path_to_head_in_one_stack(stack_b, &max); // esta func rotaciona a stack de forma eficiente olhando para apenas 1 stack
		pa(stack_a, stack_b);
	}
}

// funções copiados do arquivo selection_sort.c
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
	while (aux && (-(--count_rra))) // seria como fazer rra, vai dar errado se tivermos uma lista de apenas 1 node
		aux = aux->next;
	if (count_ra < (-count_rra))
		ra_or_rra_n_times(stack, count_ra);
	else
		ra_or_rra_n_times(stack, count_rra);
}