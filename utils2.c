/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/18 10:58:05 by eguedes-          #+#    #+#             */
/*   Updated: 2026/07/05 13:17:42 by eguedes-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	if (n == 0)
		return (0);
	while ((n -1) > 0 && *s1 == *s2 && *s1)
	{
		s1++;
		s2++;
		n--;
	}
	return ((unsigned char)*s1 - (unsigned char)*s2);
}

int	ft_sqrt(int nb)
{
	int	i;
	int	j;

	if (nb <= 0)
		return (0);
	i = 1;
	j = 1;
	while (j < nb)
	{
		j = i * i;
		if (j == nb)
			return (i);
		else if (j > nb)
			return (i - 1);
		i++;
	}
	return (1);
}

int	ft_isdigit(int c)
{
	if (c >= '0' && c <= '9')
		return (1);
	return (0);
}

int	f_to_decimal(float num)
{
	int	decimal;

	num = num * 100;
	num = num - (int)(num);
	decimal = num * 100;
	return (decimal);
}

int	f_to_integer(float num)
{
	int	integer;

	integer = num * 100;
	return (integer);
}
