/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nunda-si <nunda-si@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 16:37:58 by nunda-si          #+#    #+#             */
/*   Updated: 2026/12/09 23:23:03 by nunda-si         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*get_next_line(int fd)
{
	static char	buffer [FOPEN_MAX][BUFFER_SIZE + 1];
	char		*line;
	int			bytes_read;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= FOPEN_MAX)
		return (NULL);
	line = NULL;
	while (1)
	{
		if (!buffer[fd][0])
		{
			bytes_read = read(fd, buffer[fd], BUFFER_SIZE);
			if (bytes_read < 0)
				return (buffer[fd][0] = '\0', free(line), NULL);
			buffer[fd][bytes_read] = '\0';
			if (bytes_read == 0)
				return (line);
		}
		line = ft_strjoin(buffer[fd], line);
		if (!line)
			return (NULL);
		ft_clean_buffer(buffer[fd]);
		if (ft_strchr(line, '\n'))
			return (line);
	}
}
