/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tny-avo- <tny-avo-@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/03 22:48:33 by tny-avo-          #+#    #+#             */
/*   Updated: 2026/03/07 08:43:06 by tny-avo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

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
	static char	*res[1024];
	t_list		*first;
	t_list		*last;
	int			len;

	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, 0, 0) < 0)
		return (NULL);
	if (!res[fd] && readstr(fd, &res[fd]) <= 0)
		return (NULL);
	first = ft_lstnew(res[fd]);
	last = first;
	while (last && res[fd])
	{
		len = endstr(res[fd], &res[fd], '\n');
		if (len == -2)
			break ;
		else if (len > -1)
			return (joinlst(first));
		if (readstr(fd, &res[fd]) == 0)
			return (joinlst(first));
		ft_lstadd_back(&last, ft_lstnew(res[fd]));
	}
	ft_lstclear(&first, free);
	return (NULL);
}
