/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lurodri2, gvillela                         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 15:01:00 by lurodri2          #+#    #+#             */
/*   Updated: 2026/11/30 09:59:30 by lurodri2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** If `c` is '+' or '-', skips it (advances *i) and returns the sign.
** Returns 1 when there is no sign.
*/
static int	aux_sign(char c, int *i)
{
	int	sign;

	sign = 1;
	if (c == '-' || c == '+')
	{
		if (c == '-')
			sign = -sign;
		(*i)++;
	}
	return (sign);
}

/*
** Converts `str` to an int and stores it in *out.
** Returns 0 if `str` is not a valid integer or does not fit in an int.
*/
int	parse_int(const char *str, int *out)
{
	int		sign;
	int		i;
	long	result;

	if (!str)
		return (0);
	i = 0;
	result = 0;
	sign = aux_sign(str[i], &i);
	if (!(str[i] >= '0' && str[i] <= '9'))
		return (0);
	while (str[i] >= '0' && str[i] <= '9')
	{
		result = (result * 10) + str[i] - '0';
		if (result > 2147483647 && sign == 1)
			return (0);
		if (result > 2147483648 && sign == -1)
			return (0);
		i++;
	}
	if (str[i] != '\0')
		return (0);
	*out = (int)(result * sign);
	return (1);
}

/*
** Reads each argument (argv[0] is the program name, so it starts at 1),
** validates it, rejects duplicates and appends it to stack `a`.
** Returns 1 on success. On any error it frees the stack and returns 0.
*/
int	init_stack(t_node **a, char *argv[])
{
	int	i;
	int	out;

	i = 0;
	while (argv[i])
	{
		if (!parse_int(argv[i], &out) || has_value(*a, out)
			|| !append_node(a, out))
		{
			free_stack(a);
			return (0);
		}
		i++;
	}
	return (1);
}
