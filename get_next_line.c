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

	while ((*tmp)[i] != '\n')
		i++;
	*line = malloc(sizeof(char) * (i + 2));
	if (*line == 0)
		return (m_free(*line, *tmp, 0, 0));
	i = 0;
	while ((*tmp)[i] != '\n')
	{
		(*line)[i] = (*tmp)[i];
		i++;
	}
	(*line)[i] = '\n';
	i++;
	(*line)[i] = '\0';
	freetmp = *tmp;
	*tmp = strduprchr(&(*tmp)[i], 0, 0, 1);
	free(freetmp);
	if (*tmp == 0)
		return (m_free(*line, *tmp, 0, 0));
	return (*line);
}

static char	*line_builder(ssize_t *bytes_read, int *end_bool,
								char buf[BUFFER_SIZE + 1], int fd)
{
	char	*freetmp;
	char	*line;

	line = 0;
	*bytes_read = read(fd, buf, BUFFER_SIZE);
	if (*bytes_read == -1)
		return (0);
	buf[*bytes_read] = '\0';
	while (strduprchr(0, buf, 10, 0) == 0)
	{
		freetmp = line;
		line = ft_strjoin(freetmp, buf);
		free(freetmp);
		if (*bytes_read < BUFFER_SIZE)
		{
			*end_bool = 1;
			return (line);
		}
		*bytes_read = read(fd, buf, BUFFER_SIZE);
		if (*bytes_read == -1)
			return (0);
		buf[*bytes_read] = '\0';
	}
	return (line);
}

static void	end_nl_ntmp_helper(char buf[BUFFER_SIZE + 1], char *atmp,
									char **line, size_t i)
{
	char	*freetmp;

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
	free(atmp);
}

static char	*end_newline_newtmp(char **line, char buf[BUFFER_SIZE + 1],
									char **tmp, ssize_t bytes_read)
{
	char	*atmp;
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	while (buf[i] != '\n')
		i++;
	i++;
	atmp = malloc(sizeof(char) * (i + 2));
	if (atmp == 0)
		return (0);
	end_nl_ntmp_helper(buf, atmp, *line, 0);
	free(*tmp);
	*tmp = malloc(sizeof(char) * (bytes_read - i + 1));
	if (*tmp == 0)
		return (0);
	while (buf[i] != '\0')
	{
		(*tmp)[j] = buf[i];
		i++;
		j++;
	}
	(*tmp)[j] = '\0';
	return (*line);
}

char	*get_next_line(int fd)
{
	static char	*tmp = 0;
	static int	end_bool = 0;
	char		*line;
	char		buf[BUFFER_SIZE + 1];
	ssize_t		bytes_read;

	line = 0;
	if (end_bool == 1)
		return (0);
	if (tmp != 0)
	{
		if (strduprchr(0, tmp, 10, 0) != 0)
			return (tmp_processing(&end_bool, &tmp, 0, &line));
		line = strduprchr(tmp, 0, 0, 1);
		free(tmp);
		tmp = 0;
	}
	line = line_builder(&bytes_read, &end_bool, buf, fd);
	if (line == 0)
		return (0);
	if (end_bool == 1)
		return (line);
	return (end_newline_newtmp(&line, buf, &tmp, bytes_read));
}
