#include "push_swap.h"

void rra(t_stack **stack_a, t_bench *bench)
{
    t_stack *last;
    t_stack *before_last;

    if (*stack_a == NULL || (*stack_a)->next == NULL)
        return;
    before_last = *stack_a;
    last = *stack_a;
     
    while (before_last->next->next)
        before_last = before_last->next;
    
    last = before_last->next;
    last->next = *stack_a;
    *stack_a = last;
    before_last->next = NULL;
    bench->rra += 1;
}
/*
#include <stdio.h>
int main(){
    t_stack *head;
    t_stack *n1;
    t_stack *n2;
    t_stack *n3;
    t_stack *tmp;

    n1 = malloc(sizeof(t_stack));
    n2 = malloc(sizeof(t_stack));
    n3 = malloc(sizeof(t_stack));

    n1->content = 1;
    n1->next = n2;
    n2->content = 2;
    n2->next = n3;
    n3->content = 3;
    n3->next = NULL;
    rra(&n1);
    tmp = n1;
    while (tmp)
    {
        printf("%d ", tmp->content);
        tmp = tmp->next;
    }
    printf("\n");
    tmp = n1;
    while (tmp)
    {
        head = tmp->next;
        free(tmp);
        tmp = head;
    }
}*/