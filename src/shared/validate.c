/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abel-hid <abel-hid@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/16 01:48:07 by abel-hid          #+#    #+#             */
/*   Updated: 2026/12/02 17:00:00 by abel-hid         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

long	ft_atol(char *str)
{
	long	result;
	int		sign;

	result = 0;
	sign = 1;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			sign = -1;
		str++;
	}
	while (*str >= '0' && *str <= '9' && result <= (long)INT_MAX + 1)
	{
		result = result * 10 + (*str - '0');
		str++;
	}
	return (result * sign);
}

static int	is_number(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '-' || str[i] == '+')
		i++;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

static int	is_int(char *str)
{
	long	value;

	if (!is_number(str))
		return (0);
	value = ft_atol(str);
	return (value >= INT_MIN && value <= INT_MAX);
}

int	is_valid_input(char **tokens)
{
	int	i;
	int	j;

	if (!tokens[0])
		return (0);
	i = 0;
	while (tokens[i])
	{
		if (!is_int(tokens[i]))
			return (0);
		j = 0;
		while (j < i)
		{
			if (ft_atol(tokens[j]) == ft_atol(tokens[i]))
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}
