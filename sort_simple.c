/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rualmasr <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 21:31:00 by rualmasr          #+#    #+#             */
/*   Updated: 2026/12/11 12:00:00 by rualmasr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	a_dist(t_stack *a, t_stack *p)
{
	int				i;
	int				pos;
	int				idx;
	unsigned int	best;

	idx = -1;
	if (p)
		idx = p->index;
	i = 0;
	pos = 0;
	best = UINT_MAX;
	while (a)
	{
		if ((unsigned int)(a->index - idx) < best)
		{
			best = (unsigned int)(a->index - idx);
			pos = i;
		}
		a = a->next;
		i++;
	}
	if (pos > i / 2)
		pos -= i;
	return (pos);
}

static int	cost(int ca, int pb, int nb)
{
	int	hi;
	int	lo;

	if (pb > nb / 2)
		pb -= nb;
	hi = 0;
	lo = 0;
	if (ca > hi)
		hi = ca;
	if (pb > hi)
		hi = pb;
	if (ca < lo)
		lo = ca;
	if (pb < lo)
		lo = pb;
	return (hi - lo);
}

static int	best_index(t_stack *a, t_stack *b)
{
	int	i;
	int	bi;
	int	best;
	int	c;
	int	nb;

	nb = stack_size(b);
	i = 0;
	bi = 0;
	best = INT_MAX;
	while (b)
	{
		c = cost(a_dist(a, b), i, nb);
		if (c < best)
		{
			best = c;
			bi = i;
		}
		b = b->next;
		i++;
	}
	return (bi);
}

static void	do_move(t_stack **a, t_stack **b, int bi, t_bench *bench)
{
	t_stack	*p;
	int		ca;
	int		cb;

	p = *b;
	cb = bi;
	if (cb > stack_size(*b) / 2)
		cb -= stack_size(*b);
	while (bi-- > 0)
		p = p->next;
	ca = a_dist(*a, p);
	while (ca > 0 && cb > 0 && ca-- && cb--)
		rr(a, b, bench);
	while (ca < 0 && cb < 0 && ca++ && cb++)
		rrr(a, b, bench);
	while (ca > 0 && ca--)
		ra(a, bench);
	while (ca < 0 && ca++)
		rra(a, bench);
	while (cb > 0 && cb--)
		rb(b, bench);
	while (cb < 0 && cb++)
		rrb(b, bench);
	pa(a, b, bench);
}

void	sort_simple(t_stack **a, t_stack **b, t_bench *bench)
{
	int	n;
	int	x;
	int	y;

	if (!a || !*a || is_sorted(*a))
		return ;
	n = stack_size(*a);
	while (n-- > 3 && !is_sorted(*a))
		pb(a, b, bench);
	if (stack_size(*a) == 3 && !is_sorted(*a))
	{
		x = (*a)->index;
		y = (*a)->next->index;
		if (x > y && x > (*a)->next->next->index)
			ra(a, bench);
		else if (y > x && y > (*a)->next->next->index)
			rra(a, bench);
		if (!is_sorted(*a))
			sa(a, bench);
	}
	while (*b)
		do_move(a, b, best_index(*a, *b), bench);
	do_move(a, b, 0, bench);
}