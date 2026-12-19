/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-idry <hel-idry@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 14:47:55 by hel-idry          #+#    #+#             */
/*   Updated: 2026/12/19 01:52:21 by hel-idry         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*ft_substr(const char *str)
{
	char	*sub;
	int		len;
	int		i;

	len = ft_strlen_gnl(str);
	sub = malloc(len + 1);
	if (!sub)
		return (NULL);
	i = 0;
	while (*str)
		sub[i++] = *str++;
	sub[len] = '\0';
	return (sub);
}

static int	read_chunk(int fd, char *str, char **rem)
{
	int	i;
	int	bytes;

	if (!*rem)
	{
		bytes = read(fd, str, BUFFER_SIZE);
		if (bytes > 0)
			str[bytes] = '\0';
		return (bytes);
	}
	i = 0;
	while ((*rem)[i])
	{
		str[i] = (*rem)[i];
		i++;
	}
	str[i] = '\0';
	free(*rem);
	*rem = NULL;
	return (1);
}

static int	fill_line(int fd, char *str, char **rem, t_line *l)
{
	int	i;
	int	n;

	i = 0;
	while (str[i] && str[i] != '\n')
		i++;
	n = i;
	if (str[i] == '\n')
		n++;
	ft_strjoin_gnl(l, str, n);
	if (!l->line)
		return (-1);
	if (!str[i])
		return (read_chunk(fd, str, rem));
	if (str[i + 1])
		*rem = ft_substr(&str[i + 1]);
	return (0);
}

char	*get_next_line(int fd)
{
	static char	*rem;
	char		*str;
	int			bytes;
	t_line		l;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	l.line = NULL;
	l.len = 0;
	l.cap = 0;
	str = malloc(BUFFER_SIZE + 1);
	if (!str)
		return (NULL);
	bytes = read_chunk(fd, str, &rem);
	while (bytes > 0)
		bytes = fill_line(fd, str, &rem, &l);
	free(str);
	if (bytes < 0)
	{
		free(l.line);
		return (NULL);
	}
	return (l.line);
}
