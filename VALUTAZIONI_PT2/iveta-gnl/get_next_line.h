/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ishlepch <ishlepch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 20:42:47 by ishlepch          #+#    #+#             */
/*   Updated: 2026/12/05 14:40:31 by ishlepch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 4096
# endif

typedef struct s_stash
{
	char	*data;
	size_t	len;
	size_t	cap;
}	t_stash;

char	*get_next_line(int fd);
size_t	line_len(t_stash *st, size_t from);
int		grow_stash(t_stash *st, size_t extra);
void	move_bytes(char *dst, const char *src, size_t n);

#endif
