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
#include <stddef.h>

static char	*tmp_processing(int end_bool, char *tmp, size_t i)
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
		def_end_bool = 1;
		return (line);
}

char	*get_next_line(int fd)
{
	static char	*tmp = 0;
	static int	end_bool = 0;
	char		*line;
	char		*freetmp;
	size_t		i;

	if (end_bool == 1)
		return (0);
	i = 0;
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
		end_bool = 1;
		return (line);
	}
	i = 0;
	bytes_read = read(fd, buf, READ_SIZE);
	buf[READ_SIZE] = '\0';
	while (ft_strchr((const char *)buf, 10) == 0 && end_bool == 0)
	{
		freetmp = line;
		line = ft_strjoin(freetmp, buf);
		free(freetmp);
		bytes_read = read(fd, buf, READ_SIZE);
		if (bytes_read < READ_SIZE)
		{
			end_bool = 1;
			return (line);
		}
		buf[bytes_read - 1] = '\0';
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
	tmp = malloc(sizeof(char) * (bytes_read - i + 1));
	j = 0;
	while (buf[i] != '\0')
	{
		tmp[j] = buf[i];
		i++;
		j++;
	}
	tmp[j] = '\0';
	return (line);
}
