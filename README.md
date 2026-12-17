*This activity has been created as part of the 42 curriculum by amradwan, hdaya.*

# Push_swap

## Description

Push_swap is a sorting project written in C. Its goal is to sort a stack of unique integers in ascending order using two stacks (A and B) and a limited set of operations, while generating as few instructions as possible.

The project implements three sorting strategies and an adaptive mode that picks one of them according to the initial disorder of the input.

### Stack operations

| Operation | Description |
|---|---|
| `sa`, `sb`, `ss` | Swap the first two elements of A, B, or both |
| `pa`, `pb` | Push the top element from B to A, or from A to B |
| `ra`, `rb`, `rr` | Rotate A, B, or both (top goes to the bottom) |
| `rra`, `rrb`, `rrr` | Reverse rotate A, B, or both (bottom goes to the top) |

## Instructions

### Compilation

```bash
make
```

| Command | Description |
|---|---|
| `make` | Compile the project |
| `make clean` | Remove object files |
| `make fclean` | Remove object files, libraries and the executable |
| `make re` | Rebuild the project |

### Execution

```bash
./push_swap [--simple|--medium|--complex|--adaptive] [--bench] numbers
```

```bash
./push_swap 5 3 1 4 2
./push_swap --simple 5 3 1 4 2
./push_swap --medium --bench 5 3 1 4 2
./push_swap --complex --bench 5 3 1 4 2
./push_swap --adaptive --bench 5 3 1 4 2
```

Adaptive mode is the default when no strategy is given. The instructions are written to standard output. With `--bench`, benchmark information is written to standard error.

On invalid input (non-integer, overflow, duplicates, unknown flag) the program prints `Error` on standard error.

### Testing

```bash
chmod +x checker_linux
ARG=$(shuf -i 1-1000 -n 100)
./push_swap --adaptive --bench $ARG | ./checker_linux $ARG
./push_swap --adaptive $ARG | wc -l
```

The checker prints `OK` when the instructions sort the input.

## Algorithms and technical choices

### Stack implementation

Both stacks are arrays. Each stack stores its data, its current size and its capacity. The top of the stack is index 0. Arrays give direct access to any element by index, which makes searching and computing ranks simple.

### Disorder metric

Disorder is the ratio of inverted pairs to all possible pairs:

`disorder = (number of pairs i < j with a[i] > a[j]) / (n * (n - 1) / 2)`

It is 0 for a sorted stack and 1 for a stack in reverse order. It is computed once, before sorting, in O(n²) CPU time, which does not affect the number of generated operations.

### Simple strategy: selection sort, O(n²)

1. Find the index of the smallest element in A.
2. Bring it to the top with `ra` if it is in the first half, or `rra` if it is in the second half (the shortest direction).
3. `pb` it. Repeat until only 3 elements are left in A.
4. Sort those 3 directly with at most 2 operations (`ra` or `rra` to put the largest at the bottom, then `sa` if needed).
5. Push everything back with `pa`. Since the smallest element went first, A ends up in ascending order.

With this, 3 numbers take at most 2 operations and 5 numbers at most 10.

**Why:** it is simple, needs no preprocessing, and each element costs at most n/2 rotations. On an almost sorted input it is cheap enough, so it is used when disorder is low.

### Medium strategy: chunks, O(n√n)

1. Split the values into `k = ceil(√n)` chunks of `ceil(n / k)` consecutive ranks. The rank of a value is the number of values smaller than it across both stacks.
2. For each chunk, scan A once: if the top element belongs to the current chunk, `pb` it, otherwise `ra`. If the element belongs to the lower half of the chunk, also `rb`, so small values sink toward the bottom of B.
3. When A is empty, repeatedly find the maximum of B, bring it to the top with `rb` or `rrb` (shortest direction) and `pa` it. A is built in descending pushes, so it ends up ascending.

**Complexity (upper bound):** phase 1 scans A once per chunk: `k * n = n√n` operations at most. In phase 2, B is grouped by chunk, so the maximum is usually close to the top or the bottom of B, which costs about `√n` rotations per element: `n * √n` again. Total: O(n√n) operations. This is an operation-count estimate, not a strict worst-case proof.

**Why:** B is already roughly ordered by chunk, so finding the maximum in B costs few rotations. With about √n chunks, each element is moved a bounded number of times, which gives about O(n√n) operations: much better than O(n²) on medium disorder, without the overhead of radix sort.

