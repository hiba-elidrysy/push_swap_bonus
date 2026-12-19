/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-idry <hel-idry@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 15:50:40 by khafaouz          #+#    #+#             */
/*   Updated: 2026/12/19 00:55:08 by hel-idry         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

// putchar function
int	ft_putchar_count(int fd, int c)
{
	write(fd, &c, 1);
	return (1);
}

// str length
int	ft_strlen_printf(char *s)
{
	int	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

// putstr function
int	ft_putstr(int fd, char *str)
{
	int	i;

	i = 0;
	if (!str)
	{
		write(fd, "(null)", 6);
		return (6);
	}
	while (str[i])
	{
		write(fd, &str[i], 1);
		i++;
	}
	return (i);
}

// putnbr function
int	ft_putnbr(int fd, int nbr)
{
	long	n;
	int		count;

	n = nbr;
	count = 0;
	if (n < 0)
	{
		count += ft_putchar_count(fd, '-');
		n = -n;
	}
	if (n > 9)
		count += ft_putnbr(fd, n / 10);
	count += ft_putchar_count(fd, n % 10 + '0');
	return (count);
}

// putnbr_base function
int	ft_putnbr_base(int fd, unsigned long long nbr, char *base)
{
	int				count;
	int				base_len;

	count = 0;
	base_len = ft_strlen_printf(base);
	if (nbr >= (unsigned long long)base_len)
		count += ft_putnbr_base(fd, nbr / base_len, base);
	count += ft_putchar_count(fd, base[nbr % base_len]);
	return (count);
}
