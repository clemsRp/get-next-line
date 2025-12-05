/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crappo <crappo@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/01 17:06:59 by crappo            #+#    #+#             */
/*   Updated: 2025/12/04 09:10:48 by crappo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 10
# endif

# define FD_MAX_LEN 1025

# include <unistd.h>
# include <fcntl.h>
# include <stdlib.h>

typedef struct s_store
{
	int		len;
	char	*res;
	char	*temp;
}				t_store;

char	*get_next_line(int fd);
char	*ft_strdup(char *src);
char	*ft_substr(char const *s, unsigned int start, size_t len);
void	*free_all(t_store *store, char stash[]);
int		has_nl(char *str);
size_t	ft_strlen(char *str);
#endif