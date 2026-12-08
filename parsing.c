/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amradwan <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 16:12:16 by amradwan          #+#    #+#             */
/*   Updated: 2026/12/08 16:12:17 by amradwan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	valid_number(char *num)
{
	int		i;
	int		sign;
	long	number;

	i = 0;
	sign = 1;
	number = 0;
	if (!num || !num[0])
		return (0);
	while (num[i] == ' ' || (num[i] >= 9 && num[i] <= 13))
		i++;
	if (num[i] == '-' || num[i] == '+')
		if (num[i++] == '-')
			sign = -1;
	if (!ft_isdigit(num[i]))
		return (0);
	while (ft_isdigit(num[i]))
	{
		if (number > (2147483647L + (sign == -1) - (num[i] - '0')) / 10)
			return (0);
		number = number * 10 + (num[i] - '0');
		i++;
	}
	return (num[i] == '\0');
}

int	init_stacks(t_stack *a, t_stack *b, int argc, char **argv)
{
	a->capacity = argc - number_of_flag(argc, argv) - 1;
	if (a->capacity <= 0)
	{
		write(2, "Error\n", 6);
		return (0);
	}
	a->data = malloc(sizeof(int) * a->capacity);
	if (!a->data)
		return (0);
	a->size = 0;
	b->capacity = a->capacity;
	b->data = malloc(sizeof(int) * b->capacity);
	if (!b->data)
	{
		free(a->data);
		return (0);
	}
	b->size = 0;
	return (1);
}

int	fill_stack(t_stack *a, int argc, char **argv)
{
	int	i;
	int	offset;

	i = 0;
	offset = number_of_flag(argc, argv) + 1;
	while (i < a->capacity)
	{
		if (!valid_number(argv[i + offset]))
			return (0);
		a->data[i] = ft_atoi(argv[i + offset]);
		i++;
		a->size++;
	}
	return (1);
}

int	has_duplicates(t_stack *a)
{
	int	i;
	int	j;

	i = 0;
	while (i < a->size)
	{
		j = i + 1;
		while (j < a->size)
		{
			if (a->data[i] == a->data[j])
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}
