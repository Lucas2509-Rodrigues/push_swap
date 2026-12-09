/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lurodri2, gvillela                         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 09:31:07 by lurodri2          #+#    #+#             */
/*   Updated: 2026/11/27 12:00:00 by lurodri2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Raw operations: they only change the stacks, they print nothing.
** Each one returns 1 if it did something and 0 if it could not.
*/

/*
** Swaps the first two nodes (used by sa / sb / ss).
*/
int	swap(t_node **head)
{
	t_node	*aux;
	t_node	*aux_2;

	if (!head || !*head || !(*head)->next)
		return (0);
	aux = (*head)->next;
	aux_2 = aux->next;
	aux->next = *head;
	(*head)->next = aux_2;
	*head = aux;
	return (1);
}

/*
** Moves the first node to the bottom (used by ra / rb / rr).
*/
int	rotate(t_node **head)
{
	t_node	*aux;
	t_node	*aux_2;

	if (!head || !*head || !(*head)->next)
		return (0);
	aux = *head;
	while (aux->next != NULL)
		aux = aux->next;
	aux->next = *head;
	aux_2 = (*head)->next;
	(*head)->next = NULL;
	*head = aux_2;
	return (1);
}

/*
** Moves the last node to the top (used by rra / rrb / rrr).
*/
int	reverse_rotate(t_node **head)
{
	t_node	*aux;
	t_node	*aux_2;

	if (!head || !*head || !(*head)->next)
		return (0);
	aux = *head;
	while (aux->next->next != NULL)
		aux = aux->next;
	aux_2 = aux->next;
	aux_2->next = *head;
	*head = aux_2;
	aux->next = NULL;
	return (1);
}

/*
** Takes the top node of `src` and puts it on top of `dst` (pa / pb).
*/
int	pp(t_node **dst, t_node **src)
{
	t_node	*p;

	if (!src || !*src || !dst)
		return (0);
	p = pop_front(src);
	push_front(dst, p);
	return (1);
}
