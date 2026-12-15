/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium_helper.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rualmasr <rualmasr@student.42.fr>          #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-15 14:32:21 by rualmasr          #+#    #+#             */
/*   Updated: 2026-12-15 14:32:21 by rualmasr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	find_max_pos(t_stack *b)
{
	int	pos;
	int	best_pos;
	int	max_idx;

	pos = 0;
	best_pos = 0;
	max_idx = -1;
	while (b)
	{
		if (b->index > max_idx)
		{
			max_idx = b->index;
			best_pos = pos;
		}
		b = b->next;
		pos++;
	}
	return (best_pos);
}

void	move_top_a(t_stack **a, int pos, t_bench *bench)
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

static void	move_top_b(t_stack **b, int pos, t_bench *bench)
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

void	push_back_max(t_stack **a, t_stack **b, t_bench *bench)
{
	int	pos;

	while (*b)
	{
		pos = find_max_pos(*b);
		move_top_b(b, pos, bench);
		pa(a, b, bench);
	}
}
