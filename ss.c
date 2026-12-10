#include "push_swap.h"

void	ss(t_stack **stack_a, t_stack **stack_b, t_bench *bench)
{
	sa(stack_a, bench);
	sb(stack_b, bench);
	bench->ss += 1;
	write(1, "ss\n", 3);
}
