/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rualmasr <rualmasr@student.42.fr>          #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-15 14:32:13 by rualmasr          #+#    #+#             */
/*   Updated: 2026-12-15 14:32:13 by rualmasr         ###   ########.fr       */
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
	int	pos;

	pos = 0;
	while (a)
	{
		if (a->index >= min && a->index <= max)
			return (pos);
		a = a->next;
		pos++;
	}
	return (-1);
}

static void	sort_three_medium(t_stack **a, t_bench *bench)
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
	else if (x > y && y > z)
		(sa(a, bench), rra(a, bench));
	else if (x > y && y < z && x > z)
		ra(a, bench);
	else if (x < y && y > z && x < z)
		(sa(a, bench), ra(a, bench));
	else if (x < y && y > z && x > z)
		rra(a, bench);
}

static void	push_all_chunks(t_stack **a, t_stack **b, int n, t_bench *bench)
{
	int	step;
	int	min;
	int	pos;

	step = get_chunk_size(n);
	min = 0;
	while (min < n)
	{
		pos = find_in_chunk(*a, min, min + step - 1);
		if (pos != -1)
		{
			move_top_a(a, pos, bench);
			pb(a, b, bench);
		}
		else
			min += step;
	}
}

void	sort_medium(t_stack **a, t_stack **b, t_bench *bench)
{
	int	n;

	if (!a || !*a || is_sorted(*a))
		return ;
	n = stack_size(*a);
	if (n <= 5)
	{
		while (stack_size(*a) > 3)
		{
			move_top_a(a, find_in_chunk(*a, 0, n - 4), bench);
			pb(a, b, bench);
		}
		sort_three_medium(a, bench);
		push_back_max(a, b, bench);
		return ;
	}
	push_all_chunks(a, b, n, bench);
	push_back_max(a, b, bench);
}
