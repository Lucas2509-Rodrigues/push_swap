*This project has been created as part of the 42 curriculum by lurodri2, gvillela.*

# push_swap

## Description

`push_swap` receives a list of integers and prints, on the standard output, a
sequence of operations that sorts them in ascending order using only two
stacks (`a` and `b`) and eleven allowed moves.

The goal of the project is to experience algorithmic complexity in a concrete
way: the cost of an algorithm is not the time the C code takes to run, but the
**number of push_swap operations it prints**. The program embeds four sorting
strategies, measures how disordered the input is, and picks a strategy at
runtime.

### Operations

| Operation | Effect |
|---|---|
| `sa` / `sb` / `ss` | swap the two top elements of `a` / `b` / both |
| `pa` / `pb` | push the top of `b` onto `a` / the top of `a` onto `b` |
| `ra` / `rb` / `rr` | rotate up: the first element becomes the last |
| `rra` / `rrb` / `rrr` | rotate down: the last element becomes the first |

## Instructions

### Compilation

```sh
make        # builds ./push_swap
make clean  # removes object files
make fclean # removes object files and the binary
make re     # rebuilds everything
```

The project is compiled with `cc -Wall -Wextra -Werror` and uses only `write`,
`malloc` and `free`.

### Usage

```sh
./push_swap [--simple | --medium | --complex | --adaptive] [--bench] <integers...>
```

Options must come **before** the numbers. The first number is the top of
stack `a`.

| Option | Strategy |
|---|---|
| `--simple` | forces the O(n²) algorithm |
| `--medium` | forces the O(n√n) algorithm |
| `--complex` | forces the O(n log n) algorithm |
| `--adaptive` | chooses by disorder (default when no selector is given) |
| `--bench` | prints a report on the standard error after sorting |

### Examples

```sh
$ ./push_swap 2 1 3
sa

$ ARG="4 67 3 87 23"; ./push_swap --complex $ARG | ./checker_linux $ARG
OK

$ shuf -i 0-9999 -n 500 > args.txt; ./push_swap $(cat args.txt) | wc -l

$ ./push_swap --bench --complex 2 1 3 > /dev/null
[bench] disorder:  33.33%
[bench] strategy:  Complex / O(n log n)
[bench] total_ops:  1
[bench] sa:  1  sb:  0  ss:  0  pa:  0  pb:  0
[bench] ra:  0  rb:  0  rr:  0  rra:  0  rrb:  0  rrr:  0
```

### Errors

The program prints `Error` followed by a newline on the standard error when an
argument is not an integer, does not fit in an `int`, is duplicated, or when an
option is unknown. With no arguments, or with an already sorted list, it prints
nothing.

## Algorithms

### Disorder metric

Before any move, the program computes the disorder of stack `a`: the number of
pairs that are out of order (a bigger number appearing before a smaller one)
divided by the total number of pairs. It is `0` for a sorted stack and `1` for
a fully reversed one. See `disorder()` in `stack_check.c`.

### Ranks

The medium and complex strategies do not work with the raw values. Each node
receives a `rank` from `0` to `n - 1` (its position in the sorted order), so
the algorithms can reason about "the smallest third" or "the middle element"
without caring about the actual numbers. See `assign_rank()` in
`medium_utils.c`.

### Simple — selection sort, O(n²)

Files: `sort_simple.c` (`sort_simple`), `sort.c` (`sort_three`, `sort_small`).

1. While `a` has more than 3 elements, find the minimum, bring it to the top
   by the shortest direction (`ra` or `rra`) and `pb` it.
2. Sort the remaining 3 elements with at most 2 operations.
3. `pa` everything back: `b` holds the elements in descending order, so they
   land on `a` already sorted.

**Why:** it is the simplest correct baseline, and it is very cheap on tiny
inputs.

**Complexity:** each of the `n - 3` extractions costs at most `n / 2` rotations
plus one `pb`, and the end costs at most `2 + n` operations. That is at most
about `n² / 4 + 2n` operations: O(n²). Space: no memory besides the two stacks.

### Medium — chunk sort, O(n√n)

Files: `sort_medium.c`, `medium_utils.c`.

1. Let `range` be `√n` (multiplied by 1.5 when `n ≥ 100`). A counter `i`
   starts at 0 and counts how many elements were already pushed.
2. Walk through `a`: if the top has `rank ≤ i`, do `pb` + `rb` (it goes to the
   bottom of `b`); if it has `rank ≤ i + range`, do `pb` (it stays on top of
   `b`); otherwise `ra`. This leaves `b` roughly ordered, with the biggest
   ranks near the top and the bottom.
