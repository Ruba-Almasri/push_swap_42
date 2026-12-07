/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   choose_algorithm.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rualmasr <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 16:02:23 by rualmasr          #+#    #+#             */
/*   Updated: 2026/11/29 16:57:28 by rualmasr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	choose_algorithm(t_stack **a, t_stack **b, t_strategy strategy,
		t_bench *bench)
{
	if (!a || !b || is_sorted(*a))
		return ;
	if (strategy == SIMPLE)
		sort_simple(a, b, bench);
	else if (strategy == MEDIUM)
		sort_medium(a, b, bench);
	else if (strategy == COMPLEX)
		sort_complex(a, b, bench);
	else
		sort_adaptive(a, b, bench);
}
