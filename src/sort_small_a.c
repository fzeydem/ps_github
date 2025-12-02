#include "push_swap.h"

static void	sort_two_a(t_stack *a)
{
	if (a->top->index > a->top->next->index)
		op_sa(a, 1);
}

static void	sort_three_a(t_stack *a)
{
	int	first;
	int	second;
	int	third;

	first = a->top->index;
	second = a->top->next->index;
	third = a->top->next->next->index;
	if (first > second && second < third && first < third)
		op_sa(a, 1);
	else if (first > second && second > third)
	{
		op_sa(a, 1);
		op_rra(a, 1);
	}
	else if (first > second && second < third && first > third)
		op_ra(a, 1);
	else if (first < second && second > third && first < third)
	{
		op_sa(a, 1);
		op_ra(a, 1);
	}
	else if (first < second && second > third && first > third)
		op_rra(a, 1);
}

void	sort_small_a(t_stack *a, int len)
{
	if (len < 2)
		return ;
	if (len == 2)
		return (sort_two_a(a));
	sort_three_a(a);
}
