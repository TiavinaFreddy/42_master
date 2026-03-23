/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_last.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tny-avo- <tny-avo-@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/03 14:56:47 by tny-avo-          #+#    #+#             */
/*   Updated: 2026/03/03 14:56:47 by tny-avo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

ssize_t	readstr(int fd, char **str)
{
	ssize_t	len;

	*str = malloc(BUFFER_SIZE + 1);
	if (!*str)
		return (-1);
	len = read(fd, *str, BUFFER_SIZE);
	if (len <= 0)
	{
		free(*str);
		*str = NULL;
		return (len);
	}
	(*str)[len] = 0;
	return (len);
}

void	strcopy(char **dest, t_list **lst, void (*f)(void *))
{
	char	*src;
	t_list	*tmp;

	src = (char *)(*lst)->content;
	while (*src)
	{
		(*dest)[0] = *src;
		(*dest)++;
		src++;
	}
	tmp = *lst;
	f((*lst)->content);
	*lst = (*lst)->next;
	free(tmp);
}

char	*joinlst(t_list *lst)
{
	t_list	*tmp;
	char	*s;
	size_t	size;

	tmp = lst;
	size = 0;
	while (lst)
	{
		size += endstr((char *)lst->content, NULL, 0);
		lst = lst->next;
	}
	s = malloc(size + 1);
	if (!s)
		return (NULL);
	while (tmp)
		strcopy(&s, &tmp, free);
	*s = 0;
	return (s - size);
}

char	*get_next_line(int fd)
{
	static char	*res;
	t_list		*first;
	t_list		*last;
	int			len;

	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, 0, 0) < 0)
		return (NULL);
	if (!res && readstr(fd, &res) <= 0)
		return (NULL);
	first = ft_lstnew(res);
	last = first;
	while (last && res)
	{
		len = endstr(res, &res, '\n');
		if (len == -2)
			break ;
		else if (len > -1)
			return (joinlst(first));
		if (readstr(fd, &res) == 0)
			return (joinlst(first));
		ft_lstadd_back(&last, ft_lstnew(res));
	}
	ft_lstclear(&first, free);
	return (NULL);
}
