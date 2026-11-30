/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlaval-a <vlaval-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 15:44:05 by vlaval-a          #+#    #+#             */
/*   Updated: 2026/11/30 17:17:02 by vlaval-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include "get_next_line.h"

char *get_next_line(int fd)
{
    char *buffer;
    char *result;
    char *temp;
    int bytes_read;
    int i;
    
    buffer = malloc(BUFFER_SIZE+1);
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
    free(buffer);
    return(result);
}

int	main(void)
{
    int fd;
    fd = open("fichier.txt", O_RDONLY);
    printf("%s\n",get_next_line(fd));
    return (0);
}