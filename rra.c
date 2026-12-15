#include "push_swap.h"

void	rra(t_stack **stack_a, t_bench *bench)
{
	t_stack	*last;
	t_stack	*before_last;

	if (*stack_a == NULL || (*stack_a)->next == NULL)
		return ;
	before_last = *stack_a;
	last = *stack_a;
	while (before_last->next->next)
		before_last = before_last->next;
	last = before_last->next;
	last->next = *stack_a;
	*stack_a = last;
	before_last->next = NULL;
	bench->rra += 1;
	write(1, "rra\n", 4);
}
