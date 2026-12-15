*This project has been created as part of the 42 curriculum by hel-idry, khafouz.*

# push_swap

## Description

**push_swap** sorts a list of integers using two stacks (`a` and `b`) and a
limited set of 11 operations (`sa sb ss pa pb ra rb rr rra rrb rrr`). The program
prints, on standard output, a list of operations that sorts stack `a` in
ascending order (smallest number on top), trying to use as few operations as
possible.

The goal of the project is to discover algorithmic complexity in a concrete way:
the cost of an algorithm is measured here in **number of Push_swap operations
generated**, not in CPU time.

The binary embeds four strategies and can pick one at runtime:

| Flag         | Strategy                              | Complexity (in operations) |
|--------------|---------------------------------------|----------------------------|
| `--simple`   | Selection sort                        | O(n²)                      |
| `--medium`   | Chunk-based sort (√n chunks)          | O(n√n)                     |
| `--complex`  | Radix sort (LSD, base 2)              | O(n log n)                 |
| `--adaptive` | Chooses one of the above by disorder  | depends on the regime      |

`--adaptive` is the default when no strategy flag is given.
An optional `--bench` flag prints statistics on `stderr`.

A bonus `checker` program is also provided. It reads the operations on
standard input, applies them to the given stack and prints `OK` or `KO`.

## Instructions

### Compilation

```bash
make          # builds ./push_swap
make bonus    # builds ./checker
make clean    # removes object files
make fclean   # removes object files and binaries
make re       # fclean + all
```

Compiled with `cc -Wall -Wextra -Werror`.

### Usage

```bash
./push_swap [strategy] [--bench] <list of integers>
```

Arguments can be separate (`./push_swap 3 2 1`) or quoted
(`./push_swap "3 2 1"`). Flags can be placed anywhere in the argument list.

```bash
$> ./push_swap 2 1 3 6 5 8
$> ./push_swap --simple 5 4 3 2 1
$> ARG="4 67 3 87 23"; ./push_swap --complex $ARG | ./checker_linux $ARG
OK
$> ARG=$(shuf -i 0-9999 -n 500 | tr '\n' ' '); ./push_swap $ARG | wc -l
```

Benchmark mode (output goes to `stderr`, operations stay on `stdout`):

```bash
$> ./push_swap --bench --adaptive 4 67 3 87 23 > /dev/null
[bench] disorder:  40.00%
[bench] strategy:  Adaptive / O(n√n)
[bench] total_ops:  15
[bench] sa:  0  sb:  0  ss:  0  pa:  5  pb:  5
[bench] ra:  4  rb:  0  rr:  0  rra:  1  rrb:  0  rrr:  0
```

Errors (non-integer, out of `int` range, duplicates, two strategy flags,
`--bench` given twice) print `Error` followed by a newline on `stderr`.
With no argument the program prints nothing.

### Checker (bonus)

```bash
$> printf "rra\npb\nsa\nrra\npa\n" | ./checker 3 2 1 0
OK
```

It prints `OK` if stack `a` is sorted and `b` is empty, `KO` otherwise, and
`Error` on `stderr` for invalid arguments or unknown instructions.

## Algorithms

All algorithms work on a linked list. Before sorting, every number is replaced
by its **rank** (`index`, from `0` to `n-1`, computed by counting how many values
are smaller). Ranks let us reason about values as a compact range and are used
by the medium and complex strategies.

### Disorder metric

The disorder is measured once, **before any move**:

```
disorder = (number of pairs i < j with a[i] > a[j]) / (total number of pairs)
```

It is `0` for a sorted stack and `1` for a stack sorted in reverse. A random
permutation has a disorder of about `0.5`. If the disorder is `0`, nothing is
printed (already sorted).

### Simple – selection sort, O(n²)

Repeat: find the minimum of `a`, rotate `a` with `ra` or `rra` (whichever is
shorter) until the minimum is on top, then `pb`. When `a` is empty, `pa` every
element back: `b` was filled in decreasing order, so `a` ends up ascending.

*Time (operations):* `n` pushes + `n` pops + at most `n/2` rotations per
extraction → at most `n²/2 + 2n` = **O(n²)**.
*Space:* O(1) extra (only the two stacks).

Why we keep it: when the input is almost sorted, the minimum is usually at or
near the top, so each extraction needs very few rotations and the real cost
gets close to `2n`.

### Medium – chunk sort, O(n√n)

1. Split the ranks into about `√n` chunks of equal size (smallest chunk first).
2. For each chunk, scan `a`: if the top element belongs to the current chunk
   `pb`, otherwise `ra`. After this, `b` holds the chunks stacked in ascending
   order, the biggest chunk on top.
3. While `b` is not empty, find the maximum of `b`, bring it to the top with
   `rb` or `rrb` (shortest direction) and `pa`.

