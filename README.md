*This project has been created as part of the 42 curriculum by gukumar.*

# get_next_line

## Description

`get_next_line` is a C function that returns one line at a time from a file descriptor, each time it is called.

- **Prototype:** `char *get_next_line(int fd);`
- **Returns:** the line read, including the trailing `\n` (except at the end of a file that does not end with `\n`), or `NULL` when there is nothing left to read or an error occurs.
- **Allowed external functions:** `read`, `malloc`, `free`.
- **Goal:** learn how `static` variables keep state between calls, and how to manage dynamic memory without leaks.

Files:

| File | Content |
|---|---|
| `get_next_line.c` | `get_next_line` |
| `get_next_line_utils.c` | helper functions |
| `get_next_line.h` | prototypes, includes, default `BUFFER_SIZE` |

## Instructions

**Compile** (the buffer size is set with `-D BUFFER_SIZE=n`; a default is defined in the header if the flag is omitted):

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c
```

**Use:**

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("file.txt", O_RDONLY);
	while ((line = get_next_line(fd)) != NULL)
	{
		printf("%s", line);
		free(line);
	}
	close(fd);
	return (0);
}
```

The caller must `free` every returned line. Reading from standard input works with `fd = 0`.

## Algorithm

**Data structure:** one `static char stash[BUFFER_SIZE + 1]`. It keeps the bytes that were read from the file descriptor but not yet returned to the caller. It survives between calls because it is static.

**Each call to `get_next_line`:**

1. **Validate:** return `NULL` if `fd < 0` or `BUFFER_SIZE <= 0`.
2. **Fill (`fill_stash`):** if the stash is empty, call `read()` once with `BUFFER_SIZE` bytes and null-terminate the result. If the stash still holds data, no read happens.
3. **Append (`append_to_line`):** copy the stash content up to and including the first `\n` (or up to the end of the stash) onto the end of the line, using a new `malloc` and freeing the old buffer.
4. **Shift (`shift_stash`):** move the remaining bytes (after the `\n`) to the start of the stash.
5. **Stop** when the line ends with `\n`. Otherwise go back to step 2.

**End of file and errors:**

- `read()` returns `0`: the partial line (if any) is returned, which handles a last line without `\n`. If there is no partial line, `NULL` is returned.
- `read()` returns `-1` or `malloc` fails: the line is freed, the stash is cleared, and `NULL` is returned.

**Why this approach:**

- **Reads as little as possible:** one `read()` per buffer, and never more than needed to complete the current line. The file is never read whole.
- **No dynamic memory for the stash:** nothing in the stash can leak, and only the line itself is allocated.
- **Works for any `BUFFER_SIZE`:** with `1` the loop simply runs once per character. With very large values the stash is a large static array, so no extra heap allocation is needed.
- **Line size is independent of buffer size:** the line grows by appending chunks, so a line can be shorter or longer than `BUFFER_SIZE`.

**Trade-off:** each append reallocates the line, so a very long line with a very small `BUFFER_SIZE` costs more copying (roughly quadratic in the line length). This is accepted for simplicity.

**Limitation:** the stash is a single static buffer, so it tracks one file descriptor at a time. Interleaving reads from several descriptors is the bonus part and is not implemented here.

## Resources

**References:**

- `man 2 read`, `man 3 malloc`, `man 3 free`
- Static variables and storage duration in C (C standard / cppreference)
- 42 Norm and the get_next_line subject (v14.3)

**Use of AI:**

- **Test file:** AI helped write a `main.c` test harness and a list of edge-case test files (empty file, only newlines, no final newline, long line) and `BUFFER_SIZE` values to try.
- **Debugging and explanations:** AI was used to explain concepts and help find problems in the code. All code was reviewed, understood and tested by me.