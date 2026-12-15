/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rawabdal <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 17:41:46 by rawabdal          #+#    #+#             */
/*   Updated: 2026/12/15 17:48:01 by rawabdal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	run_len(int n, int w, int j)
{
	if (j * w >= n)
		return (0);
	if ((j + 1) * w <= n)
		return (w);
	return (n - j * w);
}

static void	take(t_merge *m, int from_a, int to_a)
{
	if (from_a && to_a)
		ra(m->a, m->bench);
	else if (!from_a && !to_a)
		rb(m->b, m->bench);
	else if (to_a)
	{
		pa(m->a, m->b, m->bench);
		ra(m->a, m->bench);
	}
	else
	{
		pb(m->a, m->b, m->bench);
		rb(m->b, m->bench);
	}
}

static void	merge(t_merge *m, int la, int lb, int to_a)
{
	while (la > 0 || lb > 0)
	{
		if (lb == 0 || (la > 0 && (*m->a)->content < (*m->b)->content))
		{
			take(m, 1, to_a);
			la--;
		}
		else
		{
			take(m, 0, to_a);
			lb--;
		}
	}
}

static int	check(t_stack *a, t_stack *b, t_bench *bench)
{
	int		n;

	n = stack_size(a);
	if (n < 6)
	{
		sort_simple(&a, &b, bench);
		return (0);
	}
	if (n < 2)
		return (0);
	return (n);
}

void	sort_complex(t_stack **a, t_stack **b, t_bench *bench)
{
	t_merge	m;
	int		n;
	int		w;
	int		k;

	n = check(*a, *b, bench);
	m.a = a;
	m.b = b;
	m.bench = bench;
	k = 0;
	while (k++ < n / 2)
		pb(a, b, bench);
	w = 1;
	while (w < n)
	{
		k = 0;
		while (2 * k * w < n)
		{
			merge(&m, run_len(n, w, 2 * k), run_len(n, w, 2 * k + 1),
				k % 2 == 0);
			k++;
		}
		w *= 2;
	}
}
