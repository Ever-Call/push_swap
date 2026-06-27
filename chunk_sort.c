/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunk_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/26 13:13:03 by eguedes-          #+#    #+#             */
/*   Updated: 2026/06/27 10:59:39 by eguedes-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

size_t	g_var(t_stack *stack_a, t_stack *stack_b)
{
	static size_t	len_a;
	static size_t	len_b;
	static size_t	len_total;
	static size_t	chunk;

	len_a = ft_lstsize(stack_a);
	len_b = ft_lstsize(stack_b);
	len_total = len_a + len_b;
	return (chunk = sqrt(len_total));
}

void	if_pb(t_stack **stack_a, t_stack **stack_b, size_t len_a, size_t len_b)
{
	if (stack_a->index)
		return ;
}

void	chunk_sort(t_stack **a, t_stack **b, size_t l_a, size_t l_b)
{
	while (l_a > l_b)
		dispatcher(get_op(OP_PB), d, _a, NULL);
}
