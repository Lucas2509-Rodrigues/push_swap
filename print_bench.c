/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_bench.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lurodri2, gvillela                         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 11:14:15 by lurodri2          #+#    #+#             */
/*   Updated: 2026/12/09 13:44:57 by lurodri2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	print_action(int action, int fd)
{
	ft_putstr_fd(action_name(action), fd);
}

void	print_disorder(double disorder, int fd)
{
	put_percent(fd, disorder);
	write(fd, "\n", 1);
}

void	print_actions(int i, int n, int fd, t_info *info)
{
	while (i < n)
	{
		print_action(i, fd);
		write(fd, ":  ", 3);
		ft_putnbr_fd(info->counts[i], fd);
		write(fd, "  ", 2);
		i++;
	}
}

static void	print_strategy(int fd, t_info *info)
{
	static const char	*op[] = {"/ O(n²)", "/ O(n√n)", "/ O(n log n)"};

	write(fd, "[bench] ", 8);
	write(fd, "strategy:  ", 11);
	ft_putstr_fd(strategy_name(info->strategy), fd);
	if (info->strategy == strat_adaptive)
	{
		write(fd, "  ", 2);
		ft_putstr_fd(op[info->adaptive_choice], fd);
	}
	write(fd, "\n", 1);
}

void	print_bench(double disorder, int fd, t_info *info)
{
	write(fd, "[bench] ", 8);
	write(fd, "disorder:  ", 11);
	print_disorder(disorder, fd);
	print_strategy(fd, info);
	write(fd, "[bench] ", 8);
	write(fd, "total_ops:  ", 12);
	ft_putnbr_fd(count_total(info), fd);
	write(fd, "\n", 1);
	write(fd, "[bench] ", 8);
	print_actions(0, 5, fd, info);
	write(fd, "\n", 1);
	write(fd, "[bench] ", 8);
	print_actions(5, 11, fd, info);
	write(fd, "\n", 1);
}
