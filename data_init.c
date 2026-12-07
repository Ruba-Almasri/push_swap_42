#include "push_swap.h"

void	data_init(t_data *data)
{
	data->a = NULL;
	data->b = NULL;
	data->strategy = ADAPTIVE;
	data->is_bench = 0;
	data->start_set = 0;
	data->flags_done = 0;
	bench_init(&data->bench);
}
