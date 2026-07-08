/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_stack.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ecallisa <ecallisa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 16:57:14 by eguedes-          #+#    #+#             */
/*   Updated: 2026/07/08 14:07:58 by ecallisa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	free_split(char **split)
{
	int	i;

	i = 0;
	if (!split)
		return ;
	while (split[i])
	{
		free(split[i]);
		i++;
	}
	free(split);
}

int	process_split(t_stack **stack_a, char **split)
{
	long	nb;
	char	**walker;

	walker = split;
	while (*walker)
	{
		if (validate_num(*walker) == 0)
			return (0);
		nb = ft_atol(*walker);
		if (nb > INT_MAX || nb < INT_MIN)
			return (0);
		stack_add_bot(stack_a, create_node((int)nb));
		walker++;
	}
	if (validate_dup(stack_a) == 0)
		return (0);
	return (1);
}

void	while_put(int ac, char **av, t_stack **stack_a)
{
	char	**split;
	int		i;

	i = 1;
	while (i < ac)
	{
		split = ft_split(av[i], ' ');
		if (!split || !split[0])
		{
			free_split(split);
			exit_error(stack_a, NULL);
		}
		if (process_split(stack_a, split) == 0)
		{
			free_split(split);
			exit_error(stack_a, NULL);
		}
		free_split(split);
		i++;
	}
}

t_stack	*put_nbr_stack(int ac, char **av)
{
	t_stack	*stack_a;

	stack_a = NULL;reset --hard HEAD~1
	while_put(ac, av, &stack_a);
	create_index(stack_a);
	return (stack_a);
}
