#include "push_swap.h"

void rrb(t_stack **stack_b, t_bench *bench)
{
    t_stack *last;
    t_stack *before_last;

    if (*stack_b == NULL || (*stack_b)->next == NULL)
        return;
    before_last = *stack_b;
    last = *stack_b;
     
    while (before_last->next->next)
        before_last = before_last->next;
    
    last = before_last->next;
    last->next = *stack_b;
    *stack_b = last;
    before_last->next = NULL;
    bench->rrb += 1;
}