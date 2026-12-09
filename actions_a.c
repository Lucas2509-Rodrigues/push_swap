/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions_a.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lurodri2, gvillela                         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 11:45:51 by lurodri2          #+#    #+#             */
/*   Updated: 2026/11/27 12:00:00 by lurodri2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Operations on stack a: do the move, print its name and count it.
*/

void	sa(t_info *info)
{
	swap(&info->a);
	if (!info->a || !info->a->next)
		return ;
	write(1, "sa\n", 3);
	info->counts[SA]++;
}

void	ra(t_info *info)
{
	rotate(&info->a);
	if (!info->a || !info->a->next)
		return ;
	write(1, "ra\n", 3);
	info->counts[RA]++;
}

void	rra(t_info *info)
{
	reverse_rotate(&info->a);
	if (!info->a || !info->a->next)
		return ;
	write(1, "rra\n", 4);
	info->counts[RRA]++;
}

void	pa(t_info *info)
{
	if (!pp(&info->a, &info->b))
		return ;
	write(1, "pa\n", 3);
	info->counts[PA]++;
}
