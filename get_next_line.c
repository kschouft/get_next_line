/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: keschouf <keschouf42@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/09 19:38:27 by keschouf          #+#    #+#             */
/*   Updated: 2024/06/20 12:30:39 by keschouf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	ft_strchr(const char *s, int c)
{
	int		i;

	i = 0;
	while (s[i] && s[i] != (char)c)
		i++;
	if (s[i] != (char)c)
		return (-1);
	return (i);
}

char	*cut_line(char **str, int pos)
{
	int		len;
	char	*line;

	pos++;
	line = ft_substr(*str, 0, pos);
	len = ft_strlen((*str) + pos);
	if (len != 0)
		ft_memmove(*str, (*str) + pos, len + 1);
	else
	{
		free(*str);
		*str = NULL;
	}
	return (line);
}

char	*no_new_line(char **str)
{	
	char	*tmp;

	tmp = ft_strdup(*str);
	free(*str);
	*str = NULL;
	return (tmp);
}

char	*read_until_new_line(char **str, int fd, int ret, char *buff)
{
	int	pos;
	int	start;

	start = 0;
	while (ret > 0)
	{
		ret = read(fd, buff, BUFFER_SIZE);
		if (ret <= 0 && !(*str))
		{
			return (0);
		}
		buff[ret] = '\0';
		*str = ft_strjoin(*str, buff);
		pos = ft_strchr((*str) + start, '\n');
		if (pos != -1)
		{
			return (cut_line(str, pos + start));
		}
		start += ret;
	}
	return (no_new_line(str));
}

char	*get_next_line(int fd)
{
	static char	*str;
	int			pos;
	char		*buff;
	char		*result;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd > 4096)
		return (NULL);
	if (str)
	{	
		pos = ft_strchr(str, '\n');
		if (pos >= 0)
			return (cut_line(&str, pos));
	}
	buff = malloc((sizeof(char) * (BUFFER_SIZE + 1)));
	if (!buff)
		return (NULL);
	result = read_until_new_line(&str, fd, 1, buff);
	free (buff);
	return (result);
}

#include <fcntl.h>
#include <stdio.h>

int main()
{
	int	fd;

	fd = open("test", 00);
	printf("%s", get_next_line(fd));
	printf("%s", get_next_line(fd));
	printf("%s", get_next_line(fd));
}