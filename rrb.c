/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rrb.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rawabdal <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 17:41:01 by rawabdal          #+#    #+#             */
/*   Updated: 2026/12/15 17:41:03 by rawabdal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	rrb(t_stack **stack_b, t_bench *bench)
{
	t_stack	*last;
	t_stack	*before_last;

	if (*stack_b == NULL || (*stack_b)->next == NULL)
		return ;
	before_last = *stack_b;
	last = *stack_b;
	while (before_last->next->next)
		before_last = before_last->next;
	last = before_last->next;
	last->next = *stack_b;
	*stack_b = last;
	before_last->next = NULL;
	bench->rrb += 1;
	write(1, "rrb\n", 4);
}
