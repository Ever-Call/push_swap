/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/18 13:23:09 by eguedes-          #+#    #+#             */
/*   Updated: 2026/06/19 16:45:33 by eguedes-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	get_flags(int *ac, char ***av, t_strategy *strategy, int *bench)
{
	while (*ac > 1 && (*av)[1] && (*av)[1][0] == '-' && (*av)[1][1] == '-')
	{
		if (ft_strncmp((*av)[1], "--simple", 9) == 0)
			*strategy = SIMPLE;
		else if (ft_strncmp((*av)[1], "--medium", 9) == 0)
			*strategy = MEDIUM;
		else if (ft_strncmp((*av)[1], "--complex", 10) == 0)
			*strategy = COMPLEX;
		else if (ft_strncmp((*av)[1], "--bench", 8) == 0)
			*bench = 1;
		(*av)++;
		(*ac)--;
	}
}

int	main(int ac, char **av)
{
	t_stack		*stack_a;
	t_strategy	strategy;
	int			bench;
	t_dispatch	d;

	strategy = ADAPTIVE;
	bench = 0;

	d.is_bench = bench;
	d.counters = NULL;

	if (ac < 2)
		return (0);
	get_flags(&ac, &av, &strategy, &bench);
	stack_a = put_nbr_stack(ac, av);
	if (!stack_a)
		return (1);

	if (stack_a && stack_a->next && !stack_a->next->next->next)
		sort_three(&stack_a, &d);
	else
		ft_putstr("Ainda nao faco mais que 3\n");

//	create_index(stack_a);
//	run_strategy(&stack_a, strategy);
	return (0);
}
