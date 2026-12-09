/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lurodri2, gvillela                         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 09:49:35 by gvillela          #+#    #+#             */
/*   Updated: 2026/12/04 14:12:10 by lurodri2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	assign_rank(t_info *info)
{
	int		i;
	t_node	*target;
	t_node	*compare;

	target = info->a;
	while (target != NULL)
	{
		i = 0;
		compare = info->a;
		while (compare != NULL)
		{
			if (compare->value < target->value)
				i++;
			compare = compare->next;
		}
		target->rank = i;
		target = target->next;
	}
}
