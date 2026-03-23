*This project has been created as part of the 42 curriculum by tny-avo-.*

# GET_NEXT_LINE

---

## Description

get_next_line() is function thats returns a string read from your file using the file descriptor **fd**   
using **malloc**.      
```c
char	*get_next_line(int fd);
```
In this code, we use a *static* variable and a t_list.
```c
static char	*res;

typedef struct s_list
{
	void			*content;
	struct s_list	*next;
}					t_list;
```

---

## Algorithm

get_next_line uses several functions:
- ``readstr`` = malloc ``+`` read
```c
ssize_t	readstr(int fd, char **str);
```

- ``endstr`` = end s after csearch finds first ``+`` storage of the rest in next.
```c
int		endstr(char *s, char **next, char csearch);
```

- ``joinlst`` = join ``+`` free the **content** in the struct t_list **with strcopy**.
```c
char	*joinlst(t_list *lst);
```
- ``strcopy`` strcpy ``+`` free.
- ``ft_substr_all`` substr all
- ``ft_lstnew`` & ``ft_lstadd_back`` & ``ft_lstclear``.
    
The algorithm is simple:
- We read the file and store it in res with ``readstr``, a string of size BUFFER_SIZE.   
- Create a t_list with ``ft_lstnew``, the arg is `res`.  
- If we find “\n” in `res` with ``endstr``, we store the string after “\n” in res and terminate `lst->content` after “\n” &
- We join the list with ``joinlst``
- otherwise **REPEAT** and add the new ``t_list`` at the end with ``ft_add_back`` until we have read **everything**.

---

## Instructions

The header   
```c
#include "get_next_line.h"

#include "get_next_line_bonus.h" //if multiple files
```
Exemple main
```c
#include <stdio.h>
#include "get_next_line.h"

int main()
{
	char *file = "get_next_line.c";
	int fd = open(file, O_RDONLY);
	char    *s;
    int     i = 1;

	printf("----begin---- %s\n", file);
    while ((s = get_next_line(fd)) != NULL)
    {
        printf("line %d\t\t%s", i, s);
        free(s);
        i++;
    }
    printf("\n----end---- %s\n", file);
    close(fd);
	return (0);
}
```
Compilation example
```bash
cc main.c get_next_line.c get_next_line_utils.c
```
With modification of BUFFER_SIZE
```bash
cc -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c
```
if multiple file, use
```bash
*_bonus.c
```
In this project, we use this **flag**:
```bash
-Wall -Wextra -Werror
```

---

## Resources
- [Koor](https://koor.fr/)
- [Guidebook](https://42-cursus.gitbook.io/guide/)

---

## AI using
- debug
