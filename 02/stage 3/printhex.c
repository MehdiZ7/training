/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printhex.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/10 13:17:59 by mzouhir           #+#    #+#             */
/*   Updated: 2025/12/10 13:26:18 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

void	ft_putchar(char c)
{
	write(1, &c, 1);
}

int	ft_atoi(char *str)
{
	int	res;
	int	i;

	i = 0;
	res = 0;
	while (str[i] >= '0' && str[i] <= '9')
	{
		res = res * 10 + str[i] - '0';
		i++;
	}
	return (res);
}

void	ft_printhex(int nbr)
{
	long	nb;
	char	*base;

	base = "0123456789abcdef";
	nb = nbr;
	if (nb > 15)
		ft_printhex(nbr / 16);
	ft_putchar(base[nb % 16]);
}

int	main(int ac, char **av)
{
	int	nb;

	if (ac != 2)
		return (ft_putchar('\n'), 0);
	nb = ft_atoi(av[1]);
	ft_printhex(nb);
	ft_putchar('\n');
	return (0);
}
