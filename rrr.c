#include "push_swap.h"

void	rrr(t_stack **stack_a, t_stack **stack_b, t_bench *bench)
{
	rra(stack_a, bench);
	rrb(stack_b, bench);
	bench->rrr += 1;
	write(1, "rrr\n", 4);
}
