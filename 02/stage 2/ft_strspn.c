/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strspn.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 14:59:51 by mzouhir           #+#    #+#             */
/*   Updated: 2025/11/27 15:08:19 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <string.h>
#include <stdio.h>
#include <unistd.h>

size_t	ft_strspn(char *s, const char *accept)
{
	size_t	i;
	size_t	j;
	int		check;

	i = 0;
	while (s[i])
	{
		j = 0;
		check = 0;
		while (accept[j])
		{
			if (s[i] == accept[j])
				check = 1;
			j++;
		}
		if (check == 0)
			return (i);
		i++;
	}
	return (i);
}

int	main(int ac, char **av)
{
	if (ac == 3)
	{
		printf("ma fonction %zu \n", ft_strspn(av[1], av[2]));
		printf("la fonction %zu \n", strspn(av[1], av[2]));
	}
	return (0);
}
