/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibouhlel <ibouhlel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/29 14:10:46 by ibouhlel          #+#    #+#             */
/*   Updated: 2024/05/30 14:12:37 by ibouhlel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int	ft_strchr(char* str, char c)
{
	int	i;
	
	i = 0;
	while(str[i])
	{
		if (str[i] == c)
			return (1);
		i++;
	}
	return (0);
}

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

char	*ft_strjoin(char *str, char *sstr)
{
	size_t	i;
	size_t	j;
	char	*result;

	if (!str)
	{
		str = (char *)malloc(1 * sizeof(char));
		str[0] = '\0';
	}
	if (!str || !sstr)
		return (NULL);
	result = malloc(sizeof(char) * ((ft_strlen(str) + ft_strlen(sstr)) + 1));
	if (result == NULL)
		return (NULL);
	i = -1;
	j = 0;
	if (str)
		while (str[++i] != '\0')
			result[i] = str[i];
	while (sstr[j] != '\0')
		result[i++] = sstr[j++];
	result[ft_strlen(str) + ft_strlen(sstr)] = '\0';
	free(str);
	return (result);
}

char	*ft_split(char *str)
{
	int		i;
	char	*result;

	i = 0;
	if (!str[i])
		return (NULL);
	while (str[i] && str[i] != '\n')
		i++;
	result = (char *)malloc(sizeof(char) * (i + 2));
	if (!result)
		return (NULL);
	i = 0;
	while (str[i] && str[i] != '\n')
	{
		result[i] = str[i];
		i++;
	}
	if (str[i] == '\n')
	{
		result[i] = str[i];
		i++;
	}
	result[i] = '\0';
	return (result);
}

char	*ft_new_str(char *str)
{
	int		i;
	int		j;
	char	*result;

	i = 0;
	while (str[i] && str[i] != '\n')
		i++;
	if (!str[i])
	{
		free(str);
		return (NULL);
	}
	result = (char *)malloc(sizeof(char) * (ft_strlen(str) - i + 1));
	if (!result)
		return (NULL);
	i++;
	j = 0;
	while (str[i])
		result[j++] = str[i++];
	result[j] = '\0';
	free(str);
	return (result);
}


char    *get_next_line(int fd)
{
	char			*temp;
	static char 	sstr[BUFFER_SIZE + 1];
	int				i;
	char			*line;
	int				j;
	
	if (fd <= 0 || BUFFER_SIZE <= 0) // superieur a zero 
        return (NULL);
	temp = NULL;
	temp = ft_strjoin(temp, sstr);
	if (!temp)
		return (NULL);
	i = 1;
	while (ft_strchr(sstr, '\n') == 0 && i)
	{
		i = read(fd, sstr, BUFFER_SIZE);
		if (i <= 0)
		{
			free(temp);
			return (NULL);
		}
		sstr[i] = '\0';
		temp = ft_strjoin(temp, sstr);
		if (!temp)
			return (NULL);
	}
	line = ft_split(temp);
	if (!line)
		return(NULL);
	temp = ft_new_str(temp);
	if (!temp)
		return (NULL);
	j = 0;
    while (temp[j] && j < ft_strlen(temp))
    {
        sstr[j] = temp[j];
        j++;
    }
    free(temp);
    while (j < BUFFER_SIZE)
    {
        sstr[j] = 0;
        j++;
	}
	return (line);
}