/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-idry <hel-idry@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 16:39:27 by hel-idry          #+#    #+#             */
/*   Updated: 2026/12/19 01:52:30 by hel-idry         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

int	ft_strlen_gnl(const char *str)
{
	int	count;

	count = 0;
	if (!str)
		return (0);
	while (*str++)
		count++;
	return (count);
}

static void	ft_copy_old(t_line *l, char *new)
{
	int	k;

	k = 0;
	while (k < l->len)
	{
		new[k] = l->line[k];
		k++;
	}
}

static void	ft_copy_new(t_line *l, const char *s2, int end)
{
	int	k;

	k = 0;
	while (k < end)
		l->line[l->len++] = s2[k++];
	l->line[l->len] = '\0';
}

void	ft_strjoin_gnl(t_line *l, const char *s2, int end)
{
	char	*new;
	int		cap;

	if (!l->line || l->len + end > l->cap)
	{
		cap = l->cap;
		if (!cap)
			cap = 16;
		while (cap < l->len + end)
			cap *= 2;
		new = malloc(cap + 1);
		if (!new)
		{
			free(l->line);
			l->line = NULL;
			return ;
		}
		ft_copy_old(l, new);
		free(l->line);
		l->line = new;
		l->cap = cap;
	}
	ft_copy_new(l, s2, end);
}
