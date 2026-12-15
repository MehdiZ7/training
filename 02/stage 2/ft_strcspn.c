/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strcspn.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 14:43:35 by mzouhir           #+#    #+#             */
/*   Updated: 2025/11/27 14:57:48 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdio.h>
#include <string.h>

size_t	ft_strcspn(char *s1, const char *reject)
{
	size_t	i;
	size_t	j;

	i = 0;
	while (s1[i])
	{
		j = 0;
		while (reject[j])
		{
			if (s1[i] == reject[j])
				return (i);
			j++;
		}
		i++;
	}
	return (i);
}

int	main(int ac, char **av)
{
	if (ac == 3)
	{
		printf("ma fonction : %zu\n", ft_strcspn(av[1], av[2]));
		printf("la fonction : %zu\n", strcspn(av[1], av[2]));
	}
	return (0);
}
