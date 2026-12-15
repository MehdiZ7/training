/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reversebit.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 17:10:28 by mzouhir           #+#    #+#             */
/*   Updated: 2025/11/27 17:21:14 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

unsigned char	reverse_bits(unsigned char bit)
{
	unsigned char	r;
	int				i;

	r = 0;
	i = 8;
	while (i > 0)
	{
		r = r * 2 + (bit % 2);
		bit /= 2;
		i--;
	}
	return (r);
}

void	printbit(unsigned char bit)
{
	unsigned char	octet;
	int				i;

	i = 7;
	while (i >= 0)
	{
		octet = (bit >> i & 1) + '0';
		write(1, &octet, 1);
		i--;
	}
}

int	main(void)
{
	printbit('c');
	write(1, "\n", 1);
	printbit(reverse_bits('c'));
}
