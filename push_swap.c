/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ecallisa <ecallisa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/18 13:23:09 by eguedes-          #+#    #+#             */
/*   Updated: 2026/07/06 18:02:33 by ecallisa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

// esta função precisa sair no canal 2 que é equivalente ao stderr, pra precisamos fazer
// uma pequena mudança na ft_printf, mexer em write...
static void	bench(t_dispatch *d, t_strategy strategy)
{
	char		*str;
	int			total;
	t_counters	c;

	c = d->counters;
	total = c.sa + c.sb + c.ss + c.pa + c.pb + c.ra
		+ c.rb + c.rr + c.rra + c.rrb + c.rrr;
	if (d->init_disord < 0.2)
		str = "Adaptive / O(n^2)";
	else if (d->init_disord >= 0.2 && d->init_disord < 0.5)
		str = "Adaptive / O(n√n)";
	else if (d->init_disord >= 0.5)
		str = "Adaptive / O(nlogn)";
	if (strategy == SIMPLE)
		str = "Simple / O(n^2)";
	if (strategy == MEDIUM)
		str = "Medium / O(n√n)";
	if (strategy == COMPLEX)
		str = "Complex / O(nlogn)";
	print("[BENCH] disorder: %d,%d%"
		"\n[BENCH] strategy: %s\n[BENCH] Total ops: %d"
		"\n[BENCH] sa: %d sb: %d ss: %d pa: %d pb: %d"
		"\n[BENCH] ra: %d rb: %d rr: %d rra: %d rrb: %d: rrr: %d\n",
		f_to_integer(d->init_disord), f_to_decimal(d->init_disord), str, total,
		c.sa, c.sb, c.ss, c.pa, c.pb, c.ra, c.rb, c.rr, c.rra, c.rrb, c.rrr);
}

// void	print_stacks(t_stack *a, t_stack *b, t_dispatch *d, t_strategy s)
// {
// 	t_stack	*walker;

// 	walker = a;
// 	printf("\n--- ESTADO DA PILHA ---\n");
// 	printf("A: ");
// 	while (walker)
// 	{
// 		printf("%d ", walker->nbr);
// 		walker = walker->next;
// 	}
// 	printf("\nB: ");
// 	while (b)
// 	{
// 		printf("%d ", b->nbr);
// 		b = b->next;
// 	}
// 	d->current_disord = compute_disorder(&a);
// 	printf("Desordem inicial = %f%%\n", d->init_disord);
// 	printf("Desordem final = %f%%\n", d->current_disord);
// 	printf("Algoritmo final = %s", get_strategy_name(s));
// 	printf("\n-----------------------\n");
// }

static int	get_flags(int *ac, char ***av, t_strategy *strategy, t_dispatch *d)
{
	while (*ac > 1 && (*av)[1] && (*av)[1][0] == '-' && (*av)[1][1] == '-')
	{
		if (ft_strncmp((*av)[1], "--simple", 9) == 0)
			*strategy = SIMPLE;
		else if (ft_strncmp((*av)[1], "--medium", 9) == 0)
			*strategy = MEDIUM;
		else if (ft_strncmp((*av)[1], "--complex", 10) == 0)
			*strategy = COMPLEX;
		else if (ft_strncmp((*av)[1], "--adaptive", 11) == 0)
			*strategy = ADAPTIVE;
		else if (ft_strncmp((*av)[1], "--bench", 8) == 0)
			d->is_bench = 1;
		else
			return (0);
		(*av)++;
		if (!(*av)[1])
			exit_error(NULL, NULL);
		(*ac)--;
	}
	return (1);
}

static t_strategy	calc_adaptive(t_dispatch *d)
{
	if (d->init_disord == 0)
		return (SIMPLE);
	else if (d->init_disord < 0.2)
		return (SIMPLE);
	else if (d->init_disord >= 0.2 && d->init_disord < 0.5)
		return (MEDIUM);
	else
		return (COMPLEX);
}

static void	set_run(t_stack **a, t_stack **b, t_dispatch *d, t_strategy strat)
{
	size_t		size_a;

	size_a = ft_lstsize(*a);
	d->init_disord = compute_disorder(a);
	d->current_disord = d->init_disord;
	if (d->init_disord == 0)
		return ;
	if (strat == ADAPTIVE)
		strat = calc_adaptive(d);
	if (strat == COMPLEX)
		quicksort(a, b, (int)size_a, d);
	else if (strat == MEDIUM)
		chunk_sort(a, b, d);
	else if (strat == SIMPLE)
		selection_sort(a, b, d);
	return ;
}

void	ft_lstclear(t_stack **lst)
{
	t_stack	*temp;

	if (!lst || !*lst)
		return ;
	temp = *lst;
	ft_lstclear(&temp->next);
	free(temp);
	*lst = NULL;
}

int	main(int ac, char **av)
{
	t_stack		*stack_a;
	t_stack		*stack_b;
	t_strategy	strategy;
	t_dispatch	d;

	strategy = ADAPTIVE;
	d = (t_dispatch){0};
	if (ac < 2)
		return (0);
	if (!get_flags(&ac, &av, &strategy, &d))
		exit_error(NULL, NULL);
	stack_a = put_nbr_stack(ac, av);
	if (!stack_a) // ?
		return (1);
	stack_b = NULL;
	set_run(&stack_a, &stack_b, &d, strategy);
	ft_lstclear(&stack_a);
//	quicksort(&stack_a, &stack_b, ft_lstsize(stack_a), &d);
//	chunk(&stack_a, &stack_b, &d);
//	turk_sort(&stack_a, &stack_b, &d);
	// print_stacks(stack_a, stack_b, &d, strategy);
	if (d.is_bench)
		bench(&d, strategy);
	printf("\nDesordem final = %f%%\n", compute_disorder(&stack_a));
	return (0);
}
