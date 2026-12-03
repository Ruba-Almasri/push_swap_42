/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rualmasr <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 16:02:31 by rualmasr          #+#    #+#             */
/*   Updated: 2026/11/29 16:59:46 by rualmasr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static double	count_mistakes(t_stack *node)
{
	t_stack	*cmp;
	double	mistakes;

	mistakes = 0;
	cmp = node -> next;
	while (cmp)
	{
		if (node -> content > cmp -> content)
			mistakes++;
		cmp = cmp -> next;
	}
	return (mistakes);
}

double	calc_disorder(t_stack *stack, t_bench *b)
{
	double	mistakes;
	double	total;
	int		size;

	//b = NULL;
	mistakes = 0;
	total = 0;
	size = stack_size(stack);
	if (size < 2)
		return (0.00);
	total = size * (size - 1) / 2;
	while (stack)
	{
		mistakes += count_mistakes(stack);
		stack = stack -> next;
	}
	b->disorder =  (mistakes / total) * 100;

	return (mistakes / total);
}
