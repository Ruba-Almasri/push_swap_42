*This project has been created as part of the 42 curriculum by rualmasr, rawabdal.*

# push_swap

## Description

`push_swap` is an algorithmic sorting project in C from the 42 curriculum that sorts a stack of integers using two stacks (`a` and `b`) and a restricted set of stack operations while minimizing the total number of moves.

The program parses and validates integer inputs (rejecting non-integers, out-of-range `int` values, duplicates, and malformed or conflicting flags), assigns normalized rank indices (`0` to `n - 1`), computes an initial disorder metric, and executes a chosen or adaptive sorting strategy. It supports strategy flags (`--simple`, `--medium`, `--complex`, `--adaptive`) as well as a `--bench` mode that outputs disorder percentage, selected strategy, total operation count, and individual operation frequencies to `stderr`.

## Instructions

### Compilation

Compile the project from the root of the repository using `make`:

```bash
make
```

Available `Makefile` rules:

* `make` / `make all` — Compile the `push_swap` executable.
* `make clean` — Remove object files (`.o`).
* `make fclean` — Remove object files and the `push_swap` binary.
* `make re` — Rebuild the project from scratch.

### Execution

Run `push_swap` with a list of integers passed as separate arguments or within a single quoted string:

```bash
./push_swap 4 67 3 87 23
./push_swap "4 67 3 87 23"
```

Optional flags (placed before the integer list):

* `--simple` — Run the **Greedy Insertion Sort** (`SIMPLE`) algorithm ($O(n^2)$).
* `--medium` — Run the **Chunk / Bucket Sort** (`MEDIUM`) algorithm ($O(n\sqrt{n})$).
* `--complex` — Run the **Bottom-Up Merge Sort** (`COMPLEX`) algorithm ($O(n \log n)$).
* `--adaptive` — Automatically select the sorting algorithm based on input disorder (`ADAPTIVE`, default).
* `--bench` — Output benchmark metrics (`disorder`, `strategy`, `total_ops`, and per-operation counts) to `stderr`.

Example with flags and `checker_linux`:

```bash
ARG="4 67 3 87 23"; ./push_swap --adaptive --bench $ARG | ./checker_linux $ARG
```

If an error occurs (invalid characters, integer overflow, duplicate numbers, empty strings, or invalid/repeated flags), `push_swap` writes `Error\n` to `stderr` and exits with status `1`.

## Algorithms & Justification

### Indexing & Disorder Calculation

Before executing any sorting routine, each element in stack `a` is assigned a normalized rank index from `0` (smallest) to `n - 1` (largest) via `_index()`. Working with normalized indices simplifies range partitioning and target positioning regardless of negative values or large integer gaps.

Next, `calc_disorder()` quantifies how unsorted stack `a` is by counting every inverted pair $(i, j)$ where $i < j$ and $\text{stack}[i] > \text{stack}[j]$, then dividing by the maximum number of possible pairs $\frac{n(n-1)}{2}$:

$$
\text{disorder} = \frac{\text{mistakes}}{\frac{n(n-1)}{2}}
$$

This produces a normalized ratio in $[0.0, 1.0]$ (formatted as a percentage in `--bench`), providing an objective basis for adaptive strategy selection.

* **How it works:** Implemented in `sort_simple.c` and `sort_simple_helper.c` using a **Greedy Insertion Sort** approach. Stacks of size 2 or 3 are handled directly with minimal swaps and rotations (`sort_three_in_a`). For larger lists in simple mode, elements beyond the last 3 are pushed to stack `b` (`pb`), the remaining 3 elements in `a` are sorted, and elements from `b` are reinserted one by one into their exact sorted slot in `a` (`find_target_pos_in_a`) by greedily picking the node with the lowest combined rotation cost (`count_rotations_to_top`). A final rotation brings index `0` to the top of `a`.
* **Justification:** Greedy cost-based insertion is straightforward to reason about and incurs minimal overhead on very small inputs or nearly sorted lists where quadratic behavior remains negligible.


