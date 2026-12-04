*This project has been created as part of the 42 curriculum by bsaw.*

# get_next_line

## Description

`get_next_line` is a C function that returns one text line per call by reading the file descriptor. Each call returns the next line in order until EOF or an error, when it returns `NULL`.

* It uses only `read`, `malloc` and `free`. 
* The read size is set at compile time with `BUFFER_SIZE`.

## Instructions

`make` - compiles all source files and generates `get_next_line.a`.
Compilation (the default `BUFFER_SIZE` is 42; change with `-D BUFFER_SIZE=#`):

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.a your_file.c -o your_program
```

## Resources

- 42 School get_next_line subject pdf
- Previous Libft project (`strchr`, `memcpy`, etc)
- Norminette Documentation (42's norm checker)

## Use of AI:

Multiple AI such as Claude, and Gemini were used to:

- Explain underlying concepts before writing code (e.g. how file descriptors and write() work).
- Generate example test cases to test the functions.