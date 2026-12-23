/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nunda-si <nunda-si@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 16:37:58 by nunda-si          #+#    #+#             */
/*   Updated: 2026/12/21 18:16:14 by nunda-si         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char	buffer [BUFFER_SIZE + 1];
	char		*line;
	int			bytes_read;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	line = NULL;
	while (1)
	{
		if (!buffer[0])
		{
			bytes_read = read(fd, buffer, BUFFER_SIZE);
			if (bytes_read < 0)
				return (buffer[0] = '\0', free(line), NULL);
			buffer[bytes_read] = '\0';
			if (bytes_read == 0)
				return (line);
		}
		line = ft_strjoin(buffer, line);
		if (!line)
			return (NULL);
		ft_clean_buffer(buffer);
		if (ft_strchr(line, '\n'))
			return (line);
	}
}
/*
#include <stdio.h>
#include <fcntl.h>
int main(void)
{
	int fd = open("test.txt", O_RDONLY);
	if(fd == -1)
		return (1);

	char	*line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close (fd);
	return (0);
}
*/
