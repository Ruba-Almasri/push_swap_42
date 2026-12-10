/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rualmasr <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 14:06:07 by rualmasr          #+#    #+#             */
/*   Updated: 2026/12/10 14:06:09 by rualmasr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_chunk_size(int n)
{
	int	size;

	if (n <= 5)
		return (1);
	size = 1;
	while (size * size < n)
		size++;
	return (size);
}

static int	find_in_chunk(t_stack *a, int min, int max)
{
	t_stack	*tmp;
	int		pos;

	tmp = a;
	pos = 0;
	while (tmp)
	{
		if (tmp->index >= min && tmp->index <= max)
			return (pos);
		pos++;
		tmp = tmp->next;
	}
	return (-1);
}

static t_stack	*find_max(t_stack *b)
{
	t_stack	*max;

	max = b;
	while (b)
	{
		if (b->index > max->index)
			max = b;
		b = b->next;
	}
	return (max);
}

static int	get_position(t_stack *stack, t_stack *node)
{
	int	pos;

	pos = 0;
	while (stack && stack != node)
	{
		pos++;
		stack = stack->next;
	}
	return (pos);
}

static void	move_to_top_a(t_stack **a, int pos, t_bench *bench)
{
	int	size;

	size = stack_size(*a);
	if (pos <= size / 2)
	{
		while (pos-- > 0)
			ra(a, bench);
	}
	else
	{
		while (pos++ < size)
			rra(a, bench);
	}
}

static void	move_to_top_b(t_stack **b, int pos, t_bench *bench)
{
	int	size;

	size = stack_size(*b);
	if (pos <= size / 2)
	{
		while (pos-- > 0)
			rb(b, bench);
	}
	else
	{
		while (pos++ < size)
			rrb(b, bench);
	}
}

static void	sort_three(t_stack **a, t_bench *bench)
{
	int	x;
	int	y;
	int	z;

	if (!a || !*a || is_sorted(*a) || stack_size(*a) < 2)
		return ;
	if (stack_size(*a) == 2)
		return (sa(a, bench));
	x = (*a)->index;
	y = (*a)->next->index;
	z = (*a)->next->next->index;
	if (x > y && y < z && x < z)
		sa(a, bench);
	else if (x > y && y > z && (sa(a, bench), 1))
		rra(a, bench);
	else if (x > y && y < z && x > z)
		ra(a, bench);
	else if (x < y && y > z && x < z && (sa(a, bench), 1))
		ra(a, bench);
	else if (x < y && y > z && x > z)
		rra(a, bench);
}

static void	push_chunk(t_stack **a, t_stack **b, int *bounds, t_bench *bench)
{
	int	pos;

	while (1)
	{
		pos = find_in_chunk(*a, bounds[0], bounds[1]);
		if (pos == -1)
			break ;
		move_to_top_a(a, pos, bench);
		pb(a, b, bench);
	}
}

static void	push_back_sorted(t_stack **a, t_stack **b, t_bench *bench)
{
	t_stack	*max;
	int		pos;

	while (*b)
	{
		max = find_max(*b);
		pos = get_position(*b, max);
		move_to_top_b(b, pos, bench);
		pa(a, b, bench);
	}
}

static int	sort_tiny(t_stack **a, t_stack **b, t_bench *bench, int n)
{
	int	bounds[2];

	if (n < 2 || is_sorted(*a))
		return (1);
	if (n == 2)
		return (sa(a, bench), 1);
	if (n == 3)
		return (sort_three(a, bench), 1);
	if (n <= 5)
	{
		bounds[0] = 0;
		bounds[1] = n - 4;
		push_chunk(a, b, bounds, bench);
		sort_three(a, bench);
		push_back_sorted(a, b, bench);
		return (1);
	}
	return (0);
}

void	sort_medium(t_stack **a, t_stack **b, t_bench *bench)
{
	int	n;
	int	chunk_size;
	int	bounds[2];

	if (!a || !*a)
		return ;
	n = stack_size(*a);
	if (sort_tiny(a, b, bench, n))
		return ;
	chunk_size = get_chunk_size(n);
	bounds[0] = 0;
	while (bounds[0] < n)
	{
		bounds[1] = bounds[0] + chunk_size - 1;
		if (bounds[1] >= n)
			bounds[1] = n - 1;
		push_chunk(a, b, bounds, bench);
		bounds[0] = bounds[1] + 1;
	}
	push_back_sorted(a, b, bench);
}
