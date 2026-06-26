/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_stack.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 16:57:14 by eguedes-          #+#    #+#             */
/*   Updated: 2026/06/18 15:39:17 by eguedes-         ###   ########.fr       */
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
	int		j;
	long	nb;

	j = 0;
	while (split[j])
	{
		nb = ft_atol(split[j]);
		if (nb > INT_MAX || nb < INT_MIN)
			return (0);
		stack_add_bot(stack_a, create_node((int)nb));
		j++;
	}
	return (1);
}

t_stack	*put_nbr_stack(int ac, char **av)
{
	t_stack	*stack_a;
	char	**split;
	int		i;

	i = 1;
	stack_a = NULL;
	while (i < ac)
	{
		split = ft_split(av[i], ' ');
		if (!split || !split[0])
		{
			free_split(split);
			exit_error(&stack_a, NULL);
		}
		if (process_split(&stack_a, split) == 0)
		{
			free_split(split);
			exit_error(&stack_a, NULL);
		}
		free_split((split));
		i++;
	}
	return (stack_a);
}
