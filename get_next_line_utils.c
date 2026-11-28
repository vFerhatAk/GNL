/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muakmese <muakmese@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/02 02:30:00 by muakmese          #+#    #+#             */
/*   Updated: 2026/09/03 01:29:12 by muakmese         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	gnl_strlen(const char *s)
{
	size_t	i;

	i = 0;
	if (!s)
		return (0);
	while (s[i])
		i++;
	return (i);
}

int	gnl_has_newline(const char *s)
{
	size_t	i;

	i = 0;
	if (!s)
		return (0);
	while (s[i])
	{
		if (s[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}

char	*gnl_strjoin(char *stash, const char *buffer)
{
	char	*joined;
	size_t	i;
	size_t	j;

	joined = malloc(gnl_strlen(stash) + gnl_strlen(buffer) + 1);
	if (!joined)
		return (gnl_free(stash));
	i = 0;
	while (stash && stash[i])
	{
		joined[i] = stash[i];
		i++;
	}
	j = 0;
	while (buffer[j])
		joined[i++] = buffer[j++];
	joined[i] = '\0';
	free(stash);
	return (joined);
}

char	*gnl_free(char *ptr)
{
	free(ptr);
	return (NULL);
}
