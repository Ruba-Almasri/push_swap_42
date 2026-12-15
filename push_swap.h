/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rualmasr <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 14:06:30 by rualmasr          #+#    #+#             */
/*   Updated: 2026/12/10 14:06:31 by rualmasr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <limits.h>
# include <stdlib.h>
# include <unistd.h>
# include <stdio.h>

typedef struct s_stack
{
	int				content;
	int				index;
	struct s_stack	*next;
}					t_stack;
typedef enum s_strategy
{
	ADAPTIVE,
	SIMPLE,
	MEDIUM,
	COMPLEX
}					t_strategy;
typedef struct bench
{
	double			disorder;
	char			*strategy;
	int				total_ops;
	int				sa;
	int				sb;
	int				ss;
	int				pa;
	int				pb;
	int				ra;
	int				rb;
	int				rr;
	int				rra;
	int				rrb;
	int				rrr;
}					t_bench;
typedef struct s_merge
{
	t_stack			**a;
	t_stack			**b;
	t_bench			*bench;
}					t_merge;
typedef struct s_data
{
	t_stack			*a;
	t_stack			*b;
	t_strategy		strategy;
	int				is_bench;
	int				start_set;
	int				flags_done;
	t_bench			bench;
}					t_data;
// part 1
void				add_back(t_stack **stack, t_stack *node);
void				free_stack(t_stack **stack);
int					stack_size(t_stack *stack);
t_stack				*new_node(int content);
// part 2
int					ft_atoi(char *s, int *err);
int					is_digit(char *s);
int					check_duplicate(t_stack *stack);
// part 3(edge case)
char				**ft_split(char const *s, char c);
void				*ft_memcpy(void *dest, const void *src, size_t n);
size_t				ft_strlen(const char *s);
char				*ft_substr(char const *s, unsigned int start, size_t len);
void				free_split(char **ssplit);
// part 4(check_flags+index+check sort)
int					is_flag(char *s);
int					check_flags(char *s, t_data *data);
void				_index(t_stack *stack);
int					is_sorted(t_stack *stack);
// choose algorithm
void				choose_algorithm(t_stack **a, t_stack **b,
						t_strategy strategy, t_bench *bench);
double				calc_disorder(t_stack *stack, t_bench *bench);
// algorithm
void				sort_adaptive(t_stack **a, t_stack **b, t_bench *bench);
void				sort_simple(t_stack **a, t_stack **b, t_bench *bench);
void				sort_medium(t_stack **a, t_stack **b, t_bench *bench);
void				sort_complex(t_stack **a, t_stack **b, t_bench *bench);
// operations
void				pa(t_stack **stack_a, t_stack **stack_b, t_bench *bench);
void				pb(t_stack **stack_a, t_stack **stack_b, t_bench *bench);
void				ra(t_stack **stack_a, t_bench *bench);
void				rb(t_stack **stack_b, t_bench *bench);
void				rr(t_stack **stack_a, t_stack **stack_b, t_bench *bench);
void				rra(t_stack **stack_a, t_bench *bench);
void				rrb(t_stack **stack_b, t_bench *bench);
void				rrr(t_stack **stack_a, t_stack **stack_b, t_bench *bench);
void				sa(t_stack **stack_a, t_bench *bench);
void				sb(t_stack **stack_b, t_bench *bench);
void				ss(t_stack **stack_a, t_stack **stack_b, t_bench *bench);
// bench
void				bench_init(t_bench *bench);
void				data_init(t_data *data);
void				print_bench(t_bench *bench);
//simple helper
int					count_rotations_to_top(int pos, int size);
int					find_smallest_pos(t_stack *stack);
int					find_target_pos_in_a(t_stack *a, int target_idx);
void				move_cheapest_node_to_a(t_stack **a, t_stack **b,
						int b_pos, t_bench *bench);
//medium helper

void				move_top_a(t_stack **a, int pos, t_bench *bench);
void				push_back_max(t_stack **a, t_stack **b, t_bench *bench);

#endif