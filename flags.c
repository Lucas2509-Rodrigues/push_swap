/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flags.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lurodri2, gvillela                         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 12:00:00 by lurodri2          #+#    #+#             */
/*   Updated: 2026/12/09 13:45:14 by lurodri2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_option(char *s)
{
	return (s[0] == '-' && s[1] == '-');
}

int	put_flags(char *s, t_info *info)
{
	if (ft_strcmp(s, "--bench") == 0)
		info->bench = 1;
	else if (ft_strcmp(s, "--simple") == 0)
		info->strategy = strat_simple;
	else if (ft_strcmp(s, "--medium") == 0)
		info->strategy = strat_medium;
	else if (ft_strcmp(s, "--complex") == 0)
		info->strategy = strat_complex;
	else if (ft_strcmp(s, "--adaptive") == 0)
		info->strategy = strat_adaptive;
	else
		return (0);
	return (1);
}

int	read_args(int ac, char **av, t_info *info)
{
	int	i;

	i = 1;
	while (i < ac)
	{
		if (is_option(av[i]))
		{
			if (!put_flags(av[i], info))
				return (0);
		}
		else
			return (i);
		i++;
	}
	return (i);
}
