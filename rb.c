#include "push_swap.h"

void rb(t_stack **stack_b, t_bench *bench)
{
    t_stack *last;
    t_stack *first;

    if (*stack_b == NULL || (*stack_b)->next == NULL)
        return;
    first = *stack_b;
    *stack_b = first->next;
    last = *stack_b;
    while (last->next)
        last = last->next;
    last->next = first;
    first->next = NULL;
    bench->rb += 1;
}