#include "push_swap.h"

void ra(t_stack **stack_a, t_bench *bench)
{
    t_stack *last;
    t_stack *first;

    if (*stack_a == NULL || (*stack_a)->next == NULL)
        return;
    first = *stack_a;
    *stack_a = first->next;
    last = *stack_a;
     
    while (last->next)
        last = last->next;
       
    last->next = first;
    first->next = NULL;
    bench->ra += 1;
}

/*#include <stdio.h>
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
    ra(&n1);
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