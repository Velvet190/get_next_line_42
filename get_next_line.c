/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlaval-a <vlaval-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 15:44:05 by vlaval-a          #+#    #+#             */
/*   Updated: 2026/12/01 12:42:24 by vlaval-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

char	*gnl_sep(char *str, int pos)
{
	char	*line;
	char	*remaining;
	int		i;
	int		j;

    i = 0;
    line = malloc(pos + 2);
    remaining = malloc(ft_strlen(str) + 1);
	if (!str)
		return (" ");
	while (str[i] && pos > i)
	{
		line[i] = str[i];
		i++;
	}
	line[i] = '\0';
	i = pos + 1;
    j = 0;
    while (str[i])
    {
        remaining[j] = str[i];
        i++;
        j++;
    }
    remaining[j] = '\0';
	return (line);
}

char	*get_next_line(int fd)
{
	char	*buffer;
	char	*result;
	char	*temp;
	int		bytes_read;
	int		i;

	buffer = malloc(BUFFER_SIZE + 1);
	result = malloc(1);
	result[0] = '\0';
	while ((bytes_read = read(fd, buffer, BUFFER_SIZE)) > 0)
	{
		buffer[bytes_read] = '\0';
		temp = ft_strjoin(result, buffer);
		free(result);
		result = temp;
	}
	i = 0;
	while (result[i] && result[i] != '\n')
		i++;
	temp = gnl_sep(result, i);
	free(buffer);
	return (temp);
}

int	main(void)
{
	int fd;
	fd = open("fichier.txt", O_RDONLY);
	printf("%s\n", get_next_line(fd));
	printf("%s\n", get_next_line(fd));
	return (0);
}