*Time (operations):* the push phase makes `√n` passes over `a`, each costing at
most `n` moves → O(n√n). In the pull-back phase the maximum always lies in the
top-most remaining chunk, so it is at distance O(√n) from an end of `b`, which
costs O(√n) per element → O(n√n). Total **O(n√n)**.
*Space:* O(1) extra.

### Complex – radix sort (LSD, base 2), O(n log n)

Sort the **ranks** bit by bit, from the least significant bit to the most
significant. For each bit: look at the top of `a`; if the bit is `0`, `pb`,
otherwise `ra`; after `n` elements, `pa` everything back. Each stable pass
orders the elements by one more bit.

The number of passes is `⌈log₂ n⌉` (number of bits needed for the ranks), and
each pass costs at most `n` (push or rotate) + `n` (pop back) operations, so
**O(n log n)**. Using ranks instead of raw values guarantees that negative
numbers and large values are handled and that the number of passes depends only
on `n`.
*Space:* O(1) extra stack space (one rank bit is derived per pass).

The cost does not depend on the input order, which is exactly what we want for
highly disordered inputs: it is a predictable upper bound.

### Adaptive – choose by disorder

| Disorder              | Strategy used | Complexity target |
|-----------------------|---------------|-------------------|
| `< 0.2`               | Simple        | O(n²)             |
| `0.2 ≤ d < 0.5`       | Medium        | O(n√n)            |
| `≥ 0.5`               | Complex       | O(n log n)        |

Stacks of 5 elements or fewer always use the simple strategy.

**Rationale for the thresholds** (the values come from the subject):

- *Below 0.2* the stack is mostly in order, so selection sort needs very few
  rotations; its quadratic worst case almost never occurs.
- *Between 0.2 and 0.5* the stack is partly sorted. The chunk strategy has a
  cost that is stable and much smaller than quadratic, without the fixed
  overhead of several radix passes.
- *From 0.5* (which includes every random permutation, whose expected disorder
  is 0.5) the input is too messy to exploit; we use the radix sort, whose cost
  is bounded by O(n log n) whatever the order.

**Space:** the three regimes all use O(1) extra memory beyond the stacks
themselves (O(n) for the stacks and the rank array).

## Performance

Measured with random permutations and verified with the provided checker:

| Mode                  | 100 numbers (avg / max) | 500 numbers (avg / max) |
|-----------------------|-------------------------|-------------------------|
| default (`--adaptive`)| ~975 / 1084             | ~7650 / ~8570           |
| `--medium`            | ~840 / ~900             | ~8400 / ~8600           |
| `--complex`           | 1084 / 1084             | 6784 / 6784             |
| `--simple`            | ~1460 / ~1580           | ~32500 / ~34000         |

The subject's thresholds apply to the default behaviour: under 2000 operations
for 100 numbers and under 12000 for 500 numbers are validated with a wide
margin. (`--simple` is only meant to be forced, and is expected to be much
slower on large random inputs.)

## Project structure

```
push_swap.c / push_swap.h   main, data structures
parsing/                    argument checks, flags, splitting, atoi, duplicates
list/                       linked list helpers
operations/                 sa sb ss pa pb ra rb rr rra rrb rrr
sorting/                    simple, medium, complex (radix), adaptive, helpers
bench/                      disorder computation and --bench output
ft_printf/                  our own printf (writes on a given fd)
bonus/                      checker + get_next_line
```

## Contributions

- **hel-idry**: argument parsing and error handling, flags, ranking
  (indexation), radix sort (complex), benchmark display, the bonus checker,
  Makefile, performance tests.
- **khafouz**: linked list and stack operations (`sa sb ss pa pb ra rb rr rra
  rrb rrr`), selection sort (simple), chunk sort (medium), adaptive strategy
  selection, disorder computation.

Both learners reviewed all the code together and can explain every algorithm.

## Resources

- Big-O notation: https://en.wikipedia.org/wiki/Big_O_notation
- Selection sort: https://en.wikipedia.org/wiki/Selection_sort
- Radix sort: https://en.wikipedia.org/wiki/Radix_sort
- Inversions in a permutation (basis of the disorder metric):
  https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics)
- Sorting algorithms overview: https://en.wikipedia.org/wiki/Sorting_algorithm
- D. E. Knuth, *The Art of Computer Programming, Vol. 3: Sorting and Searching*.
- The project subject (`en.subject.pdf`).

### Use of AI

AI was used as a **learning aid** to help us understand the concepts: Big-O
notation, how radix sort and chunk-based approaches map onto the two-stack model,
and what the disorder metric measures. It was also used to review our work and
suggest ways to test it. The code was written by us, and we tested and
understood everything that is in the repository.
