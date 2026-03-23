/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tny-avo- <tny-avo-@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/03 22:51:36 by tny-avo-          #+#    #+#             */
/*   Updated: 2026/03/07 08:45:19 by tny-avo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

int	endstr(char *s, char **next, char csearch)
{
	int		i;

	i = 0;
	while (s[i] && s[i] != csearch)
		i++;
	if (!next || csearch == 0)
		return (i);
	if (s[i] == 0)
		return (-1);
	if (s[i + 1])
	{
		*next = ft_substr_all(s + i, 1);
		if (!*next)
			return (-2);
	}
	else
		*next = NULL;
	s[i + 1] = 0;
	return (i);
}

char	*ft_substr_all(char *s, unsigned int start)
{
	char				*array;
	unsigned int		len;

	if (!s)
		return (NULL);
	len = endstr(s, NULL, 0);
	if (start > len)
		start = len;
	len = len - start;
	array = (char *)malloc(sizeof(char) * (len + 1));
	if (!array)
		return (NULL);
	while (s[start])
	{
		*array = s[start];
		start++;
		array++;
	}
	*array = 0;
	return (array - len);
}

t_list	*ft_lstnew(void *content)
{
	t_list	*node;

	node = (t_list *)malloc(sizeof(t_list));
	if (!node)
		return (NULL);
	node->content = content;
	node->next = NULL;
	return (node);
}

void	ft_lstclear(t_list **lst, void (*del)(void *))
{
	t_list	*node;

	if (!(lst && del))
		return ;
	node = *lst;
	while (node)
	{
		*lst = node->next;
		del(node->content);
		free(node);
		node = *lst;
	}
}

void	ft_lstadd_back(t_list **lst, t_list *new)
{
	if (!new || !lst || !*lst)
		return ;
	while ((*lst)->next)
		*lst = (*lst)->next;
	(*lst)->next = new;
	*lst = new;
}
