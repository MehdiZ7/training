/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_str.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/01 13:57:06 by mzouhir           #+#    #+#             */
/*   Updated: 2025/12/01 14:11:29 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

int	main(int ac, char **av)
{
	int	i;
	int	printed;
	int	start;
	int	stop;

	i = 0;
	printed = 0;
	if (ac == 2)
	{
		while (av[1][i])
		{
			while (av[1][i] && av[1][i] <= 32)
				i++;
			if (!av[1][i])
				break ;
			start = i;
			while (av[1][i] && av[1][i] > 32)
				i++;
			stop = i;
			if (printed)
				write(1, "   ", 3);
			write(1, &av[1][start], stop - start);
			printed = 1;
		}
	}
	write(1, "\n", 1);
	return (0);
}
