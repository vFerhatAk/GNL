/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muakmese <muakmese@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/02 02:30:00 by muakmese          #+#    #+#             */
/*   Updated: 2026/11/29 01:19:30 by muakmese         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*read_to_stash(int fd, char *stash)
{
	char	*buffer;
	ssize_t	bytes;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (gnl_free(stash));
	bytes = 1;
	while (bytes > 0 && !gnl_has_newline(stash))
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes <= 0)
			break ;
		buffer[bytes] = '\0';
		stash = gnl_strjoin(stash, buffer);
		if (!stash)
			break ;
	}
	free(buffer);
	if (bytes < 0)
		return (gnl_free(stash));
	return (stash);
}

static char	*extract_line(const char *stash)
{
	char	*line;
	size_t	len;
	size_t	i;

	len = 0;
	while (stash[len] && stash[len] != '\n')
		len++;
	if (stash[len] == '\n')
		len++;
	line = malloc(len + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (i < len)
	{
		line[i] = stash[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

static char	*save_rest(char *stash)
{
	char	*rest;
	size_t	start;
	size_t	i;

	start = 0;
	while (stash[start] && stash[start] != '\n')
		start++;
	if (stash[start] == '\n')
		start++;
	if (!stash[start])
		return (gnl_free(stash));
	rest = malloc(gnl_strlen(stash) - start + 1);
	if (!rest)
		return (gnl_free(stash));
	i = 0;
	while (stash[start])
		rest[i++] = stash[start++];
	rest[i] = '\0';
	free(stash);
	return (rest);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
	{
		stash = gnl_free(stash);
		return (NULL);
	}
	stash = read_to_stash(fd, stash);
	if (!stash || !stash[0])
	{
		stash = gnl_free(stash);
		return (NULL);
	}
	line = extract_line(stash);
	stash = save_rest(stash);
	if (!line)
		stash = gnl_free(stash);
	return (line);
}
