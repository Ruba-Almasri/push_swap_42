/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_helper.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rualmasr <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 14:47:18 by rualmasr          #+#    #+#             */
/*   Updated: 2026/12/10 14:47:20 by rualmasr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	find_in_chunk(t_stack *a, int min, int max)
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

t_stack	*find_max(t_stack *b)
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

int	get_position(t_stack *stack, t_stack *node)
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

void	move_to_top_a(t_stack **a, int pos, t_bench *bench)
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

void	move_to_top_b(t_stack **b, int pos, t_bench *bench)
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
