/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_handle_format.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-idry <hel-idry@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 16:36:14 by khafaouz          #+#    #+#             */
/*   Updated: 2026/12/14 00:17:25 by hel-idry         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putptr(int fd, void *ptr)
{
	char				*hex;
	unsigned long long	ptr_cpy;
	int					count;

	hex = "0123456789abcdef";
	if (!ptr)
	{
		write(fd, "(nil)", 5);
		return (5);
	}
	ptr_cpy = (unsigned long long)ptr;
	count = 2;
	write(fd, "0x", 2);
	count += ft_putnbr_base(fd, ptr_cpy, hex);
	return (count);
}

int	handle_format(int fd, va_list args, char specifier)
{
	if (specifier == 'c')
		return (ft_putchar_count(fd, va_arg(args, int)));
	else if (specifier == 's')
		return (ft_putstr(fd, va_arg(args, char *)));
	else if (specifier == 'd' || specifier == 'i')
		return (ft_putnbr(fd, va_arg(args, int)));
	else if (specifier == 'u')
		return (ft_putnbr_base(fd, va_arg(args, unsigned int),
				"0123456789"));
	else if (specifier == 'x')
		return (ft_putnbr_base(fd, va_arg(args, unsigned int),
				"0123456789abcdef"));
	else if (specifier == 'X')
		return (ft_putnbr_base(fd, va_arg(args, unsigned int),
				"0123456789ABCDEF"));
	else if (specifier == 'p')
		return (ft_putptr(fd, va_arg(args, void *)));
	else if (specifier == '%')
		return (ft_putchar_count(fd, '%'));
	return (0);
}

int	ft_printf(int fd, const char *format, ...)
{
	va_list	args;
	int		count;

	count = 0;
	va_start(args, format);
	while (*format)
	{
		if (*format == '%' && *(format + 1))
		{
			format++;
			count += handle_format(fd, args, *format);
		}
		else if (*format != '%')
			count += ft_putchar_count(fd, *format);
		format++;
	}
	va_end(args);
	return (count);
}
