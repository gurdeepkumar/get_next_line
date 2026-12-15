/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 13:38:33 by gukumar           #+#    #+#             */
/*   Updated: 2026/12/15 18:22:40 by gukumar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# if BUFFER_SIZE < 0
#  undef BUFFER_SIZE
#  define BUFFER_SIZE 0
# endif

# define TERMINATING_CHAR '\n'
# define EMPTY_THE_STASH 1
# define ONLY_ONE_LINE 0

# include <unistd.h>
# include <stdlib.h>

char	*get_next_line(int fd);
int		ft_strlen(char *str);
int		fill_stash(int fd, char *stash, char **line);
void	copy_n(char *dst, char *src, int n);
char	*append_to_line(char *line, char *stash);
void	shift_stash(char *stash);

#endif