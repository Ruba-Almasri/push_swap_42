#include "push_swap.h"

void	rr(t_stack **stack_a, t_stack **stack_b, t_bench *bench)
{
	ra(stack_a, bench);
	rb(stack_b, bench);
	bench->rr += 1;
	write(1, "rr\n", 3);
}