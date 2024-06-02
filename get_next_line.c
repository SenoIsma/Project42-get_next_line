/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibouhlel <ibouhlel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/29 14:10:46 by ibouhlel          #+#    #+#             */
/*   Updated: 2024/06/02 16:28:32 by ibouhlel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

size_t	ft_strlen_c(char *str, char c)
{
	int len;

	len = 0;
	while (str[len] && str[len] != c)
		len++;
	return (len);
}
size_t	ft_strlen(const char *s)
{
	int	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

char	*ft_strchr(const char *s, int c)
{
	char	i;

	i = c;
	while (*s)
	{
		if (*s == i)
			return ((char *)s);
		s++;
	}
	if (*s == '\0' && i == '\0')
		return ((char *)s);
	return (NULL);
}

void	*ft_calloc(size_t count, size_t size)
{
	void	*ptr;
	size_t	i;
	unsigned char	*str;

	if (size != 0 && count * size / size != count)
		return (NULL);
	ptr = (void *)malloc(count * size);
	if (ptr == NULL)
		return (NULL);
	i = 0;
	str = (unsigned char *)ptr;
	while (i < count * size)
	{
		str[i] = 0;
		i++;
	}
	return (ptr);
}

char	*ft_strdup(const char *s)
{
	size_t	i;
	char	*dup;
	size_t	len;

	len = ft_strlen(s);
	i = 0;
	dup = malloc(sizeof(char) * (len + 1));
	if (dup == NULL)
		return (NULL);
	while (i < len + 1)
	{
		dup[i] = s[i];
		i++;
	}
	return (dup);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*str;
	size_t	i;
	size_t	j;

	if (s1 == NULL)
		return (ft_strdup(s2));
	if (s2 == NULL)
		return (ft_strdup(s1));
	str = ft_calloc(sizeof(char), (ft_strlen(s1) + ft_strlen(s2) + 1));
	if (str == NULL)
		return (NULL);
	i = 0;
	while (s1[i])
	{
		str[i] = s1[i];
		i++;
	}
	j = 0;
	while (s2[j])
	{
		str[i] = s2[j];
		i++;
		j++;
	}
	return (str);
}

char	*ft_line(char *str)
{
	char	*line;
	int		i;

	line = ft_calloc(sizeof(char), (ft_strlen_c(str, '\n') + 2));
	if (!line)
		return (NULL);
	i = 0;
	while (str[i] && str[i] != '\n')
	{
		line[i] = str[i];
		i++;
	}
    if (str[i] == '\n')
    {
        line[i] = '\n';
        i++;
    }
	line[i] = '\0';
	return (line);
}
char *ft_read(int fd, char *buffer, char *str)
{
	ssize_t ret;
	char *tmp;

	ret = 1;
	while (!ft_strchr(str, '\n') && ret != 0)
	{
		ret = read(fd, buffer, BUFFER_SIZE);
		if (ret == -1)
			return (free(str), NULL);
		if (ret == 0)
		{
			if (str[0] == '\0')
                return (free(str), NULL);
            break;
		}
		buffer[ret] = 0;
		tmp = str;
		str = ft_strjoin(str, buffer);
		if (!str)
			return (NULL);
		free(tmp);
	}
	return (str);
}
char	*get_next_line(int fd)
{
	static char buffer[BUFFER_SIZE + 1] = {0};
	char		*str;
	char		*line;
	int			i;
	int			j;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	str = ft_strdup(buffer);
	if (!str)
		return (NULL);
	str = ft_read(fd, buffer, str);
	if (!str)
		return (NULL);
	line = ft_line(str);
	if (!line)
		return (NULL);
	i = 0;
	while (str[i] && str[i] != '\n')
		i++;
	if (str[i] == '\n')
		i++;
	j = 0;
	while (str[i])
	{
		buffer[j] = str[i];
		i++;
		j++;
	}
	buffer[j] = '\0';
	return (free(str), line);
}
/*
int main()
{
    int fd;
    char *line;
    int i = 0;

    fd = open("test.txt", O_RDONLY);
    if (fd == -1)
        return 1;
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
        i++;
        if (i >= 10)
            break;
    }
    while (i < 10)
    {
        printf("(null)");
        i++;
    }
    close(fd);
    printf("\n");
    return 0;
}*/