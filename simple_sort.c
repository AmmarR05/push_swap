/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amradwan <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 16:14:56 by amradwan          #+#    #+#             */
/*   Updated: 2026/12/08 16:14:58 by amradwan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	find_min_index(t_stack *a)
{
	int	min_index;
	int	i;

	min_index = 0;
	i = 1;
	while (i < a->size)
	{
		if (a->data[i] < a->data[min_index])
			min_index = i;
		i++;
	}
	return (min_index);
}

static void	push_min(t_stack *a, t_stack *b, t_stats *stats)
{
	int	min_index;

	min_index = find_min_index(a);
	if (min_index <= a->size / 2)
	{
		while (min_index > 0)
		{
			ra(a, stats);
			min_index--;
		}
	}
	else
	{
		while (min_index < a->size)
		{
			rra(a, stats);
			min_index++;
		}
	}
	pb(a, b, stats);
}

static void	sort_three(t_stack *a, t_stats *stats)
{
	if (a->size == 3)
	{
		if (a->data[0] > a->data[1] && a->data[0] > a->data[2])
			ra(a, stats);
		else if (a->data[1] > a->data[2])
			rra(a, stats);
	}
	if (a->size >= 2 && a->data[0] > a->data[1])
		sa(a, stats);
}

void	min_max_sort(t_stack *a, t_stack *b, t_stats *stats)
{
	while (a->size > 3)
		push_min(a, b, stats);
	sort_three(a, stats);
	while (b->size > 0)
		pa(a, b, stats);
}
