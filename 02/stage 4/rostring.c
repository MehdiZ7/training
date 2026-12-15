/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rostring.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/10 16:36:32 by mzouhir           #+#    #+#             */
/*   Updated: 2025/12/10 17:00:03 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

int	main(int ac, char **av)
{
	int	start;
	int	stop;
	int	sstart;
	int	sstop;

	if (ac != 2)
		return (write(1, "\n", 1), 1);
	stop = 0;
	while (av[1][stop] == ' ')
		stop++;
	start = stop;
	while (av[1][stop] && av[1][stop] != ' ')
		stop++;
	sstop = stop;
	while (av[1][sstop])
	{
		while (av[1][sstop] == ' ')
			sstop++;
		sstart = sstop;
		while (av[1][sstop] != ' ' && av[1][sstop] != '\0')
			sstop++;
		if (sstart < sstop)
		{
			write(1, &av[1][sstart], sstop - sstart);
			write(1, " ", 1);
		}
	}
	write(1, &av[1][start], stop - start);
	write(1, "\n", 1);
	return (0);
}
