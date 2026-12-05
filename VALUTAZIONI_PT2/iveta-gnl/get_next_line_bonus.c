/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ishlepch <ishlepch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 19:55:04 by ishlepch          #+#    #+#             */
/*   Updated: 2026/12/05 15:08:52 by ishlepch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*free_all(t_stash *st)
{
	free(st->data);
	st->data = NULL;
	st->len = 0;
	st->cap = 0;
	return (NULL);
}

static char	*extract_line(t_stash *st, size_t n)
{
	char	*line;

	line = malloc(n + 1);
	if (!line)
		return (free_all(st));
	move_bytes(line, st->data, n);
	line[n] = '\0';
	st->len -= n;
	move_bytes(st->data, st->data + n, st->len);
	st->data[st->len] = '\0';
	if (!st->len)
		free_all(st);
	return (line);
}

char	*get_next_line(int fd)
{
	static t_stash	st[FD_MAX];
	size_t			nl;
	ssize_t			bytes_read;

	if (fd < 0 || fd >= FD_MAX || BUFFER_SIZE <= 0)
		return (NULL);
	if (read(fd, 0, 0) < 0)
		return (free_all(&st[fd]));
	nl = line_len(&st[fd], 0);
	bytes_read = 1;
	while (!nl && bytes_read > 0)
	{
		if (!grow_stash(&st[fd], BUFFER_SIZE))
			return (free_all(&st[fd]));
		bytes_read = read(fd, st[fd].data + st[fd].len, BUFFER_SIZE);
		if (bytes_read < 0)
			return (free_all(&st[fd]));
		st[fd].len += bytes_read;
		nl = line_len(&st[fd], st[fd].len - bytes_read);
	}
	if (!st[fd].len)
		return (free_all(&st[fd]));
	if (nl)
		return (extract_line(&st[fd], nl));
	return (extract_line(&st[fd], st[fd].len));
}
