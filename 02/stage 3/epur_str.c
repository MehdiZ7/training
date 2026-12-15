/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   epur_str.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/01 13:20:12 by mzouhir           #+#    #+#             */
/*   Updated: 2025/12/01 13:56:10 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

int	main(int ac, char **av)
{
	int	start;
	int stop;
	int	i;
	int	printed;

	i = 0;
	printed = 0;
	if (ac == 2)
	{
		while (av[1][i])
		{
			while (av[1][i] && av[1][i] == ' ')
				i++;
			if (!av[1][i])
				break ;
			start = i;
			while (av[1][i] && av[1][i] != ' ')
					i++;
				stop = i;
			if (printed)
				write(1, " ", 1);
			write(1, &av[1][start], stop - start);
			printed = 1;
		}
	}
	write(1, "\n", 1);
	return (0);
}
