/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/18 13:23:09 by eguedes-          #+#    #+#             */
/*   Updated: 2026/07/05 13:09:08 by eguedes-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

char    *get_strategy_name(t_strategy strat)
{
    if (strat == ADAPTIVE)
        return ("ADAPTIVE");
    if (strat == SIMPLE)
        return ("SIMPLE");
    if (strat == MEDIUM)
        return ("MEDIUM");
    if (strat == COMPLEX)
        return ("COMPLEX");
    return ("UNKNOWN");
}

void	print_stacks(t_stack *a, t_stack *b, t_dispatch *d, t_strategy s)
{
	t_stack	*walker;

	walker = a;
	printf("\n--- ESTADO DA PILHA ---\n");
	printf("A: ");
	while (walker)
	{
		printf("%d ", walker->nbr);
		walker = walker->next;
	}
	printf("\nB: ");
	while (b)
	{
		printf("%d ", b->nbr);
		b = b->next;
	}
	d->current_disord = compute_disorder(&a);
	printf("Desordem inicial = %f%%\n", d->init_disord);
	printf("Desordem final = %f%%\n", d->current_disord);
	printf("Algoritmo final = %s", get_strategy_name(s));
	printf("\n-----------------------\n");
}

static int	get_flags(int *ac, char ***av, t_strategy *strategy)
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
			return (1);
		(*av)++;
		(*ac)--;
	}
	return (0);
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
		quicksort(a, b, (int)size_a,d);
	else if (strat == MEDIUM)
		chunk_sort(a, b, d);
	else if (strat == SIMPLE)
		turk_sort(a, b, d);
	return ;
}

int	main(int ac, char **av)
{
	t_stack		*stack_a;
	t_stack		*stack_b;
	t_strategy	strategy;
	t_dispatch	d;

	strategy = ADAPTIVE;
	d.counters = NULL;
	if (ac < 2)
		return (0);
	d.is_bench = get_flags(&ac, &av, &strategy);
	stack_a = put_nbr_stack(ac, av);
	if (!stack_a)
		return (1);
	stack_b = NULL;
	set_run(&stack_a, &stack_b, &d, strategy);
//	quicksort(&stack_a, &stack_b, ft_lstsize(stack_a), &d);
//	chunk(&stack_a, &stack_b, &d);
//	turk_sort(&stack_a, &stack_b, &d);
	print_stacks(stack_a, stack_b, &d, strategy);
	return (0);
}
