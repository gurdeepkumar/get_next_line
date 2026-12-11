/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 13:38:37 by gukumar           #+#    #+#             */
/*   Updated: 2026/12/11 19:54:26 by gukumar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	ft_strchr(const char *s, int c)
{
	while (*s)
	{
		if (*s == (char)c)
			return (1);
		s++;
	}
	return (0);
}

char *move_to_stash(char *buffer, int ret, char *stash)
{
	char *new_stash;
	int stash_len;
	int ndx;

	stash_len = 0;
	while(stash != NULL && stash[stash_len])
		stash_len++;
	new_stash = malloc((stash_len + ret + 1) * sizeof(char));
	ndx = 0;
	while (stash != NULL  && ndx < stash_len)
	{
		new_stash[ndx] = stash[ndx];
		ndx++;
	}
	ndx = 0;
	while (ndx < (stash_len + ret))
	{
		new_stash[ndx + stash_len] = buffer[ndx];
		ndx++;
	}
	new_stash[ndx] = '\0';
	return (new_stash);
}

char *get_the_line(char **stash)
{
	int line_len;
	int stash_len;
	char *line;
	char *new_stash;
	int ndx;

	line_len = 0;
	stash_len = 0;
	//printf("%s\n", (*stash));
	while((*stash)[line_len] != '\n')
		line_len++;
	while((*stash)[stash_len] != '\0')
		stash_len++;
	line = malloc((line_len + 1) * sizeof(char));
	new_stash = malloc((stash_len - line_len) * sizeof(char));
	ndx = 0;
	while(ndx <= line_len)
	{
		line[ndx] = (*stash)[ndx];
		ndx++;
	}
	line[ndx] = '\0';
	ndx = 0;
	line_len++;
	while(ndx < (stash_len - line_len))
	{
		new_stash[ndx] = (*stash)[line_len + ndx];
		ndx++;
	}
	new_stash[ndx] = '\0';
	*stash = new_stash;
	//printf("%s\n", (*stash));
	return (line);
}