# push_swap

A 42 school project: sort a list of integers using two stacks and a small set of operations, in as few operations as possible.

The project builds two programs:

- **`push_swap`** reads numbers from its arguments and prints the list of operations that sorts them.
- **`checker`** (bonus) reads the same numbers, reads operations from standard input, runs them, and prints `OK` if stack `a` ends up sorted and stack `b` is empty, otherwise `KO`.

## The rules

There are two stacks, `a` and `b`. At the start, `a` holds the numbers in the order given (the first argument is the top) and `b` is empty.

| Operation | Effect |
|-----------|--------|
| `sa` / `sb` / `ss` | Swap the first two elements of `a` / `b` / both |
| `pa` | Move the top of `b` to the top of `a` |
| `pb` | Move the top of `a` to the top of `b` |
| `ra` / `rb` / `rr` | Rotate up: the first element becomes the last (`a` / `b` / both) |
| `rra` / `rrb` / `rrr` | Rotate down: the last element becomes the first (`a` / `b` / both) |

## Build and run

```sh
make            # builds push_swap
make bonus      # builds checker
make clean      # removes object files
make fclean     # removes object files and binaries
make re         # rebuilds push_swap from scratch
```

```sh
./push_swap 3 2 1
sa
rra

./push_swap "4 67 3" 87 23          # numbers can be split across arguments or inside one
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker $ARG
OK

./push_swap $ARG | wc -l            # count the operations
```

## Input validation

Both programs print `Error` to standard error and exit with status 1 when:

- an argument is empty or contains only spaces
- a value is not an integer (only an optional `+` or `-` followed by digits is allowed)
- a value is outside the `int` range
- a value appears more than once

`checker` also prints `Error` when it reads an unknown operation.

With no arguments, both programs print nothing.

## How the sorting works

If the input is already sorted, `push_swap` prints nothing. Otherwise it picks a strategy based on the size of the list.

### 2 numbers

One `sa`.

### 3 numbers

Each of the five unsorted orders has a fixed answer of at most two operations (`sort_three` in [sort_small.c](src/push_swap/sort_small.c)).

### 4 or 5 numbers

Move the smallest number to the top of `a` (rotating in whichever direction is shorter) and push it to `b`. Repeat until three numbers are left in `a`, sort those three, then push everything back from `b` with `pa`.

### More than 5 numbers: chunk sort

1. **Index.** Each number is replaced by its rank: the smallest gets index 1, the largest gets index `n` (`index_stack` in [chunks.c](src/push_swap/chunks.c)). The algorithm then works on ranks instead of values.

2. **Push in chunks to `b`.** The ranks are split into chunks: about `n / 5` ranks per chunk, or `n / 9` for 500 numbers. The program goes through `a`: a number in the current chunk is pushed to `b`, and any other number is rotated to the bottom of `a`. Numbers in the upper half of the chunk stay on top of `b`; numbers in the lower half are rotated to the bottom of `b`. When the whole chunk has been pushed, the next chunk starts. At the end, `b` is roughly ordered, with the largest numbers near the top and bottom ([chunks.c](src/push_swap/chunks.c)).

3. **Push back to `a`, largest first.** While `b` is not empty, the program finds the largest number and the second largest, and works out how many rotations each needs to reach the top of `b`.
   - If the largest is closer, it is brought to the top and pushed to `a`.
   - If the second largest is closer, it is pushed first, then the largest, then `sa` puts them in the right order. This saves rotations.

   Because numbers always go into `a` from largest to smallest, `a` ends up sorted ([sort_large.c](src/push_swap/sort_large.c)).

For 100 numbers this takes about 600 to 700 operations, and for 500 numbers about 5000 to 5500.

## Project structure

```
.
├── Makefile
├── include/
│   ├── push_swap.h              stack type and all shared prototypes
│   └── checker_bonus.h          checker-only declarations (get_next_line)
├── src/
│   ├── shared/                  compiled into both programs
│   │   ├── stack.c              create, append, size, is-sorted and free for the linked list
│   │   ├── stack_ops.c          swap, push, rotate and reverse_rotate on one stack, no output
│   │   ├── parse.c              joins the arguments, splits them and builds stack a
│   │   ├── validate.c           number, int range and duplicate checks
│   │   ├── string_utils.c       strlen, strdup, strjoin, substr, strcmp
│   │   └── split.c              split a string on a separator
│   ├── push_swap/
│   │   ├── main.c               chooses the strategy by input size
│   │   ├── ops_swap_push.c      sa, pa, pb: run the operation and print its name
│   │   ├── ops_rotate.c         ra, rb, rra, rrb: run the operation and print its name
│   │   ├── sort_small.c         sorting for 3, 4 and 5 numbers
│   │   ├── chunks.c             ranking and the chunk push to b
│   │   └── sort_large.c         pushing back to a, largest first
│   └── checker/
│       ├── checker_bonus.c      reads operations and prints OK or KO
│       └── get_next_line_bonus.c  reads standard input line by line
└── tools/
    ├── checker_Mac              the official 42 checker (macOS binary)
    └── visualizer.py            Tkinter animation of the operations
```

Each stack is a singly linked list (`t_stack`) holding the value, its rank (`index`) and a pointer to the next node. The top of the stack is the head of the list.

The operations are written once, in `src/shared/stack_ops.c`. `push_swap` wraps them in functions that also print the operation name; `checker` calls them directly, so it prints nothing while it runs them.

## Visualizer

Build `push_swap` first, then run from the repository root:

```sh
python3 tools/visualizer.py $(shuf -i 1-100 -n 100 | tr '\n' ' ')
```

Requires Python 3 with Tkinter.
