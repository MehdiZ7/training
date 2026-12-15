/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 14:16:39 by mzouhir           #+#    #+#             */
/*   Updated: 2025/12/11 14:36:53 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <stdio.h>

int	ft_isspace(char c)
{
	if (c == ' ' || ( c >= 9 && c <= 13))
		return (1);
	return (0);
}

int	count_word(char *str)
{
	int	i;
	int	count;
	int	inword;

	i = 0;
	inword = 0;
	count = 0;

	while (str[i])
	{
		if (!ft_isspace(str[i]) && inword == 0)
		{
			count++;
			inword = 1;
		}
		else
			inword = 0;
		i++;
	}
	return (count);
}

int	ft_lenword(char *str)
{
	int	i;

	i = 0;
	while (str[i] && !ft_isspace(str[i]))
		i++;
	return (i);
}

char	*ft_malloc(char *str)
{
	int	i;
	int	len;
	char	*word;
	i = 0;
	len = ft_lenword(str);
	word = malloc(sizeof(char) * (len + 1));
	while (str[i] && !ft_isspace(str[i]))
	{
		word[i] = str[i];
		i++;
	}
	word[i] = '\0';
	return (word);
}

char **ft_split(char *str)
{
	int	i;
	int	j;
	char **split;

	split = malloc(sizeof(char *) * (count_word(str) + 1));
	i = 0;
	j = 0;
	while (str[i])
	{
		while (str[i] && ft_isspace(str[i]))
			i++;
		if (str[i] && !ft_isspace(str[i]))
		{
			split[j] = ft_malloc(&str[i]);
			i++;
			j++;
		}
		while (str[i] && !ft_isspace(str[i]))
			i++;
	}
	split[j] = NULL;
	return (split);
}

int	main(int ac, char **av)
{
	(void)ac;
	int i;
	char **split;
	i = 0;
	split = ft_split(av[1]);
	while (split[i])
	{
		printf("%s\n", split[i]);
		i++;
	}
	return (0);
}
