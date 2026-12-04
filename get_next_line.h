/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlaval-a <vlaval-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 14:44:27 by vlaval-a          #+#    #+#             */
/*   Updated: 2026/12/04 03:34:50 by vlaval-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# include <stdlib.h>

char	*get_next_line(int fd);
size_t	ft_strlen(const char *str);
int		check_n(char *buffer);
size_t	ft_strlen_for_n(const char *str);
void	ft_copy(char *dst, const char *src, size_t n);
char	*free_both(char *a, char *b);

#endif