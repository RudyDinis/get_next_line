/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rdinis <rdinis@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 11:21:54 by rdinis            #+#    #+#             */
/*   Updated: 2025/11/22 11:09:32 by rdinis           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *s)
{
	size_t	len;

	len = 0;
	while (s[len])
	{
		len++;
	}
	return (len);
}

char	*ft_readline(int fd, char *stach, char *buffer)
{
	ssize_t	size;
	char	*tmp;

	size = 1;
	while (size > 0)
	{
		size = read(fd, buffer, BUFFER_SIZE);
		if (size == -1)
		{
			free(stach);
			return (NULL);
		}
		else if (size == 0)
			break ;
		buffer[size] = 0;
		if (!stach)
			stach = ft_strdup("");
		tmp = stach;
		stach = ft_strjoin(tmp, buffer);
		free(tmp);
		tmp = NULL;
		if (ft_strchr(buffer, '\n'))
			break ;
	}
	return (stach);
}

static char	*edit_stach(char *line_buffer)
{
	char	*stach;
	ssize_t	i;

	i = 0;
	while (line_buffer[i] != '\n' && line_buffer[i] != '\0')
		i++;
	if (line_buffer[i] == '\0' || line_buffer[1] == 0)
		return (NULL);
	stach = ft_substr(line_buffer, i + 1, ft_strlen(line_buffer) - i);
	if (*stach == 0)
	{
		free(stach);
		stach = NULL;
	}
	line_buffer[i + 1] = 0;
	return (stach);
}

char	*get_next_line(int fd)
{
	static char	*stach;
	char		*buffer;
	char		*line;

	buffer = malloc((BUFFER_SIZE +1) * sizeof(char));
	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, 0, 0) < 0)
	{
		free(stach);
		free(buffer);
		stach = NULL;
		buffer = NULL;
		return (NULL);
	}
	if (!buffer)
		return (NULL);
	line = ft_readline(fd, stach, buffer);
	free(buffer);
	buffer = NULL;
	if (!line)
		return (NULL);
	stach = edit_stach(line);
	return (line);
}
