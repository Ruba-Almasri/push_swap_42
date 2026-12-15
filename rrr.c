/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rrr.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rawabdal <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 17:41:10 by rawabdal          #+#    #+#             */
/*   Updated: 2026/12/15 17:41:12 by rawabdal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	reverse_rotate(t_stack **stack_a)
{
	t_stack	*last;
	t_stack	*before_last;

	if (*stack_a == NULL || (*stack_a)->next == NULL)
		return ;
	before_last = *stack_a;
	last = *stack_a;
	while (before_last->next->next)
		before_last = before_last->next;
	last = before_last->next;
	last->next = *stack_a;
	*stack_a = last;
	before_last->next = NULL;
}

void	rrr(t_stack **stack_a, t_stack **stack_b, t_bench *bench)
{
	reverse_rotate(stack_a);
	reverse_rotate(stack_b);
	bench->rrr += 1;
	write(1, "rrr\n", 4);
}
