/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lurodri2, gvillela                         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 10:00:00 by gvillela          #+#    #+#             */
/*   Updated: 2026/12/09 14:41:25 by lurodri2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Middle rank of the first len nodes of a stack: (min + max) / 2.
*/
static int	get_pivot_rank(t_node *stack, int len)
{
	int	max;
	int	min;

	if (!stack)
		return (0);
	max = stack->rank;
	min = stack->rank;
	while (stack != NULL && len > 0)
	{
		if (stack->rank > max)
			max = stack->rank;
		else if (stack->rank < min)
			min = stack->rank;
		stack = stack->next;
		len--;
	}
	return ((min + max) / 2);
}

/*
** Brings back to the top the count nodes that were rotated to the bottom.
** Not needed when those nodes are the whole stack.
*/
static void	rewind_back(t_info *info, int count, char stack_name)
{
	if (stack_name == 'a' && count == stack_size(info->a))
		return ;
	if (stack_name == 'b' && count == stack_size(info->b))
		return ;
	while (count > 0)
	{
		if (stack_name == 'a')
			rra(info);
		else
			rrb(info);
		count--;
	}
}

/*
** Sorts the len nodes on top of B back into A: the bigger half goes to A
** first, then the smaller half is handled recursively.
*/
void	quicksort_b(t_info *info, int len)
{
	int	pivot;
	int	pushed;
	int	orig_len;

	if (sort_base_b(info, len))
		return ;
	pivot = get_pivot_rank(info->b, len);
	pushed = 0;
	orig_len = len;
	while (len-- > 0)
	{
		if (info->b->rank > pivot)
		{
			pa(info);
			pushed++;
		}
		else
			rb(info);
	}
	rewind_back(info, orig_len - pushed, 'b');
	quicksort_a(info, pushed);
	quicksort_b(info, orig_len - pushed);
}

/*
** Sorts the len nodes on top of A: the smaller half goes to B, the bigger
** half stays and is sorted first, then the smaller half comes back.
*/
void	quicksort_a(t_info *info, int len)
{
	int	pivot;
	int	pushed;
	int	orig_len;

	if (sort_base_a(info, len))
		return ;
	pivot = get_pivot_rank(info->a, len);
	pushed = 0;
	orig_len = len;
	while (len-- > 0)
	{
		if (info->a->rank <= pivot)
		{
			pb(info);
			pushed++;
		}
		else
			ra(info);
	}
	rewind_back(info, orig_len - pushed, 'a');
	quicksort_a(info, orig_len - pushed);
	quicksort_b(info, pushed);
}

/*
** Complex strategy: quicksort between the two stacks, O(n log n).
*/
void	sort_complex(t_info *info)
{
	if (stack_size(info->a) <= 5)
	{
		sort_small(info);
		return ;
	}
	assign_rank(info);
	quicksort_a(info, stack_size(info->a));
}
