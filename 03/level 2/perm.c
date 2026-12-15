/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   perm.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/05 16:39:53 by mzouhir           #+#    #+#             */
/*   Updated: 2026/01/08 13:00:25 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdio.h>

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

void	ft_putstr(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		write(1, &str[i], 1);
		i++;
	}
}

void	swap(char *c1, char *c2)
{
	char	tmp;

	tmp = *c1;
	*c1 = *c2;
	*c2 = tmp;
}

void	sort_arg(char *str)
{
	int		i;
	int		j;

	i = 0;
	while (str[i])
	{
		j = i + 1;
		while (str[j])
		{
			if (str[i] > str[j])
				swap(&str[i], &str[j]);
			j++;
		}
		i++;
	}
}

void	permut(char *str, int index)
{
	int	len;
	int	i;

	i = index;
	len = ft_strlen(str);
	if (index == len - 1)
	{
		ft_putstr(str);
		write(1, "\n", 1);
		return ;
	}
	while (i < len)
	{
		swap(&str[index], &str[i]);
		permut(str, index + 1);
		swap(&str[index], &str[i]);
		i++;
	}
}

int	main(int ac, char **av)
{
	if (ac != 2)
		return (1);
	sort_arg(av[1]);
	permut(av[1], 0);
	return (0);
}
