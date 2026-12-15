/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rualmasr <rualmasr@student.42.fr>          #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-15 14:31:51 by rualmasr          #+#    #+#             */
/*   Updated: 2026-12-15 14:31:51 by rualmasr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sort_three_in_a(t_stack **a, t_bench *bench)
{
	int	first;
	int	second;
	int	third;

	if (stack_size(*a) < 2 || is_sorted(*a))
		return ;
	if (stack_size(*a) == 2)
	{
		sa(a, bench);
		return ;
	}
	first = (*a)->index;
	second = (*a)->next->index;
	third = (*a)->next->next->index;
	if (first > second && first > third)
		ra(a, bench);
	else if (second > first && second > third)
		rra(a, bench);
	if (!is_sorted(*a))
		sa(a, bench);
}

static int	get_cheapest_index_in_b(t_stack *a, t_stack *b)
{
	int	i;
	int	best_idx;
	int	min_cost;
	int	cost;

	i = 0;
	best_idx = 0;
	min_cost = INT_MAX;
	while (b)
	{
		cost = count_rotations_to_top(find_target_pos_in_a(a, b->index),
				stack_size(a)) + count_rotations_to_top(i, stack_size(b));
		if (cost < min_cost)
		{
			min_cost = cost;
			best_idx = i;
		}
		b = b->next;
		i++;
	}
	return (best_idx);
}

static void	bring_smallest_to_top_a(t_stack **a, t_bench *bench)
{
	int	min_pos;
	int	size;

	min_pos = find_smallest_pos(*a);
	size = stack_size(*a);
	if (min_pos <= size / 2)
	{
		while (min_pos-- > 0)
			ra(a, bench);
	}
	else
	{
		while (min_pos++ < size)
			rra(a, bench);
	}
}

void	sort_simple(t_stack **a, t_stack **b, t_bench *bench)
{
	int	n;

	if (!a || !*a || is_sorted(*a))
		return ;
	n = stack_size(*a);
	while (n-- > 3 && !is_sorted(*a))
		pb(a, b, bench);
	if (stack_size(*a) == 3 && !is_sorted(*a))
		sort_three_in_a(a, bench);
	while (*b)
		move_cheapest_node_to_a(a, b, get_cheapest_index_in_b(*a, *b), bench);
	bring_smallest_to_top_a(a, bench);
}
