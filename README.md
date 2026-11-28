*This project has been created as part of the 42 curriculum by muakmese.*

# get_next_line

## Description

`get_next_line` is a C function that reads and returns one line from a file
descriptor on each call. A returned line includes its ending newline character,
unless the end of the file is reached without one. The function returns `NULL`
when there is nothing left to read or when an error occurs.

The function keeps unread data in one static pointer so that the next call can
continue from the correct position.

## Instructions

Compile the mandatory files together with your own main, using a buffer size of
your choice:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
    get_next_line.c get_next_line_utils.c your_main.c
```

The code also compiles without `-D BUFFER_SIZE`; in that case the default value
from the header is used. The subject asks only for the source files, so this
repository ships no Makefile.

A small `main.c` is included for manual testing:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
    get_next_line.c get_next_line_utils.c main.c
./a.out deneme.txt
```

## Algorithm

Unread data lives in a single static pointer called the stash. Each call goes
through three steps, one helper per step:

1. `read_to_stash` checks whether the stash already contains a newline. While it
   does not, it reads chunks of `BUFFER_SIZE` bytes and joins them to the stash.
   Reading stops at a newline, at end of file, or on an error.
2. `extract_line` allocates a new string and copies the first line of the stash
   into it, newline included. This is the string handed back to the caller.
3. `save_rest` allocates a new stash holding whatever follows that first line and
   frees the old one. When nothing is left, the stash is freed and set to `NULL`.

Splitting the work this way means each helper has one job and one allocation,
which keeps the error paths short: whenever an allocation fails, the stash is
freed and `NULL` is returned.

This approach was chosen because it reads only until a complete line is
available and preserves any extra bytes for the next call. It also keeps memory
ownership clear: the static pointer owns the stash, while the caller owns each
returned line.

## Resources

- The `get_next_line` subject, version 14.3.
- `man 2 read` for file-descriptor reading behavior.
- `man 3 malloc` and `man 3 free` for allocation and cleanup behavior.
- My previous Libft project for the style of string helper functions.

AI was used to review the subject and evaluation requirements, suggest an
initial function structure, inspect memory and error paths, and prepare edge-case
tests. The implementation was then checked with Norminette, `-Wall -Wextra
-Werror`, several buffer sizes, allocation-failure tests, and Valgrind.
