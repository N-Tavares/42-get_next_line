*This project has been created as part of the 42 curriculum by nunda-si.*

# get_next_line

## Description

This is my implementation of `get_next_line` for the 42 curriculum. It reads a file descriptor **one line at a time**: each call returns the next line, including its trailing `\n` (if it has one), and `NULL` when there is nothing left to read or an error happens. The line is allocated with `malloc` and must be freed by the caller.

```c
char	*get_next_line(int fd);
```

The goal is to understand `read` and its return values, `static` variables, and memory management without leaks (even when `read` or `malloc` fail). It works with any `BUFFER_SIZE` greater than 0, chosen at compile time. Allowed functions: `read`, `malloc`, `free`. I also did the bonus: reading several file descriptors at the same time.

| File | Content |
|------|---------|
| `get_next_line.c` | The `get_next_line` function |
| `get_next_line_utils.c` | Helpers: `ft_strlen`, `ft_strjoin`, `ft_clean_buffer`, `ft_strchr` |
| `get_next_line.h` | Prototypes and default `BUFFER_SIZE` (42) |
| `*_bonus.*` | Same files for the bonus part |

## Instructions

```bash
# Mandatory
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c

# Bonus
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c
```

`-D BUFFER_SIZE=42` defines the macro at compile time, so the size can change without touching the code (default: 42).

Example Usage:

```c
int fd = open("test.txt", O_RDONLY);
if(fd == -1)
	return (1);

char	*line = get_next_line(fd);
while (line)
{
	printf("%s", line);
	free(line);
	line = get_next_line(fd);
}
close (fd);
return (0);
```

To check memory, compile with `-g -fsanitize=address`.

## Algorithm

`read` returns blocks that do not match line boundaries: a block can end in the middle of a line, or hold the end of one line and the start of the next. What was read but not used yet must survive between calls, so I keep it in a `static char buffer[BUFFER_SIZE + 1]`. A local buffer would be destroyed when the function returns, together with the leftover data.

Each call:

1. If the buffer is empty, `read` into it and write a `\0` after the bytes read. If `read` returns `-1`, free the line and return `NULL`. If it returns `0` (EOF), return the line built so far.
2. `ft_strjoin` appends to the line the part of the buffer that belongs to it (up to the first `\n`, inclusive) and frees the old line.
3. `ft_clean_buffer` removes that part from the buffer and shifts the rest to the beginning.
4. If `ft_strchr` finds a `\n` in the line, return it. Otherwise go back to step 1.

Example with `BUFFER_SIZE = 4` and the file `Hello\nWorld\n`:

```
Call 1:  read "Hell"   -> line "Hell"        buffer ""
         read "o\nWo"  -> line "Hello\n"     buffer "Wo"    -> returned
Call 2:  use "Wo"      -> line "Wo"          buffer ""
         read "rld\n"  -> line "World\n"     buffer ""      -> returned
Call 3:  read -> 0     -> returns NULL
```

## Bonus

The buffer becomes `buffer[FOPEN_MAX][BUFFER_SIZE + 1]`, one buffer per file descriptor, so alternating `get_next_line(fd1)`, `get_next_line(fd2)`, `get_next_line(fd1)` never mixes data. It is still one static variable. Limitation: only fds from `0` to `FOPEN_MAX - 1` are supported (16 with glibc); any other value returns `NULL`.

## Resources

- `man 2 read`, `man 3 malloc`, `man 3 free`
- Kernighan & Ritchie, *The C Programming Language* (pointers, strings, `static` variables)
- [AddressSanitizer](https://github.com/google/sanitizers/wiki/AddressSanitizer), to find memory errors and leaks

**Use of AI:**
- AI was used as a peer-learning assistant, not to write the project code. It was used to explain concepts (`static` variables, return values of `read`, ownership of memory).
- Used for troubleshooting during testing and compilation and help me to structure this README.
