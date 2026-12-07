/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gvillela <gvillela@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 10:00:00 by gvillela          #+#    #+#             */
/*   Updated: 2026/12/07 22:29:16 by lucas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Sorts the 3 nodes on top of A (ascending) without touching what is below.
*/
static void	sort_three_a(t_info *info)
{
	if (info->a->rank > info->a->next->rank)
		sa(info);
	if (info->a->next->rank > info->a->next->next->rank)
	{
		ra(info);
		sa(info);
		rra(info);
	}
	if (info->a->rank > info->a->next->rank)
		sa(info);
}

/*
** Base case for A: handles chunks of up to 3 nodes.
** Returns 1 if the chunk was handled, 0 if it is still too big.
*/
int	sort_base_a(t_info *info, int len)
{
	if (len > 3)
		return (0);
	if (len == 2)
	{
		if (info->a->rank > info->a->next->rank)
			sa(info);
	}
	else if (len == 3)
		sort_three_a(info);
	return (1);
}

/*
** Sorts the 3 nodes on top of B (descending) and sends them back to A.
*/
static void	sort_three_b(t_info *info)
{
	if (info->b->rank < info->b->next->rank)
		sb(info);
	if (info->b->next->rank < info->b->next->next->rank)
	{
		rb(info);
		sb(info);
		rrb(info);
	}
	if (info->b->rank < info->b->next->rank)
		sb(info);
	pa(info);
	pa(info);
	pa(info);
}

/*
** Base case for B: sends chunks of up to 3 nodes back to A in order.
** Returns 1 if the chunk was handled, 0 if it is still too big.
*/
int	sort_base_b(t_info *info, int len)
{
	if (len > 3)
		return (0);
	if (len == 1)
		pa(info);
	else if (len == 2)
	{
		if (info->b->rank < info->b->next->rank)
			sb(info);
		pa(info);
		pa(info);
	}
	else if (len == 3)
		sort_three_b(info);
	return (1);
}
