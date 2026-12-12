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

static char	*tmp_processing(int *end_bool, char **tmp, size_t i, char **line)
{
	char	*freetmp;

	while (*tmp[i] != '\n')
		i++;
	*line = malloc(sizeof(char) * (i + 2));
	i = 0;
	while (*tmp[i] != '\n')
	{
		*line[i] = *tmp[i];
		i++;
	}
	*line[i] = '\n';
	i++;
	*line[i] = '\0';
	freetmp = *tmp;
	*tmp = ft_strdup(tmp[i]);
	free(freetmp);
	return (*line);
}

static size_t	line_builder(char **line, int *end_bool,
								char buf[READ_SIZE + 1], int fd)
{
	size_t	bytes_read;
	char	*freetmp;

	bytes_read = read(fd, buf, READ_SIZE);
	buf[bytes_read] = '\0';
	while (ft_strchr((const char *)buf, 10) == 0)
	{
		freetmp = *line;
		*line = ft_strjoin(freetmp, buf);
		free(freetmp);
		if (bytes_read < READ_SIZE)
		{
			*end_bool = 1;
			return (bytes_read);
		}
		bytes_read = read(fd, buf, READ_SIZE);
		buf[bytes_read] = '\0';
	}
	return (bytes_read);
}

static void	end_nl_ntmp_helper(char buf[READ_SIZE + 1],
									char **tmp, size_t i, size_t j)
{
	while (buf[i] != '\0')
	{
		*tmp[j] = buf[i];
		i++;
		j++;
	}
	*tmp[j] = '\0';
}

static char	*end_newline_newtmp(char **line, char buf[READ_SIZE + 1],
									char **tmp, size_t bytes_read)
{
	char	*atmp;
	char	*freetmp;
	size_t	i;

	i = 0;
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
	freetmp = *line;
	*line = ft_strjoin(freetmp, atmp);
	free(freetmp);
	*tmp = malloc(sizeof(char) * (bytes_read - i + 1));
	end_nl_ntmp_helper(buf, tmp, i, 0);
	return (*line);
}

char	*get_next_line(int fd)
{
	static char	*tmp = 0;
	static int	end_bool = 0;
	char		*line;
	char		buf[READ_SIZE + 1];
	size_t		bytes_read;

	if (end_bool == 1)
		return (0);
	if (tmp != 0)
	{
		if (ft_strchr(tmp, 10) != 0)
		{
			line = tmp_processing(&end_bool, &tmp, 0, &line);
			return (line);
		}
		line = ft_strdup(tmp);
		free(tmp);
		tmp = 0;
		return (line);
	}
	bytes_read = line_builder(&line, &end_bool, buf, fd);
	if (end_bool == 1)
		return (line);
	return (end_newline_newtmp(&line, buf, &tmp, bytes_read));
}
