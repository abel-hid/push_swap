/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abel-hid <abel-hid@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/16 01:48:07 by abel-hid          #+#    #+#             */
/*   Updated: 2026/12/02 17:00:00 by abel-hid         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>
# include <limits.h>

typedef struct s_stack
{
	int				value;
	int				index;
	struct s_stack	*next;
}					t_stack;

t_stack	*stack_new(int value);
void	stack_add_back(t_stack **stack, t_stack *node);
int		stack_size(t_stack *stack);
int		stack_is_sorted(t_stack *stack);
void	stack_clear(t_stack **stack);

void	swap(t_stack **stack);
void	push(t_stack **from, t_stack **to);
void	rotate(t_stack **stack);
void	reverse_rotate(t_stack **stack);

void	parse_args(t_stack **stack, char **av);
int		is_valid_input(char **tokens);
long	ft_atol(char *str);
void	exit_error(void);

size_t	ft_strlen(const char *s);
char	*ft_strdup(const char *s);
char	*ft_strjoin(const char *s1, const char *s2);
char	*ft_substr(const char *s, size_t start, size_t len);
int		ft_strcmp(const char *s1, const char *s2);
char	**ft_split(const char *s, char c);
void	free_split(char **tokens);

void	sa(t_stack **a);
void	pa(t_stack **a, t_stack **b);
void	pb(t_stack **a, t_stack **b);
void	ra(t_stack **a);
void	rb(t_stack **b);
void	rra(t_stack **a);
void	rrb(t_stack **b);

void	sort_three(t_stack **a);
void	sort_five(t_stack **a, t_stack **b);
void	index_stack(t_stack *stack);
void	push_chunks(t_stack **a, t_stack **b);
void	sort_large(t_stack **a, t_stack **b);

#endif
