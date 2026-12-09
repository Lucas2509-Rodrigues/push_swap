/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lurodri2, gvillela                         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 11:47:24 by lurodri2          #+#    #+#             */
/*   Updated: 2026/12/09 14:42:07 by lurodri2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

/* ************************************************************************** */
/*                                  INCLUDES                                  */
/* ************************************************************************** */

# include <unistd.h>
# include <stdlib.h>
# include <limits.h>

/* ************************************************************************** */
/*                               DATA STRUCTURES                              */
/* ************************************************************************** */

/*
** Index of each operation inside t_info.counts.
** COUNTS_ACTIONS is not an operation: it is the number of operations.
*/
typedef enum e_actions
{
	SA,
	SB,
	SS,
	PA,
	PB,
	RA,
	RB,
	RR,
	RRA,
	RRB,
	RRR,
	COUNTS_ACTIONS
}	t_actions;

typedef enum e_choices
{
	strat_simple,
	strat_medium,
	strat_complex,
	strat_adaptive,
}	t_choices;

/*
** One node of a stack: a value and a pointer to the node below it.
** A stack is represented by a pointer to its first (top) node.
*/
typedef struct s_node
{
	int				value;
	int				rank;
	struct s_node	*next;
}	t_node;

/*
** Everything the program works with: both stacks and how many times
** each operation was used.
*/
typedef struct s_info
{
	t_node			*a;
	t_node			*b;
	int				counts[COUNTS_ACTIONS];
	int				total;
	int				bench;
	double			disorder;
	int				adaptive_choice;
	t_choices		strategy;
}	t_info;

/* ************************************************************************** */
/*                     main.c                                                 */
/* ************************************************************************** */

void		init_info(t_info *info);

/* ************************************************************************** */
/*                     parsing.c - PARSING / VALIDATION                       */
/* ************************************************************************** */

int			parse_int(const char *str, int *out);
int			init_stack(t_node **a, char *argv[]);

/* ************************************************************************** */
/*                     flags.c - FLAGS (--bench, --simple, ...)               */
/* ************************************************************************** */

int			is_option(char *s);
int			put_flags(char *s, t_info *info);
int			read_args(int ac, char **av, t_info *info);

/* ************************************************************************** */
/*                     node_utils.c - CREATE / INSERT / REMOVE / FREE         */
/* ************************************************************************** */

t_node		*new_node(int value);
void		push_front(t_node **head, t_node *node);
t_node		*pop_front(t_node **head);
int			append_node(t_node **a, int out);
void		free_stack(t_node **head);

/* ************************************************************************** */
/*                     stack_check.c - CHECKS                                 */
/* ************************************************************************** */

int			is_sorted(t_node *a);
int			has_value(t_node *a, int out);
double		disorder(t_node *a);

/* ************************************************************************** */
/*                     stack_info.c - SIZE / SEARCH                           */
/* ************************************************************************** */

int			stack_size(t_node *head);
t_node		*find_max(t_node *a);
t_node		*find_min(t_node *a);
int			find_index(t_node *a, t_node *min);

/* ************************************************************************** */
/*                     operations.c - RAW OPERATIONS (no output)              */
/* ************************************************************************** */

int			swap(t_node **head);
int			rotate(t_node **head);
int			reverse_rotate(t_node **head);
int			pp(t_node **dst, t_node **src);

/* ************************************************************************** */
/*                     actions_*.c - OPERATIONS (print + count)               */
/* ************************************************************************** */

void		sa(t_info *info);
void		pa(t_info *info);
void		ra(t_info *info);
void		rra(t_info *info);

void		sb(t_info *info);
void		pb(t_info *info);
void		rb(t_info *info);
void		rrb(t_info *info);

void		ss(t_info *info);
void		rr(t_info *info);
void		rrr(t_info *info);

/* ************************************************************************** */
/*                     sort.c - SORTING                                       */
/* ************************************************************************** */

void		solve(t_info *info);
void		sort_three(t_info *info);
void		sort_simple(t_info *info);
void		sort_medium(t_info *info);
void		assign_rank(t_info *info);
void		sort_small(t_info *info);

/* ************************************************************************** */
/*                     sort_complex*.c - COMPLEX STRATEGY (quicksort)         */
/* ************************************************************************** */

void		sort_complex(t_info *info);
void		quicksort_a(t_info *info, int len);
void		quicksort_b(t_info *info, int len);
int			sort_base_a(t_info *info, int len);
int			sort_base_b(t_info *info, int len);

/* ************************************************************************** */
/*                     utils.c - GENERIC HELPERS                              */
/* ************************************************************************** */

void		ft_putstr_fd(const char *s, int fd);
void		ft_putnbr_fd(int n, int fd);
int			ft_strcmp(char *s1, char *s2);
int			ft_sqrt(int n);
void		ft_bzero(void *s, size_t n);

/* ************************************************************************** */
/*                     bench_utils.c - BENCH HELPERS                          */
/* ************************************************************************** */

void		put_percent(int fd, double disorder);
const char	*action_name(int action);
const char	*strategy_name(int strategy);
int			count_total(t_info *info);

/* ************************************************************************** */
/*                     print_bench.c - BENCH OUTPUT (--bench)                 */
/* ************************************************************************** */

void		print_action(int action, int fd);
void		print_disorder(double disorder, int fd);
void		print_actions(int i, int n, int fd, t_info *info);
void		print_bench(double disorder, int fd, t_info *info);
#endif
