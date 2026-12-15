/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pgcd.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/10 13:11:01 by mzouhir           #+#    #+#             */
/*   Updated: 2025/12/10 13:17:15 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <stdio.h>

int	main(int ac, char **av)
{
	int	a;
	int	b;
	int	i;

	if (ac != 3)
		return (printf("\n"), 0);
	a = atoi(av[1]);
	b = atoi(av[2]);
	i = a;
	while (1)
	{
		if (a % i == 0 && b % i == 0)
			return (printf("%d\n", i), 0);
		i--;
	}
}
