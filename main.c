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

void free_split(char **ssplit)
{
	int i;
	if (!ssplit)
	return ;
i = 0;
while(ssplit[i])
{
	free(ssplit[i]);
	i++;
}
free(ssplit);
}
static int print_error(t_stack **stack,char **ssplit)
{
	write(2,"Error\n",6);
	free_split(ssplit);
	free_stack(stack);
	return(1);
}
static int handle_input(char *input,t_stack **stack)
{
	int num;
	int err;
	t_stack *node;

	if(!is_digit(input))
		return(1);
	err=0;
	num=ft_atoi(input,&err);
	if(err)
		return(1);
	node = new_node(num);
	if(!node)
		return(1);
	add_back(stack,node);
	return(0);
}
static int handle_arg(char *argv,t_stack **stack,t_strategy *strategy, int *b, t_bench *bench)
{
	char **ssplit;
	int j;

	ssplit=ft_split(argv,' ');
	if(!ssplit)
	return(print_error(stack,NULL));
	if(!ssplit[0])
	{
		free_split(ssplit);
		return(print_error(stack,NULL));	
	}
	j = 0;
	while(ssplit[j])
	{
		if(!check_flags(ssplit[j],strategy,b, bench))
		{
			if(handle_input(ssplit[j],stack))
				return(print_error(stack,ssplit));
		}
		j++;
	}
	free_split(ssplit);
	return(0);
}
// main code
int main(int argc,char **argv)
{
	int i;
	t_stack *stack;
	t_stack *stack_b;
	t_strategy strategy;
	int b;
	double disorder;
	t_stack *tmp;
	t_bench bench;

	if(argc <2)
		return(0);

	i = 1;
	stack = NULL;
	strategy = ADAPTIVE;
	b = 0;
	stack_b = NULL;
	bench_init(&bench);
	while(i<argc)
	{
		if(handle_arg(argv[i], &stack, &strategy, &b, &bench))
			return(1);
		i++;
	}
	if(check_duplicate(stack))
		return(print_error(&stack,NULL));
	_index(stack);
	disorder = calc_disorder(stack, &bench);
	printf("%.2f\n",disorder);
	if(!is_sorted(stack))
		choose_algorithm(&stack,&stack_b,strategy, &bench);
    tmp = stack;
    while (tmp)
    {
        printf("%d -> %d\n", tmp->index ,tmp->content);
        tmp = tmp->next;
    }
	if(b)
	{
		printf("[bench] disorder: %.2f%%\n", bench.disorder);
		printf("[bench] strategy: %s\n", bench.strategy);
		bench.total_ops = bench.sa + bench.sb + bench.ss + bench.pa + bench.pb + bench.ra + bench.rb + bench.rr + bench.rra + bench.rrb + bench.rrr;
		printf("[bench] total_ops: %d\n", bench.total_ops);
		printf("[bench] sa: %d sb: %d ss: %d pa: %d pb: %d\n", bench.sa, bench.sb, bench.ss, bench.pa, bench.pb);
		printf("[bench] ra: %d rb: %d rr: %d rra: %d rrb: %d rrr: %d", bench.ra, bench.rb, bench.rr, bench.rra, bench.rrb, bench.rrr);
	}
	free_stack(&stack);
	free_stack(&stack_b);
	return(0);
}
