/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lucas <lucas@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 10:57:14 by gvillela          #+#    #+#             */
/*   Updated: 2026/12/07 13:07:57 by lucas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	push_chunks_to_b(t_info *info, int range)
{
	int	i;

	i = 0;
	while (stack_size(info->a) > 0)
	{
		if (info->a->rank <= i)
		{
			pb(info);
			rb(info);
			i++;
		}
		else if (info->a->rank <= i + range)
		{
			pb(info);
			i++;
		}
		else
			ra(info);
	}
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
	
	if (stack_size(info->a) == 2)
	{
		sa(info);
		return ;
	}		
	else if (stack_size(info->a) == 3)
	{
		sort_three(info);
		return ;
	}

	if (stack_size(info->a) <= 16)
	{	
		sort_simple(info);
		return ;
	}
	assign_rank(info);
	range = ft_sqrt(stack_size(info->a));
	if (stack_size(info->a) >= 100)
		range = range * 3 / 2;
	push_chunks_to_b(info, range);
	push_back_to_a(info);
}

