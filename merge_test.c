#include "push_swap.h"

void merge(t_stack **a_head, int start, int mid, t_bench *bench)
{
	t_stack *a;
	t_stack *b;
	t_stack *b_head;
	t_stack *tmp;

	a = *a_head;
	b = *a_head;
	set_pointer(*a_head, a, start);
	set_pointer(*a_head, b, mid);
	b_head = b;
	while (a != b_head)
	{
		while (b)
		{
			if ((a)->content > b->content)
			{
				tmp = b_head;
				while (tmp->next != b)
					tmp = tmp->next;
				pa(&a, &b, bench);
				tmp->next = b;
			}
			b = b->next;
		}
		a = (a)->next;
	}
}

int main(){
    
}