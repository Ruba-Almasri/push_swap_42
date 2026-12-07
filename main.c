/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rualmasr <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 16:06:02 by rualmasr          #+#    #+#             */
/*   Updated: 2026/11/29 16:06:03 by rualmasr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	free_split(char **ssplit)
{
	int	i;

	if (!ssplit)
		return ;
	i = 0;
	while (ssplit[i])
	{
		free(ssplit[i]);
		i++;
	}
	free(ssplit);
}

static int	print_error(t_data *data, char **ssplit)
{
	write(2, "Error\n", 6);
	free_split(ssplit);
	free_stack(&data->a);
	free_stack(&data->b);
	return (1);
}

static int	handle_input(char *input, t_stack **stack)
{
	int		num;
	int		err;
	t_stack	*node;

	if (!is_digit(input))
		return (1);
	err = 0;
	num = ft_atoi(input, &err);
	if (err)
		return (1);
	node = new_node(num);
	if (!node)
		return (1);
	add_back(stack, node);
	return (0);
}

static int	handle_arg(char *argv, t_data *data)
{
	char	**ssplit;
	int		j;

	ssplit = ft_split(argv, ' ');
	if (!ssplit || !ssplit[0])
		return (print_error(data, ssplit));
	j = 0;
	while (ssplit[j])
	{
		if (!data->flags_done && is_flag(ssplit[j]))
		{
			if (!check_flags(ssplit[j], data))
				return (print_error(data, ssplit));
		}
		else
		{
			data->flags_done = 1;
			if (handle_input(ssplit[j], &data->a))
				return (print_error(data, ssplit));
		}
		j++;
	}
	free_split(ssplit);
	return (0);
}

int	main(int argc, char **argv)
{
	int		i;
	t_data	data;

	if (argc < 2)
		return (0);
	data_init(&data);
	i = 1;
	while (i < argc)
	{
		if (handle_arg(argv[i], &data))
			return (1);
		i++;
	}
	if (check_duplicate(data.a))
		return (print_error(&data, NULL));
	_index(data.a);
	calc_disorder(data.a, &data.bench);
	if (!is_sorted(data.a))
		choose_algorithm(&data.a, &data.b, data.strategy, &data.bench);
	if (data.is_bench)
		print_bench(&data.bench);
	free_stack(&data.a);
	free_stack(&data.b);
	return (0);
}
