/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crappo <crappo@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/01 17:09:27 by crappo            #+#    #+#             */
/*   Updated: 2025/12/04 10:29:59 by crappo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static int	init_vars(char stash[], t_store *store, int fd)
{
	store->len = BUFFER_SIZE;
	store->res = NULL;
	store->temp = NULL;
	if (fd < 0 || fd > 1024 || BUFFER_SIZE <= 0)
	{
		stash[0] = '\0';
		return (0);
	}
	store->res = ft_strdup(stash);
	if (!store->res)
		return (0);
	return (1);
}

static char	*strjoin_free(t_store *store, char *buffer, unsigned int start)
{
	unsigned int	i;
	int				j;
	int				index;
	int				len;
	char			*res;

	len = ft_strlen(store->res) - start;
	if (start >= ft_strlen(store->res))
		len = 0;
	res = malloc(sizeof(char) * (len + ft_strlen(buffer) + 1));
	if (!res)
		return (free_all(store, buffer));
	index = 0;
	i = 0;
	j = 0;
	while (store->res[i] && i < start)
		i++;
	while (store->res && store->res[i])
		res[index++] = store->res[i++];
	while (buffer && buffer[j])
		res[index++] = buffer[j++];
	res[index] = '\0';
	free(store->res);
	return (res);
}

static int	update_vars(char stash[], t_store *store, int fd)
{
	store->len = read(fd, stash, BUFFER_SIZE);
	if (store->len < 0)
		return (0);
	stash[store->len] = '\0';
	store->res = strjoin_free(store, stash, 0);
	if (!store->res)
		return (0);
	return (1);
}

static char	*update_stash(t_store *store, char stash[])
{
	int	i;

	i = 0;
	store->temp = ft_substr(store->res, 0, has_nl(store->res) + 1);
	if (!store->temp)
		return (free_all(store, stash));
	while (i < BUFFER_SIZE && store->res[i + has_nl(store->res) + 1])
	{
		stash[i] = store->res[i + has_nl(store->res) + 1];
		i++;
	}
	stash[i] = '\0';
	free(store->res);
	store->res = NULL;
	return (store->temp);
}

char	*get_next_line(int fd)
{
	static char	stash[FD_MAX_LEN][BUFFER_SIZE + 1];
	t_store		s;

	if (fd < 0 || fd >= FD_MAX_LEN || BUFFER_SIZE <= 0)
		return (NULL);
	if (init_vars(stash[fd], &s, fd) == 0)
		return (free_all(&s, stash[fd]));
	while (has_nl(s.res) == -1 && s.len > 0)
	{
		if (update_vars(stash[fd], &s, fd) == 0)
			return (free_all(&s, stash[fd]));
	}
	if (has_nl(s.res) != -1)
		return (update_stash(&s, stash[fd]));
	if (!s.res[0])
		return (free_all(&s, stash[fd]));
	return (s.res);
}

/* int	main(int argc, char *argv[])
{
	int		i;
	int		fd1;
	int		fd2;
	char	*res1;
	char	*res2;

	(void)argc;
	fd1 = open(argv[1], O_RDONLY);
	fd2 = open(argv[2], O_RDONLY);
	i = 0;
	while (i < 6)
	{
		res1 = get_next_line(fd1);
		res2 = get_next_line(fd2);
		__builtin_printf("%s%s", res1, res2);
		free(res1);
		free(res2);
		i++;
	}
	close(fd1);
	close(fd2);
	return (0);
}
 */