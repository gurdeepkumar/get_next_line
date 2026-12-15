/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 13:38:37 by gukumar           #+#    #+#             */
/*   Updated: 2026/12/14 23:44:34 by gukumar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	ft_strlen(char *str)
{
	int	strlen;

	strlen = 0;
	while (str[strlen])
		strlen++;
	return (strlen);
}

char	*append_to_line(char *line, char *stash)
{
	int		line_len;
	int		stash_len;
	char	*new_line;
	int		ndx;

	line_len = 0;
	while (line != NULL && line[line_len])
		line_len++;
	stash_len = 0;
	while (stash[stash_len] != '\n' && stash[stash_len] != '\0')
		stash_len++;
	if (stash[stash_len] == '\n')
		stash_len++;
	new_line = malloc((line_len + stash_len + 1) * sizeof(char));
	if (new_line == NULL)
	{
		free(line);
		return (NULL);
	}
	ndx = 0;
	while (ndx < line_len)
	{
		new_line[ndx] = line[ndx];
		ndx++;
	}
	while (ndx < (line_len + stash_len))
	{
		new_line[ndx] = stash[ndx - line_len];
		ndx++;
	}
	new_line[line_len + stash_len] = '\0';
	free(line);
	return (new_line);
}

void	shift_stash(char *stash)
{
	int	ndx;
	int	jdx;

	ndx = 0;
	while (stash[ndx] != '\n' && stash[ndx] != '\0')
		ndx++;
	if (stash[ndx] == '\n')
		ndx++;
	jdx = 0;
	while (stash[ndx + jdx])
	{
		stash[jdx] = stash[ndx + jdx];
		jdx++;
	}
	stash[jdx] = '\0';
}
