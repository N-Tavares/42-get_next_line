/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nunda-si <nunda-si@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 16:37:58 by nunda-si          #+#    #+#             */
/*   Updated: 2026/12/03 22:37:29 by nunda-si         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char	buffer [BUFFER_SIZE + 1];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	line = NULL;
	while (buffer[0] || read(fd, buffer, BUFFER_SIZE) > 0)
	{
		line = ft_strjoin(buffer, line);
		if (!line)
			return (NULL);
		ft_clean_line(buffer);
		if (line[ft_strlen(line) - 1] == '\n')
			return (line);
	}
	return (line);
}
/*
#include <stdio.h>
int main(void)
{
	int fd = open("test.txt", O_RDONLY);
	if(fd == -1)
		return (1);

	char	*line;
	while ( (line = get_next_line(fd)))
		printf("%s\n", line);

	close (fd);
	return (0);
}

