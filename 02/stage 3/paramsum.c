/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   paramsum.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/10 13:02:05 by mzouhir           #+#    #+#             */
/*   Updated: 2025/12/10 13:06:52 by mzouhir          ###   ########.fr       */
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

int	main(int ac, char **av)
{
	int	res;

	(void)av;
	res = ac - 1;
	ft_putnbr(res);
	return (0);
}
