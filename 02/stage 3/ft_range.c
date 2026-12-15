/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_range.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/01 15:51:06 by mzouhir           #+#    #+#             */
/*   Updated: 2025/12/01 16:28:41 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <stdio.h>

int	*ft_range(int start, int end)
{
	int	len;
	int	*range;
	int	i;

	i = 0;
	if (start < end)
		len = end - start;
	else if (start > end)
		len = start - end;
	else
		len = 1;
	range = malloc(sizeof(int) * len);
	if (!range)
		return (NULL);
	if (start < end)
	{
		while (i < len)
		{
			range[i] = start + 1;
			start++;
			i++;
		}
	}
	else if (start > end)
	{
		while (i < len)
		{
			range[i] = end + 1;
			end++;
			i++;
		}
	}
	else
		range[i] = start;
	return (range);
}

int	main(void)
{
	int	*range;
	int	i;

	i = 0;
	range = ft_range(18, 18);
	while (i < 8)
	{
		printf("%d ", range[1]);
		i++;
	}
}
