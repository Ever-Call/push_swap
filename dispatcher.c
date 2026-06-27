/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dispatcher.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/18 16:32:57 by eguedes-          #+#    #+#             */
/*   Updated: 2026/06/27 12:39:22 by eguedes-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_op_en	*get_op(t_op_code code)
{
	static t_op_en	ops[11] = {
	{OP_SA, "sa", sa},
	{OP_SB, "sb", sb},
	{OP_SS, "ss", ss},
	{OP_PA, "pa", pa},
	{OP_PB, "pb", pb},
	{OP_RA, "ra", ra},
	{OP_RB, "rb", rb},
	{OP_RR, "rr", rr},
	{OP_RRA, "rra", rra},
	{OP_RRB, "rrb", rrb},
	{OP_RRR, "rrr", rrr}
	};

	return (&ops[code]);
}

static void	putendl_fd(const char *s, int fd)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	write(fd, s, i);
	write(fd, "\n", 1);
}

static void	increment_counter(t_counters *c, t_op_code code)
{
	c->total++;
	if (code == OP_SA)
		(*c->sa)++;
	else if (code == OP_SB)
		(*c->sb)++;
	else if (code == OP_SS)
		(*c->ss)++;
	else if (code == OP_RA)
		(*c->ra)++;
	else if (code == OP_RB)
		(*c->rb)++;
	else if (code == OP_RR)
		(*c->rr)++;
	else if (code == OP_RRA)
		(*c->rra)++;
	else if (code == OP_RRB)
		(*c->rrb)++;
	else if (code == OP_RRR)
		(*c->rrr)++;
	else if (code == OP_PA)
		(*c->pa)++;
	else if (code == OP_PB)
		(*c->pb)++;
}

void	dispatcher(t_op_en *entry, t_dispatch *d, t_stack **a, t_stack **b)
{
	if (!entry || !entry->func)
		return ;
	entry->func(a, b);
	if (d && d->is_bench == 0 && entry->name)
		putendl_fd(entry->name, 1);
	if (d && d->counters)
	{
		if (!d->counters)
			return ;
		increment_counter(d->counters, entry->code);
	}
}