3. While `b` is not empty, find the biggest rank in `b`, bring it to the top
   by the shortest direction (`rb` or `rrb`) and `pa` it.

Inputs of 5 elements or fewer are delegated to `sort_small` (the same
selection sort as the simple algorithm), which is cheaper at that size.

**Why:** it gave the lowest operation counts of the three on random inputs of
100 and 500 numbers.

**Complexity:** in step 2, every full pass over `a` pushes at least `range`
elements, so there are at most `n / √n = √n` passes of at most `n` rotations
each: O(n√n). In step 3, the next maximum is always within about `range`
positions of the top or the bottom of `b`, so each of the `n` extractions
costs O(√n): O(n√n). Space: no memory besides the two stacks.

### Complex — quicksort between two stacks, O(n log n)

Files: `sort_complex.c`, `sort_complex_utils.c`.

Two mutually recursive functions sort "the `len` elements on top" of a stack:

- `quicksort_a`: picks the middle rank of the chunk as pivot, pushes the
  elements `≤ pivot` to `b` and rotates the others. It then undoes the
  rotations (`rra`) to bring the kept elements back to the top, sorts them
  recursively, and finally calls `quicksort_b` for the part sent to `b`.
- `quicksort_b`: the mirror image. It sends the elements `> pivot` back to `a`,
  sorts them there with `quicksort_a`, then deals with what stayed in `b`.

Chunks of 3 elements or fewer are sorted directly (`sort_base_a`,
`sort_base_b`). Whole inputs of 5 elements or fewer are delegated to
`sort_small`, which is cheaper at that size.

**Why:** the ranks inside a chunk are always consecutive, so
`(min + max) / 2` is the exact median. The classic quicksort worst case (a bad
pivot) therefore cannot happen.

**Complexity:** every partition splits the chunk in half, so the recursion has
about `log₂ n` levels. On each level every element is touched a constant
number of times (one push or one rotation, plus at most one rotation to undo
it), which is O(n) per level: O(n log n) in total. Space: no memory besides
the two stacks; the recursion depth is O(log n).

### Adaptive — choice by disorder

File: `sort.c` (`set_adaptive_strategy`).

| Disorder | Strategy used | Class |
|---|---|---|
| `< 0.2` | simple (selection sort) | O(n²) |
| `0.2 ≤ d < 0.5` | medium (chunk sort) | O(n√n) |
| `≥ 0.5` | complex (quicksort) | O(n log n) |

**Thresholds:** `0.2` and `0.5` are the regime boundaries fixed by the subject,
together with the complexity class required in each one. We kept them as they
are and mapped each regime to the strategy of the matching class, so the
complexity arguments above apply directly. The `--bench` report shows which
class the adaptive strategy ended up using.

**Small inputs:** the adaptive strategy always picks the regime by disorder,
and `--bench` reports the class of that regime. When stack `a` has 5 numbers
or fewer, the medium and complex strategies hand the stack to `sort_small`
(a selection sort). For a constant `n` every class costs O(1) operations, so
the claimed class still holds, and this gives the shortest sequences: at most
2 operations for 3 numbers and 10 for 5 (the quicksort could need 5 and 14).

### Measured results

Average number of operations on random inputs, checked with `checker_linux`:

| Strategy | 100 numbers | 500 numbers |
|---|---|---|
| `--simple` | ~1480 | — |
| `--medium` | ~590 | ~5085 |
| `--complex` | ~755 | ~5570 |
| `--adaptive` | ~695 | ~5220 |

## Tests for the evaluation

All commands are run from the root of the repository, after `make`.
`checker_linux` is the checker provided with the subject.

### 100 random numbers

Count the operations and verify the result:

```sh
ARG=$(shuf -i 0-9999 -n 100 | tr '\n' ' ')
./push_swap $ARG | wc -l
./push_swap $ARG | ./checker_linux $ARG
```

Expected: `OK`, with fewer than 2000 operations (minimum), 1500 (good) or
700 (excellent).

The same 100 numbers with each strategy:

```sh
ARG=$(shuf -i 0-9999 -n 100 | tr '\n' ' ')
for s in --simple --medium --complex --adaptive; do
	printf "%-11s %5s ops  " $s $(./push_swap $s $ARG | wc -l)
	./push_swap $s $ARG | ./checker_linux $ARG
done
```

Example output:

