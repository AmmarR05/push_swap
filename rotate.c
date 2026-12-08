/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amradwan <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 16:14:39 by amradwan          #+#    #+#             */
/*   Updated: 2026/12/08 16:14:40 by amradwan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rotate(t_stack *stack)
{
	int	temp;
	int	count;

	if (stack->size < 2)
		return ;
	temp = stack->data[0];
	count = 0;
	while (stack->size - 1 > count)
	{
		stack->data[count] = stack->data[count + 1];
		count++;
	}
	stack->data[stack->size - 1] = temp;
}

void	ra(t_stack *a, t_stats *stats)
{
	if (a->size < 2)
		return ;
	rotate(a);
	stats->ra++;
	stats->total++;
	write(1, "ra\n", 3);
}

void	rb(t_stack *b, t_stats *stats)
{
	if (b->size < 2)
		return ;
	rotate(b);
	stats->rb++;
	stats->total++;
	write(1, "rb\n", 3);
}

void	rr(t_stack *a, t_stack *b, t_stats *stats)
{
	if (a->size < 2 && b->size < 2)
		return ;
	rotate(a);
	rotate(b);
	stats->rr++;
	stats->total++;
	write(1, "rr\n", 3);
}
