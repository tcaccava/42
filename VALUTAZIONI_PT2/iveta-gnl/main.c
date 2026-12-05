#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line_bonus.h"

int main(void)
{
    int fd;
    int fd2;
    char *line;
    char *line2;

    fd = open("test.txt", O_RDONLY);
    fd2 = open("test2.txt", O_RDONLY);

    if (fd < 0)
    {
        return (1);
    }

    while ((((line = get_next_line(fd)) && (line2 = get_next_line(42)))))
    {
        printf("%s", line2);
        printf("%s", line);
        free(line);
        free(line2);
    }
    close(fd);
    close(fd2);

}