```
--simple     1361 ops  OK
--medium      567 ops  OK
--complex     772 ops  OK
--adaptive    772 ops  OK
```

100 different lists of 100 numbers (average, worst case and number of
failures):

```sh
max=0; sum=0; ko=0
for i in $(seq 100); do
	ARG=$(shuf -i 0-9999 -n 100 | tr '\n' ' ')
	n=$(./push_swap $ARG | wc -l)
	[ "$(./push_swap $ARG | ./checker_linux $ARG)" = "OK" ] || ko=$((ko+1))
	sum=$((sum+n)); [ $n -gt $max ] && max=$n
done
echo "avg: $((sum/100))  max: $max  KO: $ko"
```

Example output: `avg: 663  max: 781  KO: 0`

### 500 random numbers

```sh
ARG=$(shuf -i 0-9999 -n 500 | tr '\n' ' ')
./push_swap $ARG | wc -l
./push_swap $ARG | ./checker_linux $ARG
```

Expected: `OK`, with fewer than 12000 operations (minimum), 8000 (good) or
5500 (excellent).

### Benchmark mode

Hide the operations and show only the report (it goes to the standard error):

```sh
ARG=$(shuf -i 0-9999 -n 100 | tr '\n' ' ')
./push_swap --bench $ARG > /dev/null
```

Check the operations and keep the report in a file:

```sh
./push_swap --bench $ARG 2> bench.txt | ./checker_linux $ARG
cat bench.txt
```

### Disorder regimes of the adaptive strategy

```sh
# already sorted: disorder 0.00%, prints nothing
ARG=$(seq 1 100 | tr '\n' ' '); ./push_swap $ARG | wc -l

# fully reversed: disorder 100.00%, uses the O(n log n) strategy
ARG=$(seq 100 -1 1 | tr '\n' ' ')
./push_swap --bench $ARG 2>&1 > /dev/null | head -2
./push_swap $ARG | ./checker_linux $ARG
```

### Small inputs

```sh
./push_swap 42                  # nothing
./push_swap 1 2 3               # nothing
./push_swap 2 1 3               # sa
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker_linux $ARG   # 9 operations
ARG="5 4 3 2 1"; ./push_swap --simple $ARG | ./checker_linux $ARG
```

### Error handling

Each of these prints `Error` on the standard error:

```sh
./push_swap --adaptive 0 one 2 3     # not an integer
./push_swap --simple 3 2 3           # duplicate
./push_swap 2147483648               # bigger than INT_MAX
./push_swap -2147483649              # smaller than INT_MIN
./push_swap 1 "" 2                   # empty argument
./push_swap --unknown 2 1            # unknown option
```

These are valid and print nothing but the operations:

```sh
./push_swap -2147483648 2147483647   # limits of int, already sorted
./push_swap                          # no arguments
```

### Norm, forbidden functions and relink

```sh
norminette
nm -u push_swap | grep " U " | grep -v "__"   # only write, malloc, free
make && make                         # the second make does nothing
```

## Contributions

- **lurodri2**: argument parsing and error handling, stack structure and the
  eleven operations, strategy flags, disorder metric, `--bench` report, simple
  algorithm, adaptive dispatcher.
- **gvillela**: medium algorithm (chunk sort) and complex algorithm
  (quicksort).

Both learners reviewed and tested the whole code base together.

## Resources

- The push_swap subject (version 1.2).
- [Big O notation](https://en.wikipedia.org/wiki/Big_O_notation)
- [Inversion (discrete mathematics)](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics)) — the idea behind the disorder metric.
- [Selection sort](https://en.wikipedia.org/wiki/Selection_sort)
- [Bucket sort](https://en.wikipedia.org/wiki/Bucket_sort)
- [Quicksort](https://en.wikipedia.org/wiki/Quicksort)

### Use of AI

Claude (Anthropic), through Claude Code, was used for the following tasks:

- **Integration of the complex algorithm:** the quicksort written by gvillela
  used different type and function names. The AI renamed them to match this
  project (`t_info`, `pa`, `rb`, ...) without changing the algorithm.
- **Norm:** fixing formatting errors reported by `norminette`, and splitting
  `print_bench` into two functions to respect the 25-line limit.
- **Testing:** running randomized tests against `checker_linux` and a memory
  check with AddressSanitizer.
- **Review:** comparing the project with the subject to list what was missing.
- **Documentation:** writing the first draft of this README, which we then
  reviewed.

The design of the algorithms and the choice of strategies are our own.
