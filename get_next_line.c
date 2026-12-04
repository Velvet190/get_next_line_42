/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlaval-a <vlaval-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 15:44:05 by vlaval-a          #+#    #+#             */
/*   Updated: 2026/12/04 03:35:30 by vlaval-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdlib.h>
#include <unistd.h>

char	*clean_stash(char *stash)
{
	char	*res;
	size_t	i;
	size_t	len;

	i = ft_strlen_for_n(stash);
	len = ft_strlen(stash);
	if (i == len)
		return (free_both(stash, NULL));
	res = malloc(len - i + 1);
	if (!res)
		return (free_both(stash, NULL));
	ft_copy(res, stash + i, len - i);
	res[len - i] = '\0';
	free(stash);
	return (res);
}

char	*append(char *stash, char *buf, size_t *len, size_t *cap)
{
	char	*res;
	size_t	n;

	n = ft_strlen(buf);
	if (*len + n + 1 > *cap)
	{
		*cap = (*len + n + 1) * 2;
		res = malloc(*cap);
		if (!res)
			return (free_both(stash, NULL));
		ft_copy(res, stash, *len);
		free(stash);
		stash = res;
	}
	ft_copy(stash + *len, buf, n);
	*len += n;
	stash[*len] = '\0';
	return (stash);
}

char	*read_to_stash(int fd, char *stash)
{
	char	*buf;
	int		bytes;
	size_t	len;
	size_t	cap;

	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (free_both(stash, NULL));
	buf[0] = '\0';
	bytes = 1;
	len = ft_strlen(stash);
	cap = 0;
	while (bytes > 0 && !check_n(buf))
	{
		bytes = read(fd, buf, BUFFER_SIZE);
		if (bytes < 0)
			return (free_both(buf, stash));
		buf[bytes] = '\0';
		stash = append(stash, buf, &len, &cap);
		if (!stash)
			return (free_both(buf, NULL));
	}
	free(buf);
	return (stash);
}

char	*extract_line(char *stash)
{
	char	*line;
	size_t	len;

	if (!stash || !stash[0])
		return (NULL);
	len = ft_strlen_for_n(stash);
	line = malloc(len + 1);
	if (!line)
		return (NULL);
	ft_copy(line, stash, len);
	line[len] = '\0';
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!check_n(stash))
		stash = read_to_stash(fd, stash);
	if (!stash)
		return (NULL);
	line = extract_line(stash);
	if (!line)
	{
		stash = free_both(stash, NULL);
		return (NULL);
	}
	stash = clean_stash(stash);
	return (line);
}

// int	main(void)
// {
// 	int fd;
// 	char *line;

// 	fd = open("fichier.txt", O_RDONLY);
// 	line = get_next_line(fd);
// 	while (line)
// 	{
// 		printf("%s", line);
// 		free(line);
// 		line = get_next_line(fd);
// 	}
// 	close(fd);
// 	return (0);
// }