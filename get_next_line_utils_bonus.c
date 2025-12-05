/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crappo <crappo@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/01 17:12:17 by crappo            #+#    #+#             */
/*   Updated: 2025/12/04 09:10:26 by crappo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(char *str)
{
	int	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i])
		i++;
	return (i);
}

int	has_nl(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\n')
			return (i);
		i++;
	}
	return (-1);
}

char	*ft_strdup(char *src)
{
	int		i;
	char	*res;

	if (!src)
		return (NULL);
	i = 0;
	res = malloc(sizeof(char) * (ft_strlen(src) + 1));
	if (res == NULL)
		return (NULL);
	while (src[i])
	{
		res[i] = src[i];
		i++;
	}
	res[i] = '\0';
	return (res);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	unsigned int	len_s;
	unsigned int	len_substring;
	unsigned int	i;
	char			*res;

	if (!s)
		return (NULL);
	i = start;
	if (start >= ft_strlen((char *)s) || len == 0)
		return (ft_strdup(""));
	len_s = ft_strlen((char *)s);
	len_substring = len_s - start;
	if ((start + len - 1) < len_s)
		len_substring = len;
	res = malloc(sizeof(char) * (len_substring + 1));
	if (!res)
		return (NULL);
	while (i < start + len_substring && len != 0)
	{
		res[i - start] = s[i];
		i++;
	}
	res[i - start] = '\0';
	return (res);
}

void	*free_all(t_store *store, char stash[])
{
	if (store && store->res)
	{
		free(store->res);
		store->res = NULL;
	}
	if (store && store->temp)
	{
		free(store->temp);
		store->temp = NULL;
	}
	stash[0] = '\0';
	return (NULL);
}
