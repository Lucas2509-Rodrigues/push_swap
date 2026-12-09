/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lucas <lucas@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 15:01:00 by lucas             #+#    #+#             */
/*   Updated: 2026/12/04 16:07:52 by lucas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Chooses the sorting strategy based on the disorder value.
** Stacks of 5 nodes or fewer always use the simple sort: for such a
** small, constant n every class costs O(1) operations, and it gives the
** shortest sequence (at most 2 operations for 3 nodes, 10 for 5).
*/
static void	set_adaptive_strategy(t_info *info)
{
	if (info->disorder < 0.2)
		info->adaptive_choice = strat_simple;
	else if (info->disorder < 0.5)
		info->adaptive_choice = strat_medium;
	else
		info->adaptive_choice = strat_complex;
	if (stack_size(info->a) <= 5 || info->adaptive_choice == strat_simple)
		sort_simple(info);
	else if (info->adaptive_choice == strat_medium)
		sort_medium(info);
	else
		sort_complex(info);
}

void	solve(t_info *info)
{
	if (is_sorted(info->a))
		return ;
	if (info->strategy == strat_simple)
		sort_simple(info);
	else if (info->strategy == strat_medium)
		sort_medium(info);
	else if (info->strategy == strat_adaptive)
		set_adaptive_strategy(info);
	else if (info->strategy == strat_complex)
		sort_complex(info);
}

/*
** Sorts a stack of exactly 3 nodes with at most 2 operations:
** 1) send the biggest value to the bottom (ra if it is on top,
**    rra if it is in the middle);
** 2) if the two on top are out of order, swap them (sa).
*/
void	sort_three(t_info *info)
{
	t_node	*max;

	max = find_max(info->a);
	if (info->a == max)
		ra(info);
	else if ((info->a)->next == max)
		rra(info);
	if ((info->a)->value > (info->a)->next->value)
		sa(info);
}

/*
** While a has more than 3 nodes: bring the smallest to the top using
** the shortest direction (ra or rra) and push it to b.
** Then sort the last 3 and push everything back to a.
*/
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
