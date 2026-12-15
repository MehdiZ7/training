/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gnl.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/05 15:36:57 by mzouhir           #+#    #+#             */
/*   Updated: 2026/01/05 16:20:15 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

#define BUFFERSIZE 42

char	*ft_strdup(char *str)
{
	int		i;
	int		len;
	char	*res;

	len = 0;
	while (str[len])
		len++;
	i = 0;
	res = malloc(sizeof(char) * (len + 1));
	if (!res)
		return (NULL);
	while (str[i])
	{
		res[i] = str[i];
		i++;
	}
	res[i] = '\0';
	return (res);
}

char	*get_next_line(int fd)
{
	static char	buffer[BUFFERSIZE];
	char		line[100000];
	static int	x = 0;
	static int	r = 0;
	int			y;

	if (fd < 0)
		return (NULL);
	y = 0;
	while (1)
	{
		if (x >= r)
		{
			r = read(fd, buffer, BUFFERSIZE);
			x = 0;
			if (r <= 0)
				break ;
		}
		line[y++] = buffer[x++];
		if (buffer[x - 1] == '\n')
			break ;
	}
	line[y] = '\0';
	if (y == 0)
		return (NULL);
	return (ft_strdup(line));
}

#include <stdio.h>

int	main(int ac, char *av[])
{
	int		fd;
	char	*line;

	if (ac != 2)
		return (1);
	fd = open(av[1], O_RDONLY);
	while ((line = get_next_line(fd)))
	{
		printf("%s", line);
		free(line);
	}
	return (0);
}
