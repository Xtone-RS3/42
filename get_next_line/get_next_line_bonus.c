/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gasoares <gasoares@student.42porto.co      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/20 11:24:48 by gasoares          #+#    #+#             */
/*   Updated: 2025/10/20 11:24:50 by gasoares         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "get_next_line_bonus.h"

char	*free_func(char *buffer, char *line)
{
	char	*hold;

	hold = ft_strjoin(buffer, line);
	free(buffer);
	return (hold);
}

char	*remaining(char *buffer)
{
	int		i;
	int		j;
	char	*result;

	i = 0;
	j = 0;
	while (buffer[i] && buffer[i] != '\n')
		i++;
	if (!buffer[i])
	{
		free(buffer);
		return (NULL);
	}
	result = ft_calloc(len_count(buffer) - i + 1, 1);
	i++;
	while (buffer[i])
	{
		result[j++] = buffer[i++];
	}
	free(buffer);
	return (result);
}

char	*splitter(char *buffer)
{
	int		i;
	int		j;
	char	*line;

	i = 0;
	j = 0;
	if (!buffer[0])
		return (NULL);
	while (buffer[i] && buffer[i] != '\n')
		i++;
	line = ft_calloc(i + 2, 1);
	while (buffer[j] && buffer[j] != '\n')
	{
		line[j] = buffer[j];
		j++;
	}
	if (buffer[j] && buffer[j] == '\n')
		line[j++] = '\n';
	return (line);
}

char	*ft_read(int fd, char *buffer)
{
	char	*result;
	int		bytes_read;

	if (!buffer)
		buffer = ft_calloc(1, 1);
	result = ft_calloc(BUFFER_SIZE + 1, 1);
	bytes_read = 1;
	while (bytes_read > 0)
	{
		bytes_read = read(fd, result, BUFFER_SIZE);
		if (bytes_read == -1)
		{
			free(result);
			return (NULL);
		}
		result[bytes_read] = 0;
		buffer = free_func(buffer, result);
		if (ft_strchr(result, '\n'))
			break;
	}
	free(result);
	return (buffer);
}

char	*get_next_line(int fd)
{
	static char	*buffer;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, 0, 0) < 0)
		return (NULL);
	buffer = ft_read(fd, buffer);
	if (!buffer)
		return (NULL);
	line = splitter(buffer);
	buffer = remaining(buffer);
	return(line);
}
/*
int	main(void)
{
	int			fd_test;
	char	*str;
	int		n;

	fd_test = open("test.txt",O_RDONLY);
	n = 1;
	while (n == 1)
	{
		str = get_next_line(fd_test);
		if (str == NULL)
			n = 0;
		printf("lap: %s",str);
		free(str);
	}
	return (0);
}*/