* **How it works:** Implemented in `sort_medium.c` and `sort_medium_helper.c` using a **Chunk / Bucket Sort** strategy. The algorithm divides the normalized index range `[0, n - 1]` into chunks/buckets of size $\approx \lceil\sqrt{n}\rceil$ (`get_chunk_size`). It scans stack `a` for elements belonging to the current chunk `[min, min + step - 1]`, rotates the closest match to the top (`move_top_a` using `ra` or `rra`), and pushes it to `b` (`pb`). Once all chunks are transferred to `b`, `push_back_max()` repeatedly locates the maximum index in `b`, rotates it to the top via the shortest path (`rb` or `rrb`), and pushes it back to `a` (`pa`).
* **Justification:** Grouping elements into $\sqrt{n}$ chunks constrains search and rotation distances to $\sqrt{n}$-sized windows across $n$ elements, delivering predictable $O(n\sqrt{n})$ scaling that bridges simple insertion and full logarithmic sorting.


* **How it works:** Implemented in `sort_complex.c` using an iterative **Bottom-Up Merge Sort**. Very small stacks ($n < 6$) are delegated to **Greedy Insertion Sort** (`sort_simple()`). For larger stacks, half the elements are pushed to stack `b` (`pb`), and a bottom-up merge process runs across doubling run lengths $w = 1, 2, 4, \dots < n$. During each pass, pairs of sorted runs from `a` and `b` are merged (`merge()` and `take()`) into alternating destination stacks (`to_a`) using `ra`, `rb`, `pa`, and `pb`.
* **Justification:** Doubling sorted run widths on every pass requires $\lceil \log_2 n \rceil$ passes over $n$ elements, achieving $O(n \log n)$ asymptotic efficiency suited for large and heavily scrambled inputs.

### 4. Adaptive Strategy — Disorder-Based Dispatch (`--adaptive`, default)

* **How it works:** Implemented in `adaptive.c`. It inspects the measured `disorder` ratio and dispatches to the corresponding sorting algorithm:
  * `disorder < 0.2` $\rightarrow$ **Greedy Insertion Sort** (`sort_simple`, `"ADAPTIVE / O(n^2)"`)
  * `0.2 <= disorder < 0.5` $\rightarrow$ **Chunk Sort** (`sort_medium`, `"ADAPTIVE / O(n√n)"`)
  * `disorder >= 0.5` $\rightarrow$ **Merge Sort** (`sort_complex`, `"ADAPTIVE / O(nlogn)"`)
* **Justification:** Matching the algorithm's complexity class to the input's actual disorder avoids unnecessary setup on nearly ordered stacks while guaranteeing scalable performance on randomized datasets.

## Team Contributions

* **`rualmasr`:** Handled core program architecture, build configuration (`Makefile` and header definitions), input parsing and validation, CLI flag management, indexing, disorder calculation, and the Greedy Insertion Sort (`simple`), Chunk / Bucket Sort (`medium`), and adaptive sorting strategies.
* **`rawabdal`:** Implemented all stack manipulation operations (`push`, `swap`, `rotate`, and `reverse rotate`), the benchmarking initialization and reporting system, and the Bottom-Up Merge Sort (`complex`) strategy.

## Resources & AI Usage

### Classic References

* 42 `push_swap` subject
* [Push Swap Easy Algorithm — Medium](https://medium.com/@Selbouka/push-swap-easy-algorithm-56fd19bf2ee8)
* [42 Cursus Guide — `push_swap`](https://42-cursus.gitbook.io/guide/2-rank-02/push_swap)
* [Merge Sort — GeeksforGeeks](https://www.geeksforgeeks.org/dsa/merge-sort/)
* [Understanding Time Complexity — GeeksforGeeks](https://www.geeksforgeeks.org/dsa/understanding-time-complexity-simple-examples/)

### Use of AI

* AI tools were used for clarifying concepts and helping with simple tasks during the project, such as explaining sorting concepts and time complexity, and assisting with basic formatting and wording in this `README.md`. All code and core logic were written, integrated, and tested locally by the team.