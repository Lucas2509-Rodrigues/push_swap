#include "push_swap.h"

void	quicksort_b(t_data *data, int len)
{
	int	pivot;
	int	pushed;
	int	orig_len;

	if (sort_base_b(data, len))
		return ;
	pivot = get_pivot_rank(&data->b, len);
	pushed = 0;
	orig_len = len;
	while (len-- > 0)
	{
		if (data->b.head->rank > pivot)
		{
			ft_pa(data);
			pushed++;
		}
		else
			ft_rb(data);
	}
	rewind_back(data, orig_len - pushed, 'b');
	quicksort_a(data, pushed);
	quicksort_b(data, orig_len - pushed);
}

void	quicksort_a(t_data *data, int len)
{
	int	pivot;
	int	pushed;
	int	orig_len;

	if (sort_base_a(data, len))
		return ;
	pivot = get_pivot_rank(&data->a, len);
	pushed = 0;
	orig_len = len;
	while (len-- > 0)
	{
		if (data->a.head->rank <= pivot)
		{
			ft_pb(data);
			pushed++;
		}
		else
			ft_ra(data);
	}
	rewind_back(data, orig_len - pushed, 'a');
	quicksort_a(data, orig_len - pushed);
	quicksort_b(data, pushed);
}

static int	get_pivot_rank(t_stack *stack, int len)
{
	int		max;
	int		min;
	t_node	*curr;

	curr = stack->head;
	if (!curr)
		return (0);
	max = stack->head->rank;
	min = stack->head->rank;
	while (curr != NULL && len > 0)
	{
		if (curr->rank > max)
			max = curr->rank;
		else if (curr->rank < min)
			min = curr->rank;
		curr = curr->next;
		len--;
	}
	return ((min + max) / 2);
}

static void	rewind_back(t_data *data, int count, char stack_name)
{
	if ((stack_name == 'a' && count == data->a.size) ||
			(stack_name == 'b' && count == data->b.size))
		return ;
	while (count > 0)
	{
		if (stack_name == 'a')
			ft_rra(data);
		else
			ft_rrb(data);
		count--;
	}
}

void	ft_sort_complex(t_data *data)
{
	assign_rank(data);
	quicksort_a(data, data->a.size);
}
