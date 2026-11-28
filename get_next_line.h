/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muakmese <muakmese@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/02 02:30:00 by muakmese          #+#    #+#             */
/*   Updated: 2026/09/03 12:05:07 by muakmese         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

size_t	gnl_strlen(const char *s);
int		gnl_has_newline(const char *s);
char	*gnl_strjoin(char *stash, const char *buffer);
char	*gnl_free(char *ptr);
char	*get_next_line(int fd);

#endif
