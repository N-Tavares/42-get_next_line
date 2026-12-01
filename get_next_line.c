/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nunda-si <nunda-si@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 16:37:58 by nunda-si          #+#    #+#             */
/*   Updated: 2026/12/01 21:23:38 by nunda-si         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*read_file(int fd, char *res)
{
	char	*buffer;
	int		bytes_read;

	buffer = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buffer)
		return (NULL);
	while (*buffer != '\n')
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
		{
			free (buffer);
			return (NULL);
		}
		res = ft_free(res, buffer);
		if (ft_strchr(res, '\n'))
			break ;
	}
	free (buffer);
	return (res);
}

char	*extract_line(char *buffer)
{
	char	*line;
	size_t	i;

	i = 0;
	if (!buffer[i])
		return (NULL);
	while (buffer[i] && buffer[i] != '\n')
		i++;
	line = malloc(sizeof(char) * (i + 1));
	i = 0;
	while (buffer[i] && buffer[i] != '\n')
	{
		line[i] = buffer[i];
		i++;
	}
	if (buffer[i] && buffer[i] == '\n')
		line[i++] = '\n';
	return (line);
}

char	*clean_buffer(char *buffer)
{
	char	*line;
	size_t	i;
	size_t	j;

	i = 0;
	while (buffer[i] && buffer[i] != '\n')
		i++;
	if (!buffer[i])
	{
		free (buffer);
		return (NULL);
	}
	line = malloc(sizeof(char) * (ft_strlen(buffer) -i + 1));
	i++;
	if (!line)
		return (NULL);
	j = 0;
	while (buffer[i])
		line[j++] = buffer [i++];
	free (buffer);
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*buffer;
	char		*line;
	char		*new_line;

	if (fd < 0 || BUFFER_SIZE < 1)
		return (NULL);
	buffer = read_file(fd, buffer);
	if (!buffer || buffer[0] == '\0')
	{
		free (buffer);
		buffer = NULL;
		return (NULL);
	}
	line = extract_line (buffer);
	if (!line)
	{
		free (buffer);
		buffer = NULL;
		return (NULL);
	}
	new_line = clean_buffer (buffer);
	free (buffer);
	buffer = new_line;
	return (line);
}

#include <stdio.h>
int main(void)
{
	int fd = open("test.txt", O_RDONLY);
	char	*line;

	while ((line = get_next_line(fd)))
		printf("%s", line);
}
