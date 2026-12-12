/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgirault <fgirault@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 10:03:59 by fgirault          #+#    #+#             */
/*   Updated: 2026/12/01 10:22:03 by fgirault         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

// includes

# include <stdlib.h>
# include <unistd.h>
# include <stddef.h>

// defines

# define READ_SIZE	10

// prototypes

char			*get_next_line(int fd);
char			*ft_strchr(const char *s, int c);
size_t			ft_strlen(const char *str);
static void		helper_join(const char **s1, const char **s2);
char			*ft_strjoin(char const *s1, char const *s2);
char			*ft_strdup(const char *src);
static char		*tmp_processing(int *end_bool,
					char **tmp, size_t i, char **line);
static size_t	line_builder(char **line, int *end_bool,
					char buf[READ_SIZE + 1], int fd);
static void		end_nl_ntmp_helper(char buf[READ_SIZE + 1],
					char **tmp, size_t i, size_t j);
static char		*end_newline_newtmp(char **line, char buf[READ_SIZE + 1],
					char **tmp, size_t bytes_read);

#endif
