/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nunda-si <nunda-si@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 16:38:06 by nunda-si          #+#    #+#             */
/*   Updated: 2026/12/03 17:08:12 by nunda-si         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

char	*ft_strjoin(char const *buffer, char const *line)
{
	char	*strjoin;
	size_t	i;
	size_t	j;

	if (!buffer || !line)
		return (NULL);
	strjoin = malloc(sizeof(char) * (ft_strlen(buffer) + ft_strlen(line) + 1));
	if (!strjoin)
		return (free(strjoin), NULL);
	i = 0;
	while (line[i])
	{
		strjoin[i] = line[i];
		i++;
	}
	j = 0;
	while (buffer[j] != '\n' && buffer[j])
	{
		strjoin[i + j] = buffer[j];
		j++;
	}
	if (buffer[j] == '\n')
		strjoin[i + j] = '\n';
	strjoin[i + j] = '\0';
	return (strjoin);
}

void	ft_clean_line(char *line)
{
	int	i;
	int	j;

	i = 0;
	while (line[i] != '\n' || line[i] != '\0')
		i++;
	if (line[i] == '\n')
		i++;
	j = 0;
	while (line[j] != '\0')
	{
		line[j] = line[i];
		i++;
		j++;
	}
	line[j] = '\0';
}
