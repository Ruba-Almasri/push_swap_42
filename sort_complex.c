#include "push_swap.h"

static void set_pointer(t_stack *a, t_stack *t, int num)
{
	int i;

	i = 0;
	*t = *a;
	while (i < num)
	{
		*t = *t->next;
		i++;
	}
}

static void merge(t_stack **a_head, int start, int mid, int end, t_bench *bench)
{
	t_stack *a;
	t_stack *b;
	t_stack *b_head;
	t_stack *tmp;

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
				pa(*a, b, bench);
				tmp->next = b;
			}
			b = b->next;
		}
		a = (a)->next;
	}
}

static void divide(t_stack **a, int start, int end, t_bench *bench)
{
	int mid;

	if (start > end)
		return ;
	mid = ((end - start) / 2) + 1;
	divide(a, start, mid, bench);
	divide(a, mid, end, bench);
	merge(a, start, mid, end, bench);
}

void sort_complex(t_stack **a, t_bench *bench)
{
	int start;
	int end;

	if(!*a)
		return ;
	//merge sort
	//split in half
	start = ((*a)->index);
	end = (stack_size(*a));
}
