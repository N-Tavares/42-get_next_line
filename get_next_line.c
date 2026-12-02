/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nunda-si <nunda-si@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 16:37:58 by nunda-si          #+#    #+#             */
/*   Updated: 2026/12/02 18:48:33 by nunda-si         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"


char	*get_next_line(int fd)
{
	static char	*buffer [BUFFER_SIZE + 1];
	char		*line;

	if (fd < 0 || BUFFER_SIZE < 1)
		return (NULL);
	while (buffer[0] || read(fd, buffer, BUFFER_SIZE) > 0)
	{
		line = ft_strjoin(buffer, line);
		if (!line)
			return (NULL);
	}
	return (line);
}

		
	buffer = read_file(fd, buffer);
	if (!buffer || buffer[0] == '\0')
		return (NULL);
	line = extract_line (buffer);
	buffer = new_line;
	line = extract_line (buffer);
	buffer = new_line;
	return (line);


// #include <stdio.h>
// int main(void)
// {
// 	int fd = open("test.txt", O_RDONLY);
// 	char	*line;

// 	while ((line = get_next_line(fd)))
// 		printf("%s", line);
// }
