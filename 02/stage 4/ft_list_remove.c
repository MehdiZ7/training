/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_list_remove.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/10 14:57:44 by mzouhir           #+#    #+#             */
/*   Updated: 2025/12/10 15:16:54 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_list.h"
#include <stdlib.h>

void	ft_list_remove_if(t_list **begin_list, void *data_ref, int (*cmp)())
{
	t_list	*curr;
	t_list	*tmp;
	t_list	*prev;

	curr = *begin_list;
	prev = NULL;

	while (curr)
	{
		if ((*cmp)(data_ref, (*begin_list)->data) == 0)
		{
			tmp = curr;
			if (prev)
				prev->next = curr->next;
			else
				*begin_list = curr->next;
			curr = curr->next;
			free(tmp);
		}
		else
		{
			prev = curr;
			curr = curr->next;
		}
	}
}
