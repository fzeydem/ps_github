#include "push_swap.h"

static void	swap(t_stack *stack)
{
	t_node	*first;
	t_node	*second;

	if (!stack || stack->size < 2)
		return ;
	first = stack->top;
	second = stack->top->next;
	first->next = second->next;
	second->next = first;
	stack->top = second;
}

void	op_sa(t_stack *a, int print)
{
	swap(a);
	if (print)
		write(1, "sa\n", 3);
}

void	op_sb(t_stack *b, int print)
{
	swap(b);
	if (print)
		write(1, "sb\n", 3);
}

void	op_ss(t_stack *a, t_stack *b)
{
	swap(a);
	swap(b);
	write(1, "ss\n", 3);
}
