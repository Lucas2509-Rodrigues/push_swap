/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lurodri2, gvillela                         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 10:57:14 by gvillela          #+#    #+#             */
/*   Updated: 2026/12/10 11:15:00 by lurodri2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	push_chunks_to_b(t_info *info, int range)
{
	int	i;
	int	limit;

	i = 0;
	limit = stack_size(info->a) - 3;
	while (stack_size(info->a) > 3)
	{
		if (info->a->rank < limit && info->a->rank <= i)
		{
			pb(info);
			rb(info);
			i++;
		}
		else if (info->a->rank < limit && info->a->rank <= i + range)
		{
			pb(info);
			i++;
		}
		else
			ra(info);
	}
	sort_three(info);
}

static int	find_rank_pos(t_info *info, int target_rank)
{
	t_node	*curr;
	int		pos;

	pos = 0;
	curr = info->b;
	while (curr != NULL && curr->rank != target_rank)
	{
		curr = curr->next;
		pos++;
	}
	return (pos);
}

static void	rotate_b_to_top(t_info *info, int pos)
{
	if (pos <= stack_size(info->b) / 2)
	{
		while (pos > 0)
		{
			rb(info);
			pos--;
		}
	}
	else
	{
		while (pos < stack_size(info->b))
		{
			rrb(info);
			pos++;
		}
	}
}

static void	push_back_to_a(t_info *info)
{
	int	pos;

	while (stack_size(info->b) > 0)
	{
		pos = find_rank_pos(info, stack_size(info->b) - 1);
		rotate_b_to_top(info, pos);
		pa(info);
	}
}

void	sort_medium(t_info *info)
{
	int	range;

	assign_rank(info);
	range = ft_sqrt(stack_size(info->a));
	if (stack_size(info->a) >= 100)
		range = range * 3 / 2;
	push_chunks_to_b(info, range);
	push_back_to_a(info);
}
