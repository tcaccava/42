*This project has been created as part of the 42 curriculum by ishlepch.*

# get_next_line

## Description

The goal of the project is to rewrite get_next_line to learn about static variables, file descriptors, and dynamic memory management.

get_next_line is a C function that reads a file descriptor and returns its content one line at a time, each time it is called. The project also includes a bonus version that can handle multiple file descriptors at the same time, allowing lines to be read from different files without mixing their contents.

All code in this repository follows the 42 Norm.

### Function Prototype
```c
char *get_next_line(int fd);
```

- Returns the next line, including the terminating `\n` if one is present.
- Returns `NULL` when there is nothing left to read or when an error occurs.
- Works with files, standard input, and other readable file descriptors.
- The read buffer size can be changed at compilation using `-D BUFFER_SIZE=n`.


## Instructions

Compile the mandatory part together with your own `main.c`:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line.c get_next_line_utils.c main.c -o gnl
```

Compile the bonus part:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl_bonus
```

If `BUFFER_SIZE` is not specified during compilation, the header uses `4096` as the default value.

### Usage Example

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int main(void)
{
    int     fd;
    char    *line;

    fd = open("file.txt", O_RDONLY);
    if (fd < 0)
        return (1);
    line = get_next_line(fd);
    while (line)
    {
        printf("%s", line);
        free(line);
        line = get_next_line(fd);
    }
    close(fd);
    return (0);
}
```

## Algorithm

`read()` ignores line boundaries: one call can return part of a line, one line, or several lines. A static **stash** keeps the data that was read but not yet returned.

```c
typedef struct s_stash
{
	char	*data;
	size_t	len;
	size_t	cap;
}	t_stash;
```

On each call:

1. **Look for a newline** in the stash. If one is there, no read is needed.
2. **Read loop.** Otherwise, make room for `BUFFER_SIZE` more bytes (`grow_stash`), read straight into the stash, and search only the newly read bytes for a newline. Repeat until a newline is found or `read()` returns 0.
3. **Extract the line.** `extract_line` copies the line (up to and including `\n`, or the rest of the stash at EOF) into a new string, then shifts the leftover bytes to the start of the stash.
4. **Clean up.** When the stash becomes empty, or on EOF or error, `free_all` frees it and resets `data`, `len` and `cap` together.

### Technical choices

- **Reading directly into the stash.** There is no temporary buffer, so there is nothing extra to free on error paths.
- **Tracked `len` and `cap`.** The capacity doubles when full, so appending is amortized O(1) per byte and no `ft_strlen` is needed. Reallocating on every read would be quadratic on very long lines with a small `BUFFER_SIZE`.
- **Scan only new bytes.** Each byte is searched once, not again after every read.
- **Trade-off:** shifting the leftover bytes after each line costs a copy, but it keeps the code simple.

### Bonus: multiple file descriptors

The static stash becomes an array of `t_stash`, indexed by file descriptor:

```c
static t_stash	st[FD_MAX];
```

Each descriptor has its own independent stash, so calls can alternate between files. The array is zero-initialized, so memory is only allocated when a descriptor has buffered data. Descriptors outside `0 <= fd < FD_MAX` are rejected (`FD_MAX` defaults to `1024`).

## Resources
- [Tripouille gnlTester](https://github.com/Tripouille/gnlTester),
- [GeeksforGeeks – Static Variables in C](https://www.geeksforgeeks.org/c/static-variables-in-c/),
- [Codequoi – File descriptors in C](https://www.codequoi.com/en/handling-a-file-by-its-descriptor-in-c/).

The function was tested with different `BUFFER_SIZE` values and different types of input, including empty files, files without a trailing newline, very long lines, standard input and multiple file descriptors.

## AI Usage

AI was used as a learning tool during development. Specifically, it was used to clarify concepts related to static variables, file descriptors, dynamic memory allocation and memory management. It was also used to discuss possible improvements to code readability and efficiency, particularly when handling large inputs and small `BUFFER_SIZE` values.

The implementation and its overall logic were developed by me, with AI helping me understand concepts and review possible improvements.