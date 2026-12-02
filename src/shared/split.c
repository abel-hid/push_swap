/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abel-hid <abel-hid@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/16 01:48:07 by abel-hid          #+#    #+#             */
/*   Updated: 2026/12/02 17:00:00 by abel-hid         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static size_t	count_words(const char *s, char c)
{
	size_t	count;

	count = 0;
	while (*s)
	{
		while (*s == c)
			s++;
		if (*s)
			count++;
		while (*s && *s != c)
			s++;
	}
	return (count);
}

static size_t	word_len(const char *s, char c)
{
	size_t	len;

	len = 0;
	while (s[len] && s[len] != c)
		len++;
	return (len);
}

void	free_split(char **tokens)
{
	size_t	i;

	i = 0;
	while (tokens[i])
		free(tokens[i++]);
	free(tokens);
}

char	**ft_split(const char *s, char c)
{
	char	**tokens;
	size_t	words;
	size_t	i;

	words = count_words(s, c);
	tokens = malloc(sizeof(char *) * (words + 1));
	if (!tokens)
		return (NULL);
	i = 0;
	while (i < words)
	{
		while (*s == c)
			s++;
		tokens[i] = ft_substr(s, 0, word_len(s, c));
		if (!tokens[i])
		{
			free_split(tokens);
			return (NULL);
		}
		s += word_len(s, c);
		tokens[++i] = NULL;
	}
	tokens[i] = NULL;
	return (tokens);
}
