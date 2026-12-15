/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_rrange.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/10 11:01:40 by mzouhir           #+#    #+#             */
/*   Updated: 2025/12/10 12:37:14 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <stdio.h>

int	*ft_rrange(int start, int end)
{
	int	len;
	int	*range;
	int	i;

	i = 0;
	if (end > start)
		len = end - start + 1;
	else if (start > end)
		len = start - end + 1;
	else
		len = 1;
	range = malloc(sizeof(int) * len);
	if (range == NULL)
		return (NULL);
	if (end > start)
	{
		while (i < len)
		{
			range[i] = start + i;
			i++;
		}
	}
	else if (start > end)
	{
		while (i < len)
		{
			range[i] = end + i;
			i++;
		}
	}
	else
		range[i] = start;
	return (range);
}

int main(void)
{
	int i;
	int *range;

	i = 0;
	range = ft_rrange(1, 5);
	while (i < 5)
	{
		printf("%d", range[i]);
		i++;
	}
	return (0);
}
