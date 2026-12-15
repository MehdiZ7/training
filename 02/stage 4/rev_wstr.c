/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rev_wstr.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/10 17:02:07 by mzouhir           #+#    #+#             */
/*   Updated: 2025/12/10 17:19:06 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

int	main(int ac, char **av)
{
	int	start;
	int	stop;

	start = 0;
	if (ac != 2)
		return (write(1, "\n", 1), 1);
	while (av[1][start])
		start++;
	while (start >= 0)
	{
		while (start >= 0 && (av[1][start] == '\0' || av[1][start] == ' '))
			start--;
		stop = start;
		while (start >= 0 && av[1][start] != ' ')
			start--;
		if (stop >= 0)
		{
			write(1, &av[1][start + 1], stop - start);
			if (start >= 0)
				write(1, " ", 1);
		}
	}
	write(1, "\n", 1);
	return (0);
}
