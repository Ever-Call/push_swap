/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disord_real_time.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/03 12:53:02 by eguedes-          #+#    #+#             */
/*   Updated: 2026/07/03 13:05:40 by eguedes-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

char	*create_global_array(t_stack *a, t_stack *b)
{
	char	**global;
	size_t	len_a;
	size_t	len_b;
	int		i;

	len_a = ft_lstsize(a);
	len_b = ft_lstsize(b);
	i = 0;
	global = (**char)malloc(sizeof(char) * (len_a + len_b));
	if (!global)
		return ;
	return (*global);
}


