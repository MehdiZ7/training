/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   max.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 15:54:23 by mzouhir           #+#    #+#             */
/*   Updated: 2025/11/27 16:01:40 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>

int	max(int *tab, unsigned int len)
{
	int				found;
	unsigned int	i;

	found = tab[0];
	i = 1;
	while (i < len)
	{
		if (tab[i] > found)
			found = tab[i];
		i++;
	}
	return (found) ;
}

int	main(void)
{
	int	tab[]= {0, 15, -12,19, -5987};

	printf("%d", max(tab, 5));
	return (0);
}
