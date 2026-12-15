/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 13:38:37 by gukumar           #+#    #+#             */
/*   Updated: 2026/12/15 18:21:18 by gukumar          ###   ########.fr       */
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

int	fill_stash(int fd, char *stash, char **line)
{
	int	ret;

	if (stash[0] != '\0')
		return (1);
	ret = read(fd, stash, BUFFER_SIZE);
	if (ret < 0)
	{
		free(*line);
		*line = NULL;
		stash[0] = '\0';
		return (-1);
	}
	stash[ret] = '\0';
	return (ret);
}

void	copy_n(char *dst, char *src, int n)
{
	int	ndx;

	ndx = 0;
	while (ndx < n)
	{
		dst[ndx] = src[ndx];
		ndx++;
	}
}

char	*append_to_line(char *line, char *stash)
{
	int		line_len;
	int		stash_len;
	char	*new_line;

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
	copy_n(new_line, line, line_len);
	copy_n(new_line + line_len, stash, stash_len);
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
