/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_bench.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rawabdal <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 17:40:03 by rawabdal          #+#    #+#             */
/*   Updated: 2026/12/15 17:40:06 by rawabdal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	print_str(char *s)
{
	if (!s)
		return ;
	write(2, s, ft_strlen(s));
}

static void	putnbr(int n)
{
	char	c;

	if (n >= 10)
		putnbr(n / 10);
	c = (n % 10) + '0';
	write(2, &c, 1);
}

static void	putdisorder(double d)
{
	int	integer;
	int	decimal;

	integer = (int)d;
	decimal = (int)((d - integer) * 100 + 0.5);
	if (decimal >= 100)
	{
		integer++;
		decimal = 0;
	}
	putnbr(integer);
	write(2, ".", 1);
	if (decimal < 10)
		write(2, "0", 1);
	putnbr(decimal);
	write(2, "%\n", 2);
}

static void	print_ops(t_bench *b)
{
	print_str("[bench] sa: ");
	putnbr(b->sa);
	print_str(" sb: ");
	putnbr(b->sb);
	print_str(" ss: ");
	putnbr(b->ss);
	print_str(" pa: ");
	putnbr(b->pa);
	print_str(" pb: ");
	putnbr(b->pb);
	print_str("\n[bench] ra: ");
	putnbr(b->ra);
	print_str(" rb: ");
	putnbr(b->rb);
	print_str(" rr: ");
	putnbr(b->rr);
	print_str(" rra: ");
	putnbr(b->rra);
	print_str(" rrb: ");
	putnbr(b->rrb);
	print_str(" rrr: ");
	putnbr(b->rrr);
	write(2, "\n", 1);
}

void	print_bench(t_bench *b)
{
	b->total_ops = b->sa + b->sb + b->ss + b->pa + b->pb + b->ra + b->rb + b->rr
		+ b->rra + b->rrb + b->rrr;
	print_str("[bench] disorder: ");
	putdisorder(b->disorder);
	print_str("[bench] strategy: ");
	print_str(b->strategy);
	write(2, "\n", 1);
	print_str("[bench] total_ops: ");
	putnbr(b->total_ops);
	write(2, "\n", 1);
	print_ops(b);
}
