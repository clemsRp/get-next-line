/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crappo <crappo@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/01 17:09:27 by crappo            #+#    #+#             */
/*   Updated: 2025/12/04 10:30:05 by crappo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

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
	static char	stash[BUFFER_SIZE + 1];
	t_store		s;

	if (init_vars(stash, &s, fd) == 0)
		return (free_all(&s, stash));
	while (has_nl(s.res) == -1 && s.len > 0)
	{
		if (update_vars(stash, &s, fd) == 0)
			return (free_all(&s, stash));
	}
	if (has_nl(s.res) != -1)
		return (update_stash(&s, stash));
	if (!s.res[0])
		return (free_all(&s, stash));
	return (s.res);
}

/* int	main(int argc, char *argv[])
{
	int		i;
	int		fd;
	char	*res;

	i = 0;
	if (argc == 1)
		fd = 0;
	else
		fd = open(argv[1], O_RDONLY);
	while (i < 6)
	{
		res = get_next_line(fd);
		__builtin_printf("%s", res);
		free(res);
		i++;
	}
	if (argc != 1)
		close(fd);
	return (0);
}
 */