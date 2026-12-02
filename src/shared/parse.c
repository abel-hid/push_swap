/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abel-hid <abel-hid@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/16 01:48:07 by abel-hid          #+#    #+#             */
/*   Updated: 2026/12/02 17:00:00 by abel-hid         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	exit_error(void)
{
	write(2, "Error\n", 6);
	exit(1);
}

static int	is_blank(const char *s)
{
	while (*s == ' ')
		s++;
	return (*s == '\0');
}

static char	*join_args(char **av)
{
	char	*joined;
	char	*tmp;
	int		i;

	joined = ft_strdup("");
	i = 1;
	while (av[i] && joined)
	{
		if (is_blank(av[i]))
			exit_error();
		tmp = ft_strjoin(joined, " ");
		free(joined);
		joined = ft_strjoin(tmp, av[i]);
		free(tmp);
		i++;
	}
	if (!joined)
		exit_error();
	return (joined);
}

void	parse_args(t_stack **stack, char **av)
{
	char	*joined;
	char	**tokens;
	int		i;

	joined = join_args(av);
	tokens = ft_split(joined, ' ');
	free(joined);
	if (!tokens)
		exit_error();
	if (!is_valid_input(tokens))
	{
		free_split(tokens);
		exit_error();
	}
	i = 0;
	while (tokens[i])
		stack_add_back(stack, stack_new(ft_atol(tokens[i++])));
	free_split(tokens);
}
