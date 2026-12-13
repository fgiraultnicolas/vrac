/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgirault <fgirault@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 16:03:09 by fgirault          #+#    #+#             */
/*   Updated: 2026/12/02 16:03:20 by fgirault         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*m_free(void *p1, void *p2, void *p3, void *p4)
{
	if (p1 != 0)
		free(p1);
	if (p2 != 0)
		free(p2);
	if (p3 != 0)
		free(p3);
	if (p4 != 0)
		free(p4);
	return (0);
}

// concatenate strlen and helper join to have space for one more func thatĺl serve the handling oof new fd

static size_t	ft_strlen(const char *str)
{
	size_t	i;

	i = 0;
	while ((const char)str[i] != '\0')
		i++;
	return (i);
}

static void	helper_join(const char **s1, const char **s2)
{
	if (*s1 == 0)
		*s1 = "";
	if (*s2 == 0)
		*s2 = "";
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*str;
	size_t	i;
	size_t	s2_len;

	helper_join(&s1, &s2);
	s2_len = ft_strlen(s2);
	str = malloc(sizeof(char) * (ft_strlen(s1) + ft_strlen(s2) + 1));
	if (str == 0)
		return (0);
	i = 0;
	while (i < ft_strlen(s1))
	{
		str[i] = s1[i];
		i++;
	}
	while (i < ft_strlen(s1) + s2_len)
	{
		str[i] = *s2;
		s2++;
		i++;
	}
	str[i] = '\0';
	return (str);
}

char	*strduprchr(const char *src, const char *s, int c, int dbool)
{
	char	*dup;
	size_t	i;

	if (dbool == 1)
	{
		dup = malloc(sizeof(char) * (ft_strlen(src) + 1));
		if (dup == 0)
			return (0);
		i = 0;
		while (src[i] != '\0')
		{
			dup[i] = src[i];
			i++;
		}
		dup[i] = src[i];
		return (dup);
	}
		while ((char)*s != '\0' && (char)*s != (char)c)
			s++;
		if ((char)*s == (char)c)
			return ((char *)s);
		else
			return (0);
}
