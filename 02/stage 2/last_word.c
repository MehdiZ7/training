/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   last_word.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 15:27:34 by mzouhir           #+#    #+#             */
/*   Updated: 2025/11/27 15:46:11 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

int	main(int ac, char **av)
{
	int	end;
	int	start;

	end = 0;
	if (ac == 2)
	{
		while (av[1][end])
			end++;
		end--;
		while (end >= 0 && (av[1][end] == ' '
			|| (av[1][end] >= 9 && av[1][end] <= 13)))
			end--;
		start = end;
		while (start >= 0 && av[1][start] != ' ' &&
			(av[1][start] < 9 || av[1][start] > 13))
			start--;
		start++;
		while (start <= end)
		{
			write(1, &av[1][start], 1);
			start++;
		}
	}
	write(1, "\n", 1);
	return (0);
}
