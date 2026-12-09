/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions_b.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lurodri2, gvillela                         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 11:45:51 by lurodri2          #+#    #+#             */
/*   Updated: 2026/11/27 12:00:00 by lurodri2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Operations on stack b: do the move, print its name and count it.
*/

void	sb(t_info *info)
{
	swap(&info->b);
	if (!info->b || !info->b->next)
		return ;
	write(1, "sb\n", 3);
	info->counts[SB]++;
}

void	rb(t_info *info)
{
	rotate(&info->b);
	if (!info->b || !info->b->next)
		return ;
	write(1, "rb\n", 3);
	info->counts[RB]++;
}

void	rrb(t_info *info)
{
	reverse_rotate(&info->b);
	if (!info->b || !info->b->next)
		return ;
	write(1, "rrb\n", 4);
	info->counts[RRB]++;
}

void	pb(t_info *info)
{
	if (!pp(&info->b, &info->a))
		return ;
	write(1, "pb\n", 3);
	info->counts[PB]++;
}
