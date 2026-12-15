/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   filter.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/05 11:59:15 by mzouhir           #+#    #+#             */
/*   Updated: 2026/01/06 12:10:34 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

char	*ft_copy(char *res, char *buffer, int index, int bytes_read)
{
	int	i;

	i = 0;
	while (i < bytes_read)
	{
		res[index] = buffer[i];
		index++;
		i++;
	}
	res[index] = '\0';
	return (res);
}

char	*get_input(char *buffer, int bytes_read)
{
	char	*res;
	int		total;

	res = NULL;
	total = 0;
	bytes_read = read(STDIN_FILENO, buffer, 128);
	while (bytes_read > 0)
	{
		res = realloc(res, total + bytes_read + 1);
		if (!res)
			return (perror("error"), NULL);
		res = ft_copy(res, buffer, total, bytes_read);
		total += bytes_read;
		bytes_read = read(STDIN_FILENO, buffer, 128);
	}
	if (res == NULL)
	{
		res = malloc(sizeof(char));
		if (!res)
			return (perror("error"), NULL);
	}
	else if (bytes_read == -1)
		return (free(res), NULL);
	return (res[total] = '\0', res);
}

int	check_pattern(char *in, char *str, int index)
{
	int	len;
	int	i;

	i = 0;
	len = strlen(str);
	while (in[index] && i < len)
	{
		if (in[index] == str[i])
		{
			index++;
			i++;
		}
		else
			return (0);
	}
	if (i == len)
		return (1);
	else
		return (0);
}

void	print_pattern(int len)
{
	int	i;

	i = 0;
	while (i < len)
	{
		printf("*");
		i++;
	}
}

int	main(int ac, char **av)
{
	char	buffer[128];
	int		bytes_read;
	char	*str;
	int		i;

	if (ac != 2 || av[1][0] == '\0')
		return (1);
	bytes_read = 0;
	i = 0;
	str = get_input(buffer, bytes_read);
	if (!str)
		return (1);
	while (str[i])
	{
		if (check_pattern(str, av[1], i))
		{
			print_pattern(strlen(av[1]));
			i += strlen(av[1]);
		}
		else
		{
			printf("%c", str[i]);
			i++;
		}
	}
	free(str);
	return (0);
}
