/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   atoi_base.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/01 14:19:50 by mzouhir           #+#    #+#             */
/*   Updated: 2025/12/01 15:16:50 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

int	check_base(char c, int base_len)
{
	char	*lbase;
	char	*ubase;
	int		i;

	i = 0;
	lbase = "0123456789abcdef";
	ubase = "0123456789ABCDEF";
	while (i < base_len)
	{
		if (c == lbase[i] || c == ubase[i])
			return (1);
		i++;
	}
	return (0);
}


int	ft_atoi_base(const char *str, int str_base)
{
	int	i;
	int	result;
	int sign;


	result = 0;
	sign = 1;
	i = 0;
	while (str[i] <= 32)
		i++;
	if (str[i] == '+' && str[i] != '-')
		i++;
	if (str[i] == '-')
	{
		sign *= -1;
		i++;
	}
	while (str[i] && check_base(str[i], str_base))
	{
		result *= str_base;
		if (str[i] >= '0' && str[i] <= '9')
			result += str[i] - '0';
		else if (str[i] >= 'a' && str[i] <= 'f')
			result += str[i] - 'a' + 10;
		else if (str[i] >= 'A' && str[i] <= 'F')
			result += str[i] - 'A' + 10;
		i++;
	}
	return (result * sign);
}

int	main(int ac, char **av)
{
	if (ac == 3)
	{
		printf("%d", ft_atoi_base(av[1], atoi(av[2])));
	}
}

