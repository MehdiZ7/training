/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str_cap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/10 13:42:57 by mzouhir           #+#    #+#             */
/*   Updated: 2025/12/10 14:05:27 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

void	lowcap(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] >= 'A' && str[i] <= 'Z')
			str[i] += 32;
		i++;
	}
}

int	main(int ac, char **av)
{
	int	i;
	int	j;
	int	inword;

	j = 1;
	if (ac == 1)
		return (write(1, "\n", 1), 0);
	while (j < ac)
	{
		lowcap(av[j]);
		if (av[j][0] >= 'a' && av[j][0] <= 'z')
			inword = 0;
		else
			inword = 1;
		i = 0;
		while (av[j][i])
		{
			if (av[j][i] == ' ')
				inword = 0;
			if (av[j][i] >= 'a' && av[j][i] <= 'z' && inword == 0)
			{
			av[j][i] -= 32;
			inword = 1;
			}
			write(1, &av[j][i], 1);
			i++;
		}
		write(1, "\n", 1);
		j++;
	}
}
