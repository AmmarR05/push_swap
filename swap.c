/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amradwan <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 16:18:01 by amradwan          #+#    #+#             */
/*   Updated: 2026/12/08 16:18:02 by amradwan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	swap_stack(t_stack *stack)
{
	int	temp;

	if (stack->size < 2)
		return ;
	temp = stack->data[0];
	stack->data[0] = stack->data[1];
	stack->data[1] = temp;
}

void	sa(t_stack *a, t_stats *stats)
{
	if (a->size < 2)
		return ;
	swap_stack(a);
	stats->sa++;
	stats->total++;
	write(1, "sa\n", 3);
}

void	sb(t_stack *b, t_stats *stats)
{
	if (b->size < 2)
		return ;
	swap_stack(b);
	stats->sb++;
	stats->total++;
	write(1, "sb\n", 3);
}

void	ss(t_stack *a, t_stack *b, t_stats *stats)
{
	if (a->size < 2 && b->size < 2)
		return ;
	swap_stack(a);
	swap_stack(b);
	stats->ss++;
	stats->total++;
	write(1, "ss\n", 3);
}
