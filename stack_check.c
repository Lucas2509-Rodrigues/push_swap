/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_check.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lurodri2, gvillela                         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 15:01:00 by lurodri2          #+#    #+#             */
/*   Updated: 2026/11/27 12:00:00 by lurodri2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Returns 1 if the stack is sorted (smallest on top), 0 otherwise.
** An empty stack or a stack with one node counts as sorted.
*/
int	is_sorted(t_node *a)
{
	if (!a)
		return (1);
	while (a->next != NULL)
	{
		if (a->value > a->next->value)
			return (0);
		a = a->next;
	}
	return (1);
}

/*
** Returns 1 if a node with value `out` already exists, 0 otherwise.
** Used to reject duplicate arguments.
*/
int	has_value(t_node *a, int out)
{
	while (a)
	{
		if (a->value == out)
			return (1);
		a = a->next;
	}
	return (0);
}

/*
** Returns how disordered the stack is, from 0 (sorted) to 1 (reversed):
** the number of pairs out of order divided by the total number of pairs.
*/
double	disorder(t_node *a)
{
	double	count;
	t_node	*tmp;
	long	size;
	long	pairs;

	size = stack_size(a);
	if (!a || size < 2)
		return (0);
	count = 0;
	pairs = (size * (size - 1)) / 2;
	while (a->next != NULL)
	{
		tmp = a;
		while (tmp->next != NULL)
		{
			if (a->value > tmp->next->value)
				count++;
			tmp = tmp->next;
		}
		a = a->next;
	}
	count = count / pairs;
	return (count);
}
