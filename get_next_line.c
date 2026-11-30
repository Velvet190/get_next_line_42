/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlaval-a <vlaval-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 15:44:05 by vlaval-a          #+#    #+#             */
/*   Updated: 2026/11/30 15:48:06 by vlaval-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include "get_next_line.h"

char *get_next_line(int fd)
{
    char *buffer = malloc(sizeof(char));
    int i = 0;
    int j = 0;
    int itemp = 0;
    static char *temp = 0;
    static char *temp2 = 0;
    read(fd, buffer, BUFFER_SIZE);
    ft_strjoin(temp2, buffer);
    while (buffer[i] && buffer[i] == '\n')
        i++;
    if (buffer[i] == '\n')
    {
        itemp = i;
        i = 0;
        while (i < itemp)
        {
            temp[i] = buffer[i];
            i++;
        }
        while (buffer[i])
        {
            temp2[j] = buffer[i];
            j++;
            i++;
        }
        return(temp);
    }
    return(buffer);
}

int	main(void)
{
    int fd;
    fd = open("fichier.txt", O_RDONLY);
    printf("%s\n",get_next_line(fd));
    printf("%s\n",get_next_line(fd));
    printf("%s\n",get_next_line(fd));
    printf("%s\n",get_next_line(fd));
    printf("%s\n",get_next_line(fd));
    printf("%s\n",get_next_line(fd));
    printf("%s\n",get_next_line(fd));

    return (0);
}