/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lurodri2, gvillela                         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 15:01:00 by lurodri2          #+#    #+#             */
/*   Updated: 2026/12/09 14:03:08 by lurodri2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Starts both stacks empty and every operation counter at 0.
*/
void	init_info(t_info *info)
{
	int	i;

	info->a = NULL;
	info->b = NULL;
	info->bench = 0;
	info->strategy = strat_adaptive;
	info->total = 0;
	info->disorder = 0.0;
	info->adaptive_choice = strat_simple;
	i = 0;
	while (i < COUNTS_ACTIONS)
	{
		info->counts[i] = 0;
		i++;
	}
}

int	main(int ac, char **av)
{
	t_info	info;
	int		i;

	init_info(&info);
	i = read_args(ac, av, &info);
	if (i == 0)
	{
		write(2, "Error\n", 6);
		return (1);
	}
	if (i == ac)
		return (0);
	if (!init_stack(&info.a, &av[i]))
	{
		write(2, "Error\n", 6);
		return (1);
	}
	info.disorder = disorder(info.a);
	solve(&info);
	if (info.bench)
		print_bench(info.disorder, 2, &info);
	free_stack(&info.a);
	free_stack(&info.b);
	return (0);
}
