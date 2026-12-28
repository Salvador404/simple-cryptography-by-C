# CSV-like Record Parser in C

A small educational C project that reads a text file containing
`name:age` records (one per line) and parses them into an array of
`struct Data` using a fixed-size streaming buffer.

## Purpose

This project was built as a self-study exercise to practice:

- File I/O with `fread` / `fgetc`
- Manual buffer management and "leftover" handling
- Parsing a stream without loading the whole file into memory
- Basic error handling and memory allocation

## Input format

Each line contains a name and an age separated by a colon:

```
yaser mhmddoost : 23
mmd of copy : 43
helobaby : 32
```

- One record per line
- `:` separates name from age
- `\n` terminates a record
- Names are limited to 20 characters (by design)
- Ages are parsed as decimal integers

## How it works

- `record_counter` counts the records so the array can be allocated once.
- `parser` reads the file in small chunks (default: 10 bytes) and feeds
  each chunk to `machine`.
- `machine` maintains a working buffer that holds the unconsumed
  remainder (`extend`) plus the new chunk, then extracts as many
  complete records as possible.
- `printer` prints the parsed records.

## Build

```sh
gcc -Wall -Wextra -std=c99 -o parser parser.c
```

## Run

```sh
./parser
```

The program reads `data.txt` from the current directory.

## Project structure

| Function          | Role                                              |
|-------------------|---------------------------------------------------|
| `main`            | Opens the file, allocates the array, drives parsing |
| `record_counter`  | Counts lines to size the array                    |
| `parser`          | Reads the file in chunks and calls `machine`      |
| `machine`         | Extracts records from buffered chunks             |
| `slice`           | Copies a substring into a bounded output buffer   |
| `pop_array`       | Shifts the buffer past a consumed separator       |
| `printer`         | Prints the parsed records                         |

## Known limitations

This is a learning project, not production code. Known issues:

- No trimming of whitespace around `:`
- `parser` does not propagate errors from `machine`
- A record split across chunks may lose state between name and age
- The final record without a trailing `\n` may be dropped
- Buffer overflow protection is incomplete
- `list[i].name` strings are not freed before exit

These are intentionally left as exercises for later iterations.

## License

Personal educational project. Use at your own risk.
