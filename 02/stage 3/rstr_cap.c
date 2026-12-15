/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rstr_cap.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/10 13:29:36 by mzouhir           #+#    #+#             */
/*   Updated: 2025/12/10 13:42:45 by mzouhir          ###   ########.fr       */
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

	j = 1;
	if (ac == 1)
		return (write(1, "\n", 1), 0);
	while (j < ac)
	{
		lowcap(av[j]);
		i = 0;
		while (av[j][i])
		{
			if ((av[j][i] >= 'a' && av[j][i] <= 'z') &&
				(av[j][i + 1] == ' ' || av[j][i + 1] == '\0'))
				av[j][i] -= 32;
			write(1, &av[j][i], 1);
			i++;
		}
		j++;
		if (j != ac)
			write(1, "\n", 1);
	}
	write(1, "\n", 1);
	return (0);
}
