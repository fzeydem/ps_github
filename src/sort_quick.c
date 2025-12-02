#include "push_swap.h"

static void	push_chunks(t_stack *a, t_stack *b, int chunk)
{
	int	target;

	target = chunk;
	while (a->size > 0)
	{
		if (a->top->index <= target)
		{
			op_pb(a, b);
			if (b->top->index < target - (chunk / 2))
				op_rb(b, 1);
			if (b->size == target)
				target += chunk;
		}
		else
			op_ra(a, 1);
	}
}

static void	push_max_to_a(t_stack *a, t_stack *b)
{
	t_node	*cur;
	int		pos;
	int		max_idx;
	int		len;
	int		steps;
	int		up;

	cur = b->top;
	max_idx = cur->index;
	pos = len = 0;
	while (cur)
		{
			if (cur->index > max_idx)
				max_idx = cur->index, pos = len;
			cur = cur->next;
			len++;
		}
	up = (pos <= len / 2);
	steps = up ? pos : len - pos;
	while (steps-- > 0)
		up ? op_rb(b, 1) : op_rrb(b, 1);
	op_pa(a, b);
}

static void	pull_back(t_stack *a, t_stack *b)
{
	while (b->size > 0)
		push_max_to_a(a, b);
}

static void	sort_five(t_stack *a, t_stack *b)
{
	t_node	*cur;
	int		pos, min_pos, min_idx, steps;
	while (a->size > 3)
	{
		cur = a->top;
		min_idx = cur->index;
		min_pos = pos = 0;
		while (cur)
		{
			if (cur->index < min_idx)
				min_idx = cur->index, min_pos = pos;
			cur = cur->next;
			pos++;
		}
		steps = (min_pos <= a->size / 2) ? min_pos : a->size - min_pos;
		while (steps--)
			(min_pos <= a->size / 2) ? op_ra(a, 1) : op_rra(a, 1);
		op_pb(a, b);
	}
	sort_small_a(a, a->size);
	if (b->size)
		sort_small_b(a, b, b->size);
}

void	sort_stack(t_stack *a, t_stack *b)
{
	int	chunk;

	if (is_sorted(a) || a->size == 0)
		return ;
	if (a->size <= 3)
		return (sort_small_a(a, a->size));
	if (a->size <= 5)
		return (sort_five(a, b));
	chunk = (a->size <= 100) ? 15 : 30;
	push_chunks(a, b, chunk);
	pull_back(a, b);
}
