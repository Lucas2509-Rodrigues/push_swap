/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   node_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lurodri2, gvillela                         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 11:53:09 by lurodri2          #+#    #+#             */
/*   Updated: 2026/12/04 14:14:19 by lurodri2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Allocates a new node with `value`. Returns NULL if malloc fails.
*/
t_node	*new_node(int value)
{
	t_node	*ptr;

	ptr = malloc(sizeof(t_node));
	if (!ptr)
		return (NULL);
	ptr->value = value;
	ptr->next = NULL;
	ptr->rank = 0;
	return (ptr);
}

/*
** Puts `node` on top of the stack.
*/
void	push_front(t_node **head, t_node *node)
{
	if (!head || !node)
		return ;
	node->next = *head;
	*head = node;
}

/*
** Removes the top node from the stack and returns it (NULL if empty).
*/
t_node	*pop_front(t_node **head)
{
	t_node	*p;

	if (!head || !*head)
		return (NULL);
	p = *head;
	*head = p->next;
	p->next = NULL;
	return (p);
}

/*
** Adds a new node with value `out` at the END of the stack.
** Returns 1 on success, 0 if malloc fails.
*/
int	append_node(t_node **a, int out)
{
	t_node	*p;

	p = *a;
	if (*a == NULL)
	{
		*a = new_node(out);
		if (!*a)
			return (0);
	}
	else
	{
		while (p->next)
			p = p->next;
		p->next = new_node(out);
		if (!p->next)
			return (0);
	}
	return (1);
}

/*
** Frees every node of the stack and leaves *head set to NULL.
*/
void	free_stack(t_node **head)
{
	t_node	*p;

	if (!head || !*head)
		return ;
	while (*head)
	{
		p = (*head)->next;
		free(*head);
		*head = p;
	}
	*head = NULL;
}
