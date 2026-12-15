/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_power_2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 15:48:52 by mzouhir           #+#    #+#             */
/*   Updated: 2025/11/27 15:53:31 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>

int	is_power_of_2(unsigned int n)
{
	unsigned int	i;

	i = 1;
	while (i < n)
	{
		i *= 2;
		if (i == n)
			return (1);
	}
	return (0);
}

int	main(void)
{
	printf("%d", is_power_of_2(1));
}
