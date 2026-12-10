/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rualmasr <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 14:06:00 by rualmasr          #+#    #+#             */
/*   Updated: 2026/12/10 14:06:02 by rualmasr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	find_min_position(t_stack *stack, int size)
{
	int	min_idx;
	int	min_pos;
	int	i;

	min_idx = stack->index;
	min_pos = 0;
	i = 0;
	while (i < size && stack)
	{
		if (stack->index < min_idx)
		{
			min_idx = stack->index;
			min_pos = i;
		}
		stack = stack->next;
		i++;
	}
	return (min_pos);
}

static void	move_to_top_a(t_stack **a, int pos, int size, t_bench *bench)
{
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

static void	sort_three(t_stack **a, t_bench *bench)
{
	int	x;
	int	y;
	int	z;

	if (is_sorted(*a) || stack_size(*a) < 2)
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

static void	selection_sort(t_stack **a, t_stack **b, int size, t_bench *bench)
{
	while (size > 3 && !is_sorted(*a))
	{
		move_to_top_a(a, find_min_position(*a, size), size, bench);
		if (is_sorted(*a))
			break ;
		pb(a, b, bench);
		size--;
	}
	sort_three(a, bench);
	while (*b)
		pa(a, b, bench);
}

void	sort_simple(t_stack **a, t_stack **b, t_bench *bench)
{
	int	size;

	if (!a || !*a || is_sorted(*a))
		return ;
	size = stack_size(*a);
	if (size == 2)
	{
		sa(a, bench);
		return ;
	}
	selection_sort(a, b, size, bench);
}
