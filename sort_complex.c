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

static void merge(t_stack **a_head, int start, int mid, t_bench *bench)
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
				tmp = a;
				while (tmp->next != b)
					tmp = tmp->next;
				pa(&a, &b, bench);
				tmp->next = b;
			}
		}
		a = (a)->next;
	}
}

static void divide(t_stack **a, int start, int size, t_bench *bench)
{
	int mid;

	if (start >= size)
		return ;
	mid = ((size - start) / 2) + start;
	printf("firststart: %d mid: %d size: %d\n", start, mid, size);
	divide(a, start, mid, bench);
	printf("start: %d mid: %d size: %d\n", start, mid, size);
	divide(a, mid + 1, size, bench);
	printf("mid: %d size: %d start: %d\n", mid, size, start);
	merge(a, start, mid + 1, bench);
}

void sort_complex(t_stack **a, t_bench *bench)
{
	int start;
	int size;

	if(!*a)
		return ;
	//merge sort
	//split in half
	start = ((*a)->index);
	size = (stack_size(*a) - 1);

	divide(a, start, size, bench);

	write(1,"complex\n",8);
}
/*
void sort_complex(t_stack **a, t_bench *bench)
{
	t_stack *tmp = *a;
	bench->pa += 0;

	tmp = tmp->next;
	write(1,"complex\n",8);
}
	*/