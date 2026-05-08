/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: keschouf <keschouf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/22 06:49:51 by keschouf          #+#    #+#             */
/*   Updated: 2023/04/01 10:11:19 by keschouf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include "unistd.h"
# include "stdlib.h"
# include "limits.h"
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1
# endif

char		*ft_strjoin(char *s1, char *s2);
char		*ft_strdup(char *src);
char		*ft_substr(char const *s, unsigned int start, size_t len);
size_t		ft_strlen(const char *s);
void		*ft_memmove(void *dst, const void *src, size_t n);
int			ft_strchr(const char *s, int c);
char		*cut_line(char **str, int pos);
char		*no_new_line(char **str);
char		*read_until_new_line(char **str, int fd, int ret, char *buff);
char		*get_next_line(int fd);

#endif
