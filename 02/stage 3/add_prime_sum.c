/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   add_prime_sum.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/01 12:54:18 by mzouhir           #+#    #+#             */
/*   Updated: 2025/12/10 14:48:30 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

int	ft_atoi(char *nb)
{
	int	i;
	int	result;

	result = 0;
	i = 0;
	while (nb[i] >= '0' && nb[i] <= '9')
	{
		result = result * 10 + nb[i] - '0';
		i++;
	}
	return (result);
}

void	ft_putnbr(int nbr)
{
	char	c;

	if (nbr > 9)
		ft_putnbr(nbr / 10);
	c = nbr % 10 + '0';
	write(1, &c, 1);
}

int	is_prime(int nbr)
{
	int	i;

	if (nbr <= 1)
		return (0);
	i = 2;
	while (i * i <= nbr)
	{
		if (nbr % i == 0)
			return (0);
		i++;
	}
	return (1);
}

int	add_prime(int nbr)
{
	int	i;
	int	result;

	result = 0;
	i = 2;
	while (i <= nbr)
	{
		if (is_prime(i) == 1)
			result += i;
		i++;
	}
	return (result);
}

int	main(int ac, char **av)
{
	int	prime;
	int	result;

	prime = 0;
	result = 0;
	if (ac == 2)
	{
		prime = ft_atoi(av[1]);
		result = add_prime(prime);
		ft_putnbr(result);
	}
	else
		ft_putnbr(0);
	write(1, "\n", 1);
	return (0);
}
