/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nunda-si <nunda-si@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 16:38:06 by nunda-si          #+#    #+#             */
/*   Updated: 2026/12/09 23:23:24 by nunda-si         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	if (!s)
		return (i);
	while (s[i] != '\0' && s[i] != '\n')
		i++;
	if (s[i] == '\n')
		i++;
	return (i);
}

char	*ft_strjoin(char *buffer, char *line)
{
	char	*strjoin;
	size_t	i;
	size_t	j;
	size_t	len_total;

	len_total = ft_strlen(buffer) + ft_strlen(line);
	strjoin = malloc(sizeof(char) * (len_total + 1));
	if (!strjoin)
		return (free(line), NULL);
	i = 0;
	while (line && line[i])
	{
		strjoin[i] = line[i];
		i++;
	}
	j = 0;
	while (i + j < len_total)
	{
		strjoin[i + j] = buffer[j];
		j++;
	}
	strjoin[i + j] = '\0';
	return (free(line), strjoin);
}

void	ft_clean_buffer(char *buffer)
{
	size_t	start;
	size_t	i;

	start = ft_strlen(buffer);
	i = 0;
	while (buffer[start + i] != '\0')
	{
		buffer[i] = buffer[start + i];
		i++;
	}
	buffer[i] = '\0';
}

char	*ft_strchr(const char *s, int c)
{
	while (*s)
	{
		if (*s == (char) c)
			return ((char *) s);
		s++;
	}
	if (*s == (char) c)
		return ((char *) s);
	return (NULL);
}
