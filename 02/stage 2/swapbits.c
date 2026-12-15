/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swapbits.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 18:16:08 by mzouhir           #+#    #+#             */
/*   Updated: 2025/11/27 18:21:38 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

void	printbits(unsigned char octet)
{
	int				i;
	unsigned char	bit;

	i = 7;
	while (i >= 0)
	{
		bit = (octet >> i & 1) + '0';
		write(1, &bit, 1);
		i--;
	}
}

unsigned char	swapbit(unsigned char octet)
{
	return ((octet >> 4) | (octet << 4));
}

int	main(void)
{
	printbits('c');
	write(1, "\n", 1);
	printbits(swapbit('c'));
}
