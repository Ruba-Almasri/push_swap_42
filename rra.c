#include "push_swap.h"

void rra(t_stack **stack_a)
{
    t_stack *last;
    t_stack *before_last;

    if (*stack_a == NULL || (*stack_a)->next == NULL)
        return;

    before_last = *stack_a;
    
    last = *stack_a;
    *stack_a = before_last->next;
     
    while (last->next->next)
        last = last->next;
       
    last->next = before_last;
    before_last->next = NULL;
}