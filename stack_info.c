/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_info.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lurodri2, gvillela                         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 15:01:00 by lurodri2          #+#    #+#             */
/*   Updated: 2026/11/27 12:00:00 by lurodri2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Returns how many nodes the stack has (0 if it is empty).
*/
int	stack_size(t_node *head)
{
	int	count;

	count = 0;
	while (head)
	{
		count++;
		head = head->next;
	}
	return (count);
}

/*
** Returns the node that holds the biggest value (NULL if the stack is empty).
*/
t_node	*find_max(t_node *a)
{
	t_node	*max;

	max = a;
	while (a)
	{
		if (max->value < a->value)
			max = a;
		a = a->next;
	}
	return (max);
}

/*
** Returns the node that holds the smallest value (NULL if the stack is empty).
*/
t_node	*find_min(t_node *a)
{
	t_node	*min;

	min = a;
	while (a)
	{
		if (min->value > a->value)
			min = a;
		a = a->next;
	}
	return (min);
}

/*
** Returns the position of `min` in the stack (0 = top).
** If `min` is not in the stack, returns the stack size.
*/
int	find_index(t_node *a, t_node *min)
{
	int	index;

	index = 0;
	while (a)
	{
		if (a == min)
			return (index);
		index++;
		a = a->next;
	}
	return (index);
}
