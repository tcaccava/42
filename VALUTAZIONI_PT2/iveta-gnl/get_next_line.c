/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ishlepch <ishlepch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 20:41:56 by ishlepch          #+#    #+#             */
/*   Updated: 2026/12/05 15:02:34 by ishlepch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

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
	static t_stash	st;
	size_t			nl;
	ssize_t			bytes_read;

	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, 0, 0) < 0)
		return (free_all(&st));
	nl = line_len(&st, 0);
	bytes_read = 1;
	while (!nl && bytes_read > 0)
	{
		if (!grow_stash(&st, BUFFER_SIZE))
			return (free_all(&st));
		bytes_read = read(fd, st.data + st.len, BUFFER_SIZE);
		if (bytes_read < 0)
			return (free_all(&st));
		st.len += bytes_read;
		nl = line_len(&st, st.len - bytes_read);
	}
	if (!st.len)
		return (free_all(&st));
	if (nl)
		return (extract_line(&st, nl));
	return (extract_line(&st, st.len));
}

// char *get_next_line(int fd)
// {
// 	char			*buffer;
// 	char			*line;
// 	ssize_t 		bytes_read;
// 	static char		*stash;
// 	static size_t	stash_capacity;
// 	static size_t 	stash_len;

// 	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, 0, 0) < 0)
//     	return (NULL);

// 	buffer = malloc(BUFFER_SIZE + 1);
// 	if (!buffer)
// 		return (NULL);

// 	if (!stash)
// 	{
// 		stash_capacity = 32;
// 		stash_len = 0;
// 		stash = malloc(stash_capacity);
// 		if (!stash)
// 		{
// 			free(buffer);
// 			return (NULL);
// 		}
// 		stash[0] = '\0';
// 	}

// 	if (check_line_end(stash))
// 	{
// 		line = copy_till(stash, 1);
// 		clean_stash(stash);
// 		free(buffer);
// 		return (line);
// 	}

// 	while ((bytes_read = read(fd, buffer, BUFFER_SIZE)) > 0)
// 	{
// 		buffer[bytes_read] = '\0';
// 		stash_len += bytes_read;
// 		stash = stash_join(stash, buffer, &stash_capacity, &stash_len);
// 		if (check_line_end(buffer))
// 		{
// 			line = copy_till(stash, 1);
// 			clean_stash(stash);
// 			free(buffer);
// 			return (line);
// 		}
// 	}

// 	if (bytes_read == 0 && stash[0])
// 	{
// 		line = copy_till(stash, 0);
// 		free(stash);
// 		stash = NULL;
// 		free(buffer);
// 		return (line);
// 	}
// 	free(buffer);
// 	return (NULL);
// }