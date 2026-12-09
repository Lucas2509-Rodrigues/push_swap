/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lurodri2, gvillela                         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 14:35:38 by lurodri2          #+#    #+#             */
/*   Updated: 2026/12/09 14:41:41 by lurodri2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_simple(t_info *info)
{
	t_node	*min;
	int		index;

	if (stack_size(info->a) == 2)
	{
		sa(info);
		return ;
	}
	index = 0;
	while (stack_size(info->a) > 3)
	{
		min = find_min(info->a);
		index = find_index(info->a, min);
		if (index <= stack_size(info->a) / 2)
			while (info->a != min)
				ra(info);
		else
			while (info->a != min)
				rra(info);
		pb(info);
	}
	sort_three(info);
	while (info->b)
		pa(info);
}
