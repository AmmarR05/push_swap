/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdaya <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 16:11:44 by hdaya          #+#    #+#             */
/*   Updated: 2026/12/08 16:20:01 by amradwan         ###   ########.fr       */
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

static int	get_max_bits(int max_rank)
{
	int	max_bits;

	max_bits = 0;
	while ((max_rank >> max_bits) != 0)
		max_bits++;
	return (max_bits);
}

static void	sort_bit(t_stack *a, t_stack *b, t_stats *stats, int bit)
{
	int	size;
	int	i;
	int	rank;

	size = a->size;
	i = 0;
	while (i < size)
	{
		rank = get_rank(a, b, a->data[0]);
		if (((rank >> bit) & 1) == 0)
			pb(a, b, stats);
		else
			ra(a, stats);
		i++;
	}
	while (b->size > 0)
		pa(a, b, stats);
}

void	complex_sort(t_stack *a, t_stack *b, t_stats *stats)
{
	int	max_bits;
	int	bit;

	if (a->size < 2)
		return ;
	max_bits = get_max_bits(a->size - 1);
	bit = 0;
	while (bit < max_bits)
	{
		sort_bit(a, b, stats, bit);
		bit++;
	}
}
