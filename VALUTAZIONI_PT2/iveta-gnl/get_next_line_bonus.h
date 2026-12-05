/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ishlepch <ishlepch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 19:52:09 by ishlepch          #+#    #+#             */
/*   Updated: 2026/12/05 15:15:09 by ishlepch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 4096
# endif

# ifndef FD_MAX
#  define FD_MAX 1024
# endif

typedef struct s_stash
{
	char	*data;
	size_t	len;
	size_t	cap;
}	t_stash;

char	*get_next_line(int fd);
void	move_bytes(char *dst, const char *src, size_t n);
size_t	line_len(t_stash *st, size_t start);
int		grow_stash(t_stash *st, size_t extra);

#endif
