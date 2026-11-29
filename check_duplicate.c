/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_duplicate.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rualmasr <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 16:02:01 by rualmasr          #+#    #+#             */
/*   Updated: 2026/11/29 16:52:34 by rualmasr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	check_duplicate(t_stack *stack)
{
	t_stack	*test;

	while (stack)
	{
		test = stack -> next;
		while (test)
		{
			if (test -> content == stack -> content)
				return (1);
			test = test -> next;
		}
		stack = stack -> next;
	}
	return (0);
}