### Complex strategy: LSD radix sort, O(n log n)

1. Use the rank of each value (0 to n-1, computed on the fly by counting the smaller values in both stacks) instead of the value itself, so negative numbers and large gaps are not a problem.
2. Let `bits` be the number of bits of `n - 1`. For each bit from the least significant:
   - for each element of A: if the bit is 0, `pb`; otherwise `ra`;
   - then go through B once: if the **next** bit is 1, `pa`; if it is 0, `rb` and keep it in B, because the next pass would push it there again. After the last bit, everything is pushed back with `pa`.
3. After the last bit, A is sorted.

**Why:** each pass is stable and costs at most about 2n operations (n for the scan, n for the push back), and there are only `log2(n)` passes. The number of operations depends on n and not on the initial order, so it is predictable on highly disordered inputs.

### Adaptive strategy

| Disorder | Strategy |
|---|---|
| below 20% | Simple |
| from 20% to below 50% | Medium |
| 50% or above | Complex |

An already sorted input (disorder 0) produces no instruction.

**Small inputs:** with 5 numbers or fewer, adaptive mode always uses the Simple strategy, whatever the disorder. At this size the asymptotic classes make no difference, and radix sort would use far more operations (up to 21 for 5 numbers). An explicit `--medium` or `--complex` flag still runs that strategy.

**Rationale for the thresholds:** the values 0.2 and 0.5 are the regime limits fixed by the subject. Each regime gets the strategy whose operation count matches its class: Simple O(n²) below 0.2, Medium O(n√n) from 0.2 to 0.5, Complex O(n log n) from 0.5. Radix sort is used for highly disordered input because its operation count does not depend on the initial order, while selection sort is kept for low disorder because it is the simplest and has no setup cost.

### Complexity summary (Push_swap operation model)

| Strategy | Time (operations) | Upper-bound argument |
|---|---|---|
| Simple | O(n²) | n selections, each costs at most n/2 rotations, plus n `pb` and n `pa` |
| Medium | O(n√n) | about √n chunk scans of n operations, then about √n rotations per element |
| Complex | O(n log n) | `ceil(log2 n)` passes, each at most 2n operations |
| Adaptive | one of the above | depends on the measured disorder |

### Space complexity

Stack A and stack B are arrays of capacity n, so the memory used is O(n). The three strategies use only O(1) extra memory (a few counters), and the operation counters are a fixed-size structure. The disorder computation also uses O(1) extra memory (time O(n²)).

The complexity classes refer to the number of generated Push_swap operations, not to the CPU cost of manipulating the arrays.

### Benchmark

With `--bench`, the program prints the initial disorder, the selected strategy, its theoretical complexity, the total number of operations and the counter of each operation.

Performance targets of the project (target values, not measured results):

| Performance | 100 random integers | 500 random integers |
|---|---|---|
| Minimum | < 2000 | < 12000 |
| Good | < 1500 | < 8000 |
| Excellent | < 700 | < 5500 |

## Team contributions

- **amradwan:** input parsing and validation (`parsing.c`), the stack operations (`swap.c`, `push.c`, `rotate.c`, `reverse_rotate.c`), the disorder metric (`disorder.c`), and the simple strategy (`simple_sort.c`).
- **hdaya:** the medium strategy (`medium_sort.c`), the complex strategy (`complex_sort.c`), the flag parsing (`flag.c`), the benchmark mode (`bench.c`), and the Makefile.
- **Both:** the adaptive strategy and its thresholds, testing with the checker, and writing this README.

Both learners understand and can explain all the algorithms and the whole code.

## Resources

- Push_swap subject: project requirements and operation rules
- [Selection sort](https://en.wikipedia.org/wiki/Selection_sort): minimum-element selection
- [Radix sort](https://en.wikipedia.org/wiki/Radix_sort): non-comparison sorting by digits or bits
- [GNU Make manual](https://www.gnu.org/software/make/manual/): compilation and Makefile rules
- [Valgrind documentation](https://valgrind.org/docs/manual/): memory testing

### AI usage

ChatGPT was used to assist with understanding stack operations and reviewing input validation and sorting logic. Claude (Anthropic) was used to test the program, to write the small-input sorting (`sort_three` in `simple_sort.c` and the size check in `run_sort.c`), to improve the radix sort (`push_back` in `complex_sort.c`) and to update the related parts of this README. The rest of the code was written by us.
