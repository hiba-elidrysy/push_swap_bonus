/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-idry <hel-idry@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 13:47:39 by khafaouz          #+#    #+#             */
/*   Updated: 2026/12/19 00:54:51 by hel-idry         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <unistd.h>
# include <stdarg.h>

int		ft_printf(int fd, const char *format, ...);
int		handle_format(int fd, va_list args, char specifier);
int		ft_putchar_count(int fd, int c);
int		ft_strlen_printf(char *s);
int		ft_putstr(int fd, char *str);
int		ft_putnbr(int fd, int nbr);
int		ft_putnbr_base(int fd, unsigned long long nbr, char *base);
int		ft_putptr(int fd, void *ptr);

#endif
