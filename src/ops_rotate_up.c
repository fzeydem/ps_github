#include "push_swap.h"

static void	rotate(t_stack *stack)
{
	t_node	*first;
	t_node	*cur;

	if (!stack || stack->size < 2)
		return ;
	first = stack->top;
	stack->top = first->next;
	cur = stack->top;
	while (cur->next)
		cur = cur->next;
	cur->next = first;
	first->next = NULL;
}

void	op_ra(t_stack *a, int print)
{
	rotate(a);
	if (print)
		write(1, "ra\n", 3);
}

void	op_rb(t_stack *b, int print)
{
	rotate(b);
	if (print)
		write(1, "rb\n", 3);
}

void	op_rr(t_stack *a, t_stack *b)
{
	rotate(a);
	rotate(b);
	write(1, "rr\n", 3);
}
