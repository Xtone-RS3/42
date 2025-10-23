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
#include "get_next_line.h"

//static int	(BUFFER_SIZE) = 10;
int	len_count(char *s)
{
	int	len;

	len = 0;
	while (s[len])
		len++;
	return (len);
}

char	*remaining(char *line, char *str)
{
	int		i;
	int		j;
	char	*result;

	i = 0;
	j = 0;
	while (line[i] == str[i])
		i++;
	if (i >= len_count(str))
	{
		free(str);
		return (NULL);
	}
	result = malloc(len_count(str) - i + 1);
	if (!result)
		return (NULL);
	while (j != len_count(str) - i)
	{
		result[j] = str[j + i];
		j++;
	}
	result[j] = '\0';
	free(str);
	return (result);
}

char	*splitter(char *str)
{
	int		i;
	int		j;
	char	*line;

	i = 0;
	j = 0;
	if (!str || !str[0])
		return (NULL);
	while (str[i] && str[i] != '\n')
		i++;
	if (str[i] == '\n')
		i++;
	line = malloc(i + 1);
	if (!line)
		return (NULL);
	while (j < i)
	{
		line[j] = str[j];
		j++;
	}
	line[i] = '\0';
	return (line);
}

char	*ft_strjoin(char *s1, char *s2)
{
	int		i;
	int		j;
	char	*result;

	if (s1 == NULL)
	{
		s1 = malloc(BUFFER_SIZE + 1);
		if (!s1)
			return NULL;
		s1[0] = '\0';
	}
	i = 0;
	j = 0;
	result = malloc(sizeof(char) * (len_count(s1) + len_count(s2) + 1));
	if (!result)
		return (NULL);
	while (s1[j])
	{
		result[j] = s1[j];
		j++;
	}
	while (s2[i])
		result[j++] = s2[i++];
	result[j] = '\0';
	free(s1);
	//free(s2);
	return (result);
}

char	*ft_strchr(char *s, int c)
{
	int				i;
	unsigned char	ch;

	i = 0;
	ch = c;
	if (ch == '\0')
	{
		i = len_count(s);
		return ((char *)s + i++);
	}
	while (s[i])
	{
		if (s[i] == ch)
			return ((char *)s + i);
		i++;
	}
	return (NULL);
}

char	*get_next_line(int fd)
{
	static char	*str = NULL;
	char		*line;
	char		buffer[1024];
	ssize_t		n;

	if (str == NULL)
	{
		str = (char *)malloc(sizeof(char) * (BUFFER_SIZE + 1));
		if (!str)
			return (NULL);
		str[0] = '\0';
	}
	while (!ft_strchr(str, '\n'))
	{
		n = read(fd, buffer, BUFFER_SIZE);
		if (n < 0)
		{
			free(str);
			str = NULL;
			return NULL;
		}
		if (n == 0)
			break;
		buffer[n] = '\0';
		str = ft_strjoin(str,buffer);
		if (!str)
			return (NULL);
	}
	if (str[0] == '\0')
	{
		free(str);
		str = NULL;
		return NULL;
	}
	line = splitter(str);
	str = remaining(line,str);
	return (line);
}


int	main(void)
{
	int			fd_test;
	char	*str;
	//int		n;

	fd_test = open("test.txt",O_RDONLY);

	str = get_next_line(fd_test);
	printf("lap: %s",str);
	//str = get_next_line(fd_test);
	//printf("lap: %s",str);
	//str = get_next_line(fd_test);
	//printf("lap: %s",str);
	
	
	
	
	
	
	
	
	/*
	n = 1;
	while (n == 1)
	{
		str = get_next_line(fd_test);
		if (str == NULL)
			n = 0;
		printf("lap: %s",str);
		free(str);
	}*/










	return (0);
}
