/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdaya <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 16:12:06 by hdaya          #+#    #+#             */
/*   Updated: 2026/12/08 16:19:27 by amradwan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_rank(t_stack *a, t_stack *b, int value)
{
	int	i;
	int	rank;

	i = 0;
	rank = 0;
	while (i < a->size)
	{
		if (a->data[i] < value)
			rank++;
		i++;
	}
	i = 0;
	while (i < b->size)
	{
		if (b->data[i] < value)
			rank++;
		i++;
	}
	return (rank);
}

static int	find_max_pos(t_stack *b)
{
	int	i;
	int	pos;
	int	max;

	i = 1;
	pos = 0;
	max = b->data[0];
	while (i < b->size)
	{
		if (b->data[i] > max)
		{
			max = b->data[i];
			pos = i;
		}
		i++;
	}
	return (pos);
}

static void	push_chunk(t_stack *a, t_stack *b, t_stats *stats,
		int *chunk)
{
	int	checked;
	int	scan_size;
	int	rank;
	int	limit;

	limit = chunk[0] + chunk[1];
	if (limit > a->size + b->size)
		limit = a->size + b->size;
	scan_size = a->size;
	checked = 0;
	while (checked < scan_size)
	{
		rank = get_rank(a, b, a->data[0]);
		if (rank >= chunk[0] && rank < limit)
		{
			pb(a, b, stats);
			if (b->size > 1 && rank < chunk[0] + chunk[1] / 2)
				rb(b, stats);
		}
		else
			ra(a, stats);
		checked++;
	}
}

static void	push_back_sorted(t_stack *a, t_stack *b, t_stats *stats)
{
	int	pos;

	while (b->size > 0)
	{
		pos = find_max_pos(b);
		if (pos <= b->size / 2)
		{
			while (pos > 0)
			{
				rb(b, stats);
				pos--;
			}
		}
		else
		{
			while (pos < b->size)
			{
				rrb(b, stats);
				pos++;
			}
		}
		pa(a, b, stats);
	}
}

void	medium_sort(t_stack *a, t_stack *b, t_stats *stats)
{
	int	chunk_count;
	int	chunk[2];
	int	i;

	if (a->size < 2)
		return ;
	chunk_count = 1;
	while (chunk_count * chunk_count < a->size)
		chunk_count++;
	chunk[1] = (a->size + chunk_count - 1) / chunk_count;
	i = 0;
	while (i < chunk_count)
	{
		chunk[0] = i * chunk[1];
		push_chunk(a, b, stats, chunk);
		i++;
	}
	push_back_sorted(a, b, stats);
}
