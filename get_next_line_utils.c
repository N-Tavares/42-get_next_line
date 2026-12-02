/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nunda-si <nunda-si@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 16:38:06 by nunda-si          #+#    #+#             */
/*   Updated: 2026/12/02 18:34:51 by nunda-si         ###   ########.fr       */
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

	if (!s1 || !s2)
		return (NULL);
	strjoin = malloc(sizeof(char) * (ft_strlen(s1) + ft_strlen(s2) + 1));
	if (!strjoin)
		return (free(strjoin), NULL);
	i = 0;
	while (buffer[i])
	{
		strjoin[i] = buffer[i];
		i++;
	}
	j = 0;
	while (line[j] && )
	{
		strjoin[i + j] = line[j];
		j++;
	}
	strjoin[i + j] = '\0';
	return (strjoin);
}
	
char	*ft_free_buffer(char *buffer)
{
	char	*temp;

	temp = ft_strjoin(buffer, buf);
	free (buffer);
	return (temp);
}
