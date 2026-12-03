/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlaval-a <vlaval-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 15:44:05 by vlaval-a          #+#    #+#             */
/*   Updated: 2026/12/03 13:31:37 by vlaval-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int	check_n(char *buffer)
{
	int	i;

	i = 0;
	while (buffer[i])
	{
		if (buffer[i] != '\n')
			i++;
		else
			return (0);
	}
	return (1);
}

char	*read_to_stash(int fd, char *buf)
{
	char	*result;
	char	*temp;
	int		bytes_read;

	buf = malloc(BUFFER_SIZE + 1);
	result = malloc(1);
	result[0] = '\0';
	while (((bytes_read = read(fd, buf, BUFFER_SIZE)) > 0)
		&& check_n(buf) == 1)
	{
		buf[bytes_read] = '\0';
		temp = ft_strjoin(result, buf);
		free(result);
		result = temp;
	}
	return (result);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	//char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = read_to_stash(fd, stash); // lit jusqu'à trouver '\n' ou EOF
	if (!stash)
		return (NULL);
	// line = extract_line(stash);
	// copie jusqu'au '\n' inclus (ou jusqu'à '\0')
	// stash = clean_stash(stash);         // garde ce qui suit le '\n',
	//free l'ancien
	return (stash);
}

int	main(void)
{
	int fd;
	fd = open("fichier.txt", O_RDONLY);
	printf("%s\n", get_next_line(fd));
	printf("%s\n", get_next_line(fd));
	printf("%s\n", get_next_line(fd));
	return (0);
}