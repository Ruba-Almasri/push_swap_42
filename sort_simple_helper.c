/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple_helper.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rualmasr <rualmasr@student.42.fr>          #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-15 14:32:05 by rualmasr          #+#    #+#             */
/*   Updated: 2026-12-15 14:32:05 by rualmasr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	count_rotations_to_top(int pos, int size)
{
	if (pos <= size / 2)
		return (pos);
	return (size - pos);
}

int	find_smallest_pos(t_stack *stack)
{
	int	i;
	int	min_pos;
	int	min_idx;

	i = 0;
	min_pos = 0;
	min_idx = INT_MAX;
	while (stack)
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

int	find_target_pos_in_a(t_stack *a, int target_idx)
{
	t_stack	*head;
	int		i;
	int		pos;
	int		best_above;

	head = a;
	i = 0;
	pos = -1;
	best_above = INT_MAX;
	while (a)
	{
		if (a->index > target_idx && a->index < best_above)
		{
			best_above = a->index;
			pos = i;
		}
		a = a->next;
		i++;
	}
	if (pos == -1)
		return (find_smallest_pos(head));
	return (pos);
}

static void	do_rot_step(t_stack **stack, char name, int rev, t_bench *bench)
{
	if (name == 'a' && !rev)
		ra(stack, bench);
	else if (name == 'a' && rev)
		rra(stack, bench);
	else if (name == 'b' && !rev)
		rb(stack, bench);
	else
		rrb(stack, bench);
}

void	move_cheapest_node_to_a(t_stack **a, t_stack **b, int b_pos,
		t_bench *bench)
{
	t_stack	*node;
	int		i;
	int		target_pos;
	int		steps;

	node = *b;
	i = 0;
	while (i < b_pos && node)
	{
		node = node->next;
		i++;
	}
	target_pos = find_target_pos_in_a(*a, node->index);
	steps = count_rotations_to_top(target_pos, stack_size(*a));
	while (steps-- > 0)
		do_rot_step(a, 'a', target_pos > stack_size(*a) / 2, bench);
	steps = count_rotations_to_top(b_pos, stack_size(*b));
	while (steps-- > 0)
		do_rot_step(b, 'b', b_pos > stack_size(*b) / 2, bench);
	pa(a, b, bench);
}
