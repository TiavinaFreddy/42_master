#include <stdio.h>
#include <fcntl.h>
#include <time.h>
#include "../get_next_line.h"

int main()
{
    int fd = open("../get_next_line_utils.c", O_RDONLY);
    char    *s;
    int     i = 1;
    clock_t  ft = clock();

    while ((s = get_next_line(fd)) != NULL)
    {
        printf("ligne %d\t\t%s\n", i, s);
        free(s);
        i++;
    }
    close(fd);
    fd = open("test.c", O_RDONLY);
    while ((s = get_next_line(fd)) != NULL)
    {
        printf("ligne %d\t\t%s\n", i, s);
        free(s);
        i++;
    }
    close(fd);
    fd = open("../get_next_line.c", O_RDONLY);
    while ((s = get_next_line(fd)) != NULL)
    {
        printf("ligne %d\t\t%s\n", i, s);
        free(s);
        i++;
    }
    close(fd);
    clock_t  end = clock();
    printf("le temps ecoule %.3f ms", (double)(end - ft) / CLOCKS_PER_SEC * 1000.0);
    close(fd);
    return (0);
}
