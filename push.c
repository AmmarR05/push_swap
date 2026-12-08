/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amradwan <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 16:14:30 by amradwan          #+#    #+#             */
/*   Updated: 2026/12/08 16:14:32 by amradwan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	deletefisrt(t_stack *b)
{
	int	count;

	count = 0;
	while (b->size - 1 > count)
	{
		b->data[count] = b->data[count + 1];
		count++;
	}
	if (b->size != 0)
		b->size--;
}

static void	addfirst(t_stack *a, int val)
{
	int	size;

	if (a->size >= a->capacity)
		return ;
	size = a->size;
	while (size > 0)
	{
		a->data[size] = a->data[size - 1];
		size--;
	}
	a->data[0] = val;
	a->size++;
}

void	pa(t_stack *a, t_stack *b, t_stats *stats)
{
	int	top_b;

	if (b->size == 0 || a->size >= a->capacity)
		return ;
	top_b = b->data[0];
	deletefisrt(b);
	addfirst(a, top_b);
	stats->pa++;
	stats->total++;
	write(1, "pa\n", 3);
}

void	pb(t_stack *a, t_stack *b, t_stats *stats)
{
	int	top_a;

	if (a->size == 0 || b->size >= b->capacity)
		return ;
	top_a = a->data[0];
	deletefisrt(a);
	addfirst(b, top_a);
	stats->pb++;
	stats->total++;
	write(1, "pb\n", 3);
}
