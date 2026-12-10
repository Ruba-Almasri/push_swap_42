#include "push_swap.h"
/*
static void divide(t_stack **a, int size, int start, int mid)
{
	if (size > 2)
	{
		size /= 2;
		//keep splitting recursively
		divide(a, size);
	}
}

static void merge(t_stack **a, t_stack **b)
{
	t_stack *tmp;

	//switch a and b if a is greater
	if ((*a)->content < (*b)->content)
	{
		tmp = *a;
		*a = *b;
		*b = tmp;
	}
	//merge into 1 stack
}

void sort_complex(t_stack **a,t_stack **b)
{
	t_stack *tmp;
	int size;
	int mid;

	if(!*b || !*a )
		return ;
	//merge sort
	//split in half
	size = 0;
	start = 0;
	mid = 0;
	while ((*a)->next)
		size++;
	size /= 2;
	*b = *a;
	while (size--)
		*b = (*b)->next;
	tmp = *b;
	*b = (*b)->next;
	tmp->next = NULL;

	divide(a, size, ((*a)->index), ((*a)->index + (size / 2)));
	divide(b, size, ((*b)->index), ((*b)->index + (size / 2)));

	write(1,"complex\n",8);
}*/
void sort_complex(t_stack **a,t_stack **b,t_bench *bench)
{
	if (!a || !b || !bench)
	return ;
}