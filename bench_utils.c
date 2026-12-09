/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lurodri2, gvillela                         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 12:00:00 by lurodri2          #+#    #+#             */
/*   Updated: 2026/12/02 12:00:00 by lurodri2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	put_percent(int fd, double disorder)
{
	int		part1;
	int		part2;
	double	scaled;

	scaled = (disorder * 10000) + 0.5;
	part1 = (int)(scaled) / 100;
	ft_putnbr_fd(part1, fd);
	write(fd, ".", 1);
	part2 = (int)(scaled) % 100;
	if (part2 < 10)
		write(fd, "0", 1);
	ft_putnbr_fd(part2, fd);
	write(fd, "%", 1);
}

const char	*action_name(int action)
{
	static const char	*actions[] = {"sa", "sb", "ss", "pa", "pb",
		"ra", "rb", "rr", "rra", "rrb", "rrr"};

	if (action < 0 || action >= COUNTS_ACTIONS)
		return ("unknown");
	return (actions[action]);
}

const char	*strategy_name(int strategy)
{
	static const char	*strat[] = {"Simple / O(n²)", "Medium / O(n√n)",
		"Complex / O(n log n)", "Adaptive"};

	if (strategy < 0 || strategy >= 4)
		return ("unknown");
	return (strat[strategy]);
}

int	count_total(t_info *info)
{
	int	i;
	int	total;

	i = 0;
	total = 0;
	while (i < COUNTS_ACTIONS)
	{
		total += info->counts[i];
		i++;
	}
	return (total);
}
