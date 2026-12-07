#include "push_swap.h"

static void	sort_three_a(t_data *data)
{
	t_stack	*a;

	a = &data->a;
	if (a->head->rank > a->head->next->rank)
		ft_sa(data);
	if (a->head->next->rank > a->head->next->next->rank)
	{
		ft_ra(data);
		ft_sa(data);
		ft_rra(data);
	}
	if (a->head->rank > a->head->next->rank)
		ft_sa(data);
}

int	sort_base_a(t_data *data, int len)
{
	if (len > 3)
		return (0);
	if (len == 2)
	{
		if (data->a.head->rank > data->a.head->next->rank)
			ft_sa(data);
	}
	else if (len == 3)
		sort_three_a(data);
	return (1);
}

static void	sort_three_b(t_data *data)
{
	t_stack	*b;

	b = &data->b;
	if (b->head->rank < b->head->next->rank)
		ft_sb(data);
	if (b->head->next->rank < b->head->next->next->rank)
	{
		ft_rb(data);
		ft_sb(data);
		ft_rrb(data);
	}
	if (b->head->rank < b->head->next->rank)
		ft_sb(data);
	ft_pa(data);
	ft_pa(data);
	ft_pa(data);
}

int	sort_base_b(t_data *data, int len)
{
	if (len > 3)
		return (0);
	if (len == 1)
		ft_pa(data);
	else if (len == 2)
	{
		if (data->b.head->rank < data->b.head->next->rank)
			ft_sb(data);
		ft_pa(data);
		ft_pa(data);
	}
	else if (len == 3)
		sort_three_b(data);
	return (1);
}
