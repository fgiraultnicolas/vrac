/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgirault <fgirault@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 10:04:05 by fgirault          #+#    #+#             */
/*   Updated: 2026/12/01 14:04:42 by fgirault         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_strchr(const char *s, int c)
{
	while ((char)*s != '\0' && (char)*s != (char)c)
		s++;
	if ((char)*s == (char)c)
		return ((char *)s);
	else
		return (0);
}

size_t	ft_strlen(const char *str)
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

char	*ft_strdup(const char *src)
{
	char	*dup;
	int		i;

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

// static to store the line in order to free line at each iteration not to leave malloced memory
// helpers to reduce gnu func line size

char	*get_next_line(int fd)
{
	static char	*tmp = 0;
	static int	def_end_bool = 0;
	char		buf[READ_SIZE + 1];
	char		*line;
	char		*freetmp;
	size_t		i;
	size_t		j;
	char		*atmp;
	int			end_bool;

	if (def_end_bool == 1)
		return (0);
	i = 0;
	end_bool = 0;
	if (tmp != 0)
	{
		if (ft_strchr(tmp, 10) != 0)
		{
			while (tmp[i] != '\n')
				i++;
			line = malloc(sizeof(char) * (i + 2));
			i = 0;
			while (tmp[i] != '\n')
			{
				line[i] = tmp[i];
				i++;
			}
			line[i] = '\n';
			i++;
			line[i] = '\0';
			freetmp = tmp;
			tmp = ft_strdup(&tmp[i]);
			free(freetmp);
			return (line);
		}
		line = ft_strdup(tmp);
		free(tmp);
		tmp = 0;
		def_end_bool = 1;
		return (line);
	}
	i = 0;
	read(fd, buf, READ_SIZE);
	buf[READ_SIZE] = '\0';
	while (ft_strchr((const char *)buf, 10) == 0 && end_bool == 0)
	{
		freetmp = line;
		line = ft_strjoin(freetmp, buf);
		free(freetmp);
		if (read(fd, buf, READ_SIZE) == 0)
			end_bool = 1;
		buf[READ_SIZE] = '\0';
	}
	if (end_bool == 1)
	{
		def_end_bool = 1;
		return (line);
	}
	while (buf[i] != '\n')
		i++;
	atmp = malloc(sizeof(char) * (i + 2));
	i = 0;
	while (buf[i] != '\n')
	{
		atmp[i] = buf[i];
		i++;
	}
	atmp[i] = '\n';
	i++;
	atmp[i] = '\0';
	freetmp = line;
	line = ft_strjoin(freetmp, atmp);
	free(freetmp);
	tmp = malloc(sizeof(char) * (READ_SIZE - i));
	j = 0;
	while (buf[i] != '\0')
	{
		tmp[j] = buf[i];
		i++;
		j++;
	}
	return (line);
}
