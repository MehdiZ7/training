/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   doop.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 14:01:26 by mzouhir           #+#    #+#             */
/*   Updated: 2025/11/27 14:06:50 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>

int	main(int ac, char **av)
{
	int	a;
	int	b;

	if (ac == 4)
	{
		a = atoi(av[1]);
		b = atoi(av[3]);
		if (av[2][0] == '+')
			printf("%i", a + b);
		else if (av[2][0] == '-')
			printf("%i", a - b);
		else if (av[2][0] == '*')
			printf("%i", a * b);
		else if (av[2][0] == '/')
			printf("%i", a / b);
		else if (av[2][0] == '%')
			printf("%i", a % b);
	}
	printf("\n");
	return (0);
}
