/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_flags.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rualmasr <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 16:02:14 by rualmasr          #+#    #+#             */
/*   Updated: 2026/11/29 16:56:50 by rualmasr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	check_str(char *a, char *b)
{
	int	i;

	i = 0;
	if (!a || !b)
		return (0);
	while (a[i] && b[i])
	{
		if (a[i] != b[i])
			return (0);
		i++;
	}
	if (a[i] == '\0' && b[i] == '\0')
		return (1);
	return (0);
}

int	is_flag(char *s)
{
	if (check_str(s, "--bench") || check_str(s, "--simple") || check_str(s,
			"--medium") || check_str(s, "--complex") || check_str(s,
			"--adaptive"))
		return (1);
	return (0);
}

static int	set_strategy(char *s, t_data *data)
{
	if (data->start_set)
		return (0);
	data->start_set = 1;
	if (check_str(s, "--simple"))
	{
		data->strategy = SIMPLE;
		data->bench.strategy = "SIMPLE / O(n^2)";
		return (1);
	}
	if (check_str(s, "--medium"))
	{
		data->strategy = MEDIUM;
		data->bench.strategy = "MEDIUM / O(n√n)";
		return (1);
	}
	if (check_str(s, "--complex"))
	{
		data->strategy = COMPLEX;
		data->bench.strategy = "COMPLEX / O(nlogn)";
		return (1);
	}
	if (check_str(s, "--adaptive"))
		return (data->strategy = ADAPTIVE, 1);
	return (0);
}

int	check_flags(char *s, t_data *data)
{
	if (check_str(s, "--bench"))
	{
		if (data->is_bench)
			return (0);
		data->is_bench = 1;
		return (1);
	}
	return (set_strategy(s, data));
}
