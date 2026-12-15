/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   first_word.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/26 11:40:19 by mzouhir           #+#    #+#             */
/*   Updated: 2025/11/26 12:07:48 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

void	ft_putchar(char c)
{
	write(1, &c, 1);
}

int	main(int argc, char **argv)
{
	int	i;

	i = 0;
	if (argc == 2)
	{
		while (argv[1][i] && (argv[1][i] == ' ' || (argv[1][i] >= 7 && argv[1][i] <= 13)))
			i++;
		while (argv[1][i] && (argv[1][i] != ' ' && (argv[1][i] < 7 || argv[1][i]>13)))
		{
			ft_putchar(argv[1][i]);
			i++;
		}
	}
	ft_putchar('\n');
}
