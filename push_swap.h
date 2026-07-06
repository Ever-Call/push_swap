/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ecallisa <ecallisa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 12:34:40 by eguedes-          #+#    #+#             */
/*   Updated: 2026/07/06 18:00:07 by ecallisa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <stdlib.h>
# include <stddef.h>//
# include <limits.h>//
# include <stdarg.h>

typedef struct s_stack
{
	int				nbr;
	int				index;
	int				pos;
	int				cost_a;
	int				cost_b;
	struct s_stack	*target;
	struct s_stack	*next;
}	t_stack;

typedef enum e_estrategy
{
	ADAPTIVE,
	SIMPLE,
	MEDIUM,
	COMPLEX
}	t_strategy;

typedef void	(*t_op)(t_stack **, t_stack **);

typedef enum e_op_code
{
	OP_SA,
	OP_SB,
	OP_SS,
	OP_PA,
	OP_PB,
	OP_RA,
	OP_RB,
	OP_RR,
	OP_RRA,
	OP_RRB,
	OP_RRR
}	t_op_code;

typedef struct s_op_en
{
	t_op_code	code;
	char		*name;
	t_op		func;
}	t_op_en;

typedef struct s_counters
{
	int	sa;
	int	sb;
	int	ss;
	int	pa;
	int	pb;
	int	ra;
	int	rb;
	int	rr;
	int	rra;
	int	rrb;
	int	rrr;
	int	total;
}	t_counters;

typedef struct s_dispatch
{
	int			is_bench;
	t_counters	counters;
	float		init_disord;
	float		current_disord;
}	t_dispatch;

/* Validate input */

int		validate_dup(t_stack **stack_a, t_stack **stack_b, char **split);
int		validate_num(char *str);

/* Initialization */

t_stack	*put_nbr_stack(int ac, char **av);
void	create_index(t_stack *stack_a);
float	compute_disorder(t_stack **stack_a);

/* Sorting algotithms */

void	short_sort_a(t_stack **a, t_stack **b, int size, t_dispatch *d);
void	short_sort_b(t_stack **a, t_stack **b, int size, t_dispatch *d);
void	selection_sort(t_stack **a, t_stack **b, t_dispatch *d);
void	chunk_sort(t_stack **stack_a, t_stack **stack_b, t_dispatch *d);
void	quicksort(t_stack **a, t_stack **b, int size, t_dispatch *d);
void	quicksort_b(t_stack **a, t_stack **b, int size, t_dispatch *d);

/* Calculate move */

t_op_en	*get_op(t_op_code code);
void	sort_3_b_gt_rot(t_stack **a, t_stack **b, t_dispatch *d);//short_sort_b_utils.c
void	sort_3_b_lt_rot(t_stack **a, t_stack **b, t_dispatch *d);//short_sort_b_utils.c
void	sort_3_b_lt_sb(t_stack **a, t_stack **b, t_dispatch *d);//short_sort_b_utils.c
void	sort_3_b_gt(t_stack **a, t_stack **b, t_dispatch *d);//short_sort_b_utils.c
void	sort_3_b_lt(t_stack **a, t_stack **b, t_dispatch *d);//short_sort_b_utils.c

/* Operations */

void	dispatcher(t_op_en *entry, t_dispatch *d, t_stack **a, t_stack **b);
void	sa(t_stack **stack_a, t_stack **stack_b);
void	sb(t_stack **stack_a, t_stack **stack_b);
void	ss(t_stack **stack_a, t_stack **stack_b);
void	ra(t_stack **stack_a, t_stack **stack_b);
void	rb(t_stack **stack_a, t_stack **stack_b);
void	rr(t_stack **stack_a, t_stack **stack_b);
void	rra(t_stack **stack_a, t_stack **stack_b);
void	rrb(t_stack **stack_a, t_stack **stack_b);
void	rrr(t_stack **stack_a, t_stack **stack_b);
void	pa(t_stack **stack_a, t_stack **stack_b);
void	pb(t_stack **stack_a, t_stack **stack_b);

/* Utils */

void	exit_error(t_stack **stack_a, t_stack **stack_b);
void	free_stack(t_stack **stack);// usado
long	ft_atol(const char *nptr);// usado
t_stack	*get_last_node(t_stack *node);// apenas declarado em utils.c
void	stack_add_bot(t_stack **stack, t_stack *new);// usado
t_stack	*create_node(int nbr);// usado em mais de 1 arquivo
size_t	ft_lstsize(t_stack *stack);// usado em 1 arquivo
int		ft_strncmp(const char *s1, const char *s2, size_t n);//usado
char	**ft_split(const char *s, char c);//usado
int		ft_sqrt(int nb);// usado
int		ft_isdigit(int c);// usado
int		f_to_decimal(float num);// usado em ft_printf para disorder
int		f_to_integer(float num);// usado em ft_printf para disorder
void	free_split(char **split);

/* mini printf*/
int		print(const char *format, ...);

#endif
