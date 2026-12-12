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

// prototypes

char			*get_next_line(int fd);
char			*ft_strchr(const char *s, int c);
size_t			ft_strlen(const char *str);
char			*ft_strjoin(char const *s1, char const *s2);
char			*ft_strdup(const char *src);

#endif
