/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 13:38:00 by gukumar           #+#    #+#             */
/*   Updated: 2026/12/14 23:49:04 by gukumar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char	stash[BUFFER_SIZE + 1];
	char		*line;
	int			ret;
	int			line_len;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	line = NULL;
	while (1)
	{
		if (stash[0] == '\0')
		{
			ret = read(fd, stash, BUFFER_SIZE);
			if (ret < 0)
			{
				free(line);
				stash[0] = '\0';
				return (NULL);
			}
			else if (ret == 0)
				return (line);
			stash[ret] = '\0';
		}
		line = append_to_line(line, stash);
		if (line == NULL)
		{
			stash[0] = '\0';
			return (NULL);
		}
		shift_stash(stash);
		line_len = ft_strlen(line);
		if (line[line_len - 1] == '\n')
			return (line);
	}
}
