/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fprime.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/10 14:33:23 by mzouhir           #+#    #+#             */
/*   Updated: 2025/12/10 14:48:28 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>

int	is_prime(int nbr)
{
	int	i;

	i = 2;
	while (i * i <= nbr)
	{
		if (nbr % i == 0)
			return (0);
		i++;
	}
	return (1);
}

int	main(int ac, char **av)
{
	int	nbr;
	int	i;
	int new;

	if (ac != 2)
		return (printf("\n"), 0);
	nbr = atoi(av[1]);
	while (1)
	{
		new = nbr;
		i = 2;
		while (i < nbr)
		{
			if (is_prime(i) && nbr % i == 0)
			{
				printf("%d", i);
				nbr /= i;
				break ;
			}
			i++;
		}
		if (nbr == new)
		{
			printf("%d", nbr);
			break ;
		}
		printf("*");
	}
	printf("\n");
	return (0);
}
