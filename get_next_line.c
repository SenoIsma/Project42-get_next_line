/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibouhlel <ibouhlel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/29 14:10:46 by ibouhlel          #+#    #+#             */
/*   Updated: 2024/06/04 14:12:23 by ibouhlel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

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
	if (!str)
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
	size_t	i;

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

char	*ft_read(int fd, char *buffer, char *str)
{
	ssize_t	ret;
	char	*tmp;

	ret = 1;
	while (!ft_strchr(str, '\n') && ret != 0)
	{
		ret = read(fd, buffer, BUFFER_SIZE);
		if (ret == -1)
		{
			buffer[0] = '\0';
			return (free(str), NULL);
		}
		if (ret == 0 && str[0] == '\0')
			return (free(str), NULL);
		buffer[ret] = 0;
		tmp = str;
		str = ft_strjoin(str, buffer);
		if (!str)
			return (NULL);
		free(tmp);
	}
	return (str);
}

void	ft_buffer(char *buffer, char *str)
{
	size_t	i;
	size_t	j;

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
}

char	*get_next_line(int fd)
{
	static char	buffer[BUFFER_SIZE + 1] = {0};
	char		*str;
	char		*line;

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
	ft_buffer(buffer, str);
	return (free(str), line);
}
/*
int main()
{
    int fd;
    char *line;
    int i = 0;
	printf("PREMIER TEST\n");
	printf("\n");
    fd = open("test.txt", O_RDONLY);
    if (fd == -1)
        return 1;
    while ((line = get_next_line(fd)) != NULL)
    {
		printf("\033[1;32m");
		printf("\n");
		printf("LIGNE %d\n", i);
        printf("%s", line);
		printf("\n");
		printf("\033[0m");
        free(line);
        i++;
        if (i >= 2)
            break;
    }
    while (i < 2)
    {
		printf("\033[1;31m");
		printf("LIGNE %d\n", i);
        printf("(null)\n");
		printf("\033[0m");
        i++;
    }
    close(fd);
	i = 0;
    printf("\n");
	printf("\n");
	printf("DEUXIEME TEST\n");
	printf("\n");
	fd = open("test.txt", O_RDONLY);
    if (fd == -1)
        return 1;
    while ((line = get_next_line(fd)) != NULL)
    {
		printf("\033[1;32m");
		printf("\n");
		printf("LIGNE %d\n", i);
        printf("%s", line);
		printf("\n");
		printf("\033[0m");
        free(line);
        i++;
        if (i >= 10)
            break;
    }
    while (i < 10)
    {
		printf("\033[1;31m");
		printf("LIGNE %d\n", i);
        printf("(null)\n");
		printf("\033[0m");
        i++;
    }
    close(fd);
    printf("\n");
    return 0;
}*/
