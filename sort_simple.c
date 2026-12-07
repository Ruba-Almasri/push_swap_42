#include "push_swap.h"
static int min_pos(t_stack *stack)
{
	int min_index;
	int min_pos;
	int position;

	min_index = stack -> index;
	min_pos = 0;
	position = 0;
	while(stack)
	{
		if(stack -> index < min_index)
		{
			min_index=stack->index;
			min_pos = position;
		}
		stack = stack -> next;
		position++;
	}
	return (min_pos);
}
static void	sort_three(t_stack **a, t_bench *bench)
{
	int	top;
	int	mid;
	int	bot;

	if (!a || !*a || !(*a)->next || !(*a)->next || is_sorted(*a))
		return ;
	top = (*a)->index;
	mid = (*a)->next->index;
	bot = (*a)->next->next->index;
	if (top > mid && mid < bot && top < bot)
		sa(a, bench);
	else if (top > mid && mid > bot)
	{
		sa(a, bench);
		rra(a, bench);
	}
	else if (top > mid && mid < bot && top > bot)
		ra(a, bench);
	else if (top < mid && mid > bot && top < bot)
	{
		sa(a, bench);
		ra(a, bench);
	}
	else if (top < mid && mid > bot && top > bot)
		rra(a, bench);
}

static void	min_to_top(t_stack **a, t_bench *bench, int position, int size)
{
	if (position <= size / 2)
	{
		while (position > 0)
		{
			ra(a, bench);
			position--;
		}
	}
	else
	{
		position = size - position;
		while (position > 0)
		{
			rra(a, bench);
			position--;
		}
	}
}

void	sort_simple(t_stack **a, t_stack **b, t_bench *bench)
{
	int size;
	int position;

	if (!a || !b || is_sorted(*a))
		return ;
	size = stack_size(*a);
	if (size == 2)
	{
		if ((*a)->index > (*a)->next->index)
			sa(a, bench);
		return ;
	}
	if (stack_size(*a) > 3 && !is_sorted(*a))
	{
		position = min_pos(*a);
		min_to_top(a, bench, position, stack_size(*a));
		pb(a, b, bench);
	}
	if (!is_sorted(*a))
		sort_three(a, bench);
	while (*b)
		pa(a, b, bench);
}