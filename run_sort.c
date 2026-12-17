/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_sort.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amradwan <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 16:15:08 by amradwan          #+#    #+#             */
/*   Updated: 2026/12/08 16:15:09 by amradwan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	resolve_strategy(int flag, double disorder, int size)
{
	if (flag != 0)
		return (flag);
	if (size <= 5 || disorder < 0.2)
		return (1);
	else if (disorder < 0.5)
		return (2);
	return (3);
}

static void	execute_sort(t_stack *a, t_stack *b, t_stats *stats,
		int flag)
{
	if (flag == 1)
		min_max_sort(a, b, stats);
	else if (flag == 2)
		medium_sort(a, b, stats);
	else
		complex_sort(a, b, stats);
}

void	run_sort(t_stack *a, t_stack *b, t_stats *stats, char **argv)
{
	int		argc;
	int		flag;
	int		real_flag;
	int		bench;
	double	disorder;

	argc = 0;
	while (argv[argc])
		argc++;
	disorder = compute_disorder(a);
	real_flag = get_strategy(argc, argv);
	bench = get_bench(argc, argv);
	flag = resolve_strategy(real_flag, disorder, a->size);
	if (disorder != 0.0)
		execute_sort(a, b, stats, flag);
	if (bench == 1)
		print_benchmark(disorder, flag, real_flag, stats);
}
