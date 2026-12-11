/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 13:38:00 by gukumar           #+#    #+#             */
/*   Updated: 2026/12/11 19:55:35 by gukumar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdio.h>
#include <stdlib.h>

char	*get_next_line(int fd)
{
	char buffer[BUFFER_SIZE];
	static char *stash;
	int ret;
	
	stash = NULL;
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	ret = read(fd, buffer, BUFFER_SIZE);
	if (ret < 0)
		return (NULL);
	while (ret > 0)
	{
		stash = move_to_stash(buffer, ret, stash);
		if (ft_strchr(stash, '\n') == 1)
		{
			return (get_the_line(&stash));
		}
		ret = read(fd, buffer, BUFFER_SIZE);
	}
	return (NULL);
}

int main(void)
{
	int fd;
	fd = open("test.txt", O_RDONLY);
	if (fd == -1)
	{
		return (1);
	}
	//get_next_line(fd);
	printf("%s",get_next_line(fd));
	printf("%s",get_next_line(fd));
	return (0);
}