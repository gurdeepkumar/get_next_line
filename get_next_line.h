/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 13:38:33 by gukumar           #+#    #+#             */
/*   Updated: 2026/12/13 23:15:45 by gukumar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# ifndef GET_NEXT_LINE_H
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

#include <unistd.h>
#include <stdlib.h>

char	*get_next_line(int fd);
int		ft_strchr(const char *s, int c);
char	*read_line(int fd, char *buffer, char **stash);
char	*get_the_line(char **stash);
int		append_to_stash(char **stash, char *buffer, int ret);

# endif