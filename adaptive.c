/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rualmasr <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 16:01:37 by rualmasr          #+#    #+#             */
/*   Updated: 2026/11/29 16:12:47 by rualmasr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_adaptive(t_stack **a, t_stack **b, t_bench *bench)
{
	double	disorder;

	disorder = calc_disorder(*a, bench);
	if (disorder < 0.2)
	{
		bench->strategy = "ADAPTIVE / O(n^2)";
		sort_simple(a, b, bench);
	}
	else if (disorder < 0.5)
	{
		bench->strategy = "ADAPTIVE / O(n√n)";
		sort_medium(a, b, bench);
	}
	else
	{
		bench->strategy = "ADAPTIVE / O(nlogn)";
		sort_complex(a, b, bench);
	}
}
