/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 13:38:37 by gukumar           #+#    #+#             */
/*   Updated: 2026/12/13 23:40:56 by gukumar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	ft_strchr(const char *s, int c)
{
	if (!s)
		return (0);
	while (*s)
	{
		if (*s == (char)c)
			return (1);
		s++;
	}
	return (0);
}

char	*read_line(int fd, char *buffer, char **stash)
{
	int	ret;

	while ((ft_strchr(*stash, TERMINATING_CHAR) == 0))
	{
		ret = read(fd, buffer, BUFFER_SIZE);
		if (ret == 0)
		{
			return (get_the_line(stash));
		}
		else if (ret < 0 || append_to_stash(stash, buffer, ret) == 0)
		{
			free(*stash);
			*stash = NULL;
			return (NULL);
		}
	}
	return (get_the_line(stash));
}

char	*get_the_line(char **stash)
{
	int line_len;
	int rest_len;
	char *line;
	char *rest_of_stash;
	int ndx;

	// if no string or empty      -> free, reset, return NULL
	if (*stash == NULL || (*stash)[0] == '\0')
	{
		free(*stash);
		*stash = NULL;
		return (NULL);
	}
	// len  = up to and including '\n' (or the end)
	line_len = 0;
	while((*stash)[line_len] != '\0' && (*stash)[line_len] != '\n')
		line_len++;
	if ((*stash)[line_len] == '\n')
		line_len++;
	// line = copy of the first len bytes
	line = malloc((line_len + 1) * sizeof(char));
	ndx = 0;
	while (ndx < line_len)
	{
		line[ndx] = (*stash)[ndx];
		ndx++;
	}
	line[ndx] = '\0';
	// rest = copy of what follows (only if something follows)
	rest_len = 0;
	while ((*stash)[line_len] != '\0' && (*stash)[line_len + rest_len] != '\0')
		rest_len++;
	if (rest_len > 0)
	{
		rest_of_stash = malloc((rest_len + 1) * sizeof(char));
		ndx = 0;
		while (ndx < rest_len)
		{
			rest_of_stash[ndx] = (*stash)[line_len + ndx];
			ndx++;
		}
		rest_of_stash[ndx] = '\0';
		free(*stash);
		*stash = rest_of_stash;
		return (line);
	}
	// free old *stash
	// *stash = rest (or NULL)
	// return line
	free(*stash);
	*stash = NULL;
	return (line);
}

int		append_to_stash(char **stash, char *buffer, int ret)
{
	int	stash_len;
	char *new_stash;
	int ndx;

	// old_len  = length of *stash (0 if NULL)
	stash_len = 0;
	while ((*stash) != NULL && (*stash)[stash_len])
		stash_len++;
	// new      = allocate ?
	// check new
	new_stash = malloc((stash_len + ret + 1) * sizeof(char));
	if (new_stash == NULL)
		return (0);
	// copy     old_len bytes from *stash
	ndx = 0;
	while (ndx < stash_len)
	{
		new_stash[ndx] = (*stash)[ndx];
		ndx++;
	}
	// copy     ret bytes from buffer
	while (ndx < (stash_len + ret))
	{
		new_stash[ndx] = buffer[ndx - stash_len];
		ndx++;
	}
	// set      the terminator
	new_stash[ndx] = '\0';
	// release  ?
	free(*stash);
	// update   *stash
	(*stash) = new_stash;
	return (1);
}