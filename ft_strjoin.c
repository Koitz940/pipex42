/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gcassi-d <gcassi-d@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 22:00:21 by gcassi-d          #+#    #+#             */
/*   Updated: 2025/10/20 18:02:07 by gcassi-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipes.h"

static size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	len;
	size_t	i;
	size_t	dest_len;
	size_t	src_len;

	i = 0;
	len = 0;
	src_len = ft_strlen(src);
	dest_len = ft_strlen(dst);
	if (size > dest_len)
		len = dest_len + src_len;
	else
		len = src_len + size;
	while (size > (dest_len + 1) && src[i])
	{
		dst[dest_len] = src[i];
		i++;
		dest_len++;
	}
	dst[dest_len] = '\0';
	return (len);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*new;

	if (!s1 || !s2)
		return (NULL);
	new = malloc(sizeof(char) * (1 + ft_strlen(s1) + ft_strlen(s2)));
	if (!new)
		return (NULL);
	new[0] = 0;
	if (1 + ft_strlen(s1) + ft_strlen(s2) == 1)
		return (new);
	ft_strlcat(new, s1, 1 + ft_strlen(s1));
	ft_strlcat(new, s2, 1 + ft_strlen(s2) + ft_strlen(s1));
	return (new);
}
