/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ishlepch <ishlepch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 20:42:21 by ishlepch          #+#    #+#             */
/*   Updated: 2026/12/05 15:09:06 by ishlepch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	move_bytes(char *dst, const char *src, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n)
	{
		dst[i] = src[i];
		i++;
	}
}

size_t	line_len(t_stash *st, size_t start)
{
	while (start < st->len)
	{
		if (st->data[start] == '\n')
			return (start + 1);
		start++;
	}
	return (0);
}

int	grow_stash(t_stash *st, size_t extra)
{
	char	*new_data;
	size_t	cap;

	if (st->data && st->cap >= st->len + extra + 1)
		return (1);
	cap = st->cap;
	if (!cap)
		cap = 32;
	while (cap < st->len + extra + 1)
		cap *= 2;
	new_data = malloc(cap);
	if (!new_data)
		return (0);
	move_bytes(new_data, st->data, st->len);
	free(st->data);
	st->data = new_data;
	st->cap = cap;
	return (1);
}
