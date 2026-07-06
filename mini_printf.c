/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mini_printf.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/06 18:33:01 by eguedes-          #+#    #+#             */
/*   Updated: 2026/07/06 18:36:18 by eguedes-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	ft_putnbr(long nbr, int *count)
{
	if (nbr < 0)
	{
		ft_putchar('-');
		(*count)++;
		nbr = nbr * (-1);
	}
	if (nbr < 10)
	{
		ft_putchar(nbr + '0');
		(*count)++;
	}
	else
	{
		ft_putnbr(nbr / 10, count);
		ft_putchar(nbr % 10 + '0');
		(*count)++;
	}
}

static int	printnbr(const char **format, int nbr)
{
	int	count;

	count = 0;
	ft_putnbr(nbr, &count);
	*format += 2;
	return (count);
}

static int	printstr(const char **format, char *str)
{
	int	i;

	i = 0;
	while (str[i])
		ft_putchar(str[i++]);
	*format += 2;
	return (i);
}

static int	process_format(const char **format, va_list args)
{
	if (format[0][1] != '\0')
	{
		if (format[0][1] == 's')
			return (printstr(format, va_arg(args, char *)));
		else if (format[0][1] == 'd' || format[0][1] == 'i')
			return (printnbr(format, va_arg(args, int)));
	}
	ft_putchar(format[0][0]);
	*format += 1;
	return (1);
}

int	print(const char *format, ...)
{
	int		count;
	va_list	args;

	if (!format)
		return (-1);
	count = 0;
	va_start(args, format);
	while (*format)
	{
		if (*format == '%')
		{
			count += process_format(&format, args);
			continue ;
		}
		ft_putchar(*format);
		count++;
		format++;
	}
	va_end(args);
	return (count);
}
