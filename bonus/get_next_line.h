/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hel-idry <hel-idry@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 14:48:15 by hel-idry          #+#    #+#             */
/*   Updated: 2026/12/14 21:19:36 by hel-idry         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdio.h>
# include <fcntl.h>
# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1
# endif

typedef struct s_line
{
	char	*line;
	int		cap;
	int		len;
}	t_line;

char	*get_next_line(int fd);
void	ft_strjoinn(t_line *l, const char *s2, int end);
int		ft_strlennn(const char *str);

#endif
