/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tab_mult.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/10 14:05:42 by mzouhir           #+#    #+#             */
/*   Updated: 2025/12/10 14:20:31 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

void	ft_putchar(char c)
{
	write(1, &c, 1);
}

void	ft_putnbr(int nbr)
{
	long	nb;

	nb = nbr;
	if (nb > 9)
		ft_putnbr(nbr / 10);
	ft_putchar(nb % 10 + '0');
}

int	ft_atoi(char *nbr)
{
	int	res;
	int	i;

	res = 0;
	i = 0;
	while (nbr[i] >= '1' && nbr[i] <= '9')
	{
		res = res * 10 + nbr[i] - '0';
		i++;
	}
	return (res);
}

int	main(int ac, char **av)
{
	int	i;
	int	sum;
	int	mult;

	if (ac != 2)
		return (write(1, "\n", 1), 0);
	i = 1;
	mult = ft_atoi(av[1]);
	while (i < 10)
	{
		sum = i * mult;
		ft_putnbr(i);
		write(1, " x ", 3);
		ft_putnbr(mult);
		write(1, " = ", 3);
		ft_putnbr(sum);
		write(1, "\n", 1);
		i++;
	}
	return (0);
}
