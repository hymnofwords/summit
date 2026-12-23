## The 60-second version

A search can spend most of its time finishing choices that could never work. **What can you prove before you reach a leaf?** Cut a branch once you can rule it out. Try the most constrained choices early to expose dead ends sooner. If choices split into two halves whose results are cheap to combine, enumerate the halves separately. The saving depends on the input and on the work needed at each step.

- **Feasibility** rules out a branch with no legal completion. A **bound** rules out a branch that cannot improve the answer. **Symmetry** lets you avoid equivalent choices when they represent the same answer ([[SRC-07.01]]).
- To minimise, prune when a lower bound on the final cost is at least your best cost. To maximise, prune when an upper bound is at most your best score. If you must count all optimal solutions, keep branches that can tie ([[SRC-07.01]]).
- When many branches reach the same state, store the number of completions for that state. Reuse it only if the state captures everything that affects future choices ([[SRC-07.01]]).
- Reordering a complete search preserves the set of solutions but may change which one you see first. At every call count the options of each open decision, return at once if one has none, and branch on the one with the fewest ([[SRC-07.02]]).
- Try the most promising option first when you optimise or stop at the first or second solution; the order of options is irrelevant when you count every solution ([[SRC-07.02]]).
- On a four-neighbour grid, a walk of `L` moves needs at least `dist` moves to reach `T`, and `L - dist` must be even. Check parity once at the start, distance at every square. The true distance around walls (one breadth-first search) is a stronger bound than the Manhattan distance ([[SRC-07.03]]).
- For the longest walk, the squares the head can still reach bound the walk. Flood-fill from the head; with at most 64 squares a bit mask makes it a few shifts, guarded at the edge columns. Skip vertical shifts when the width is 64 ([[SRC-07.03]]).
- A heuristic is an estimate of the cost to go. It must never exceed the truth (admissible). Build one by solving a relaxed version of the problem exactly ([[SRC-07.04]]).
- Iterative deepening raises the limit to the smallest total that was cut off, finds a cheapest answer and uses little memory. The short loop assumes a solution exists. Test puzzle parity first or handle a fully exhausted search ([[SRC-07.04]]).
- Meet in the middle: split into two halves that do not interact, list what each can produce, sort one list and look up the partners of the other. `2^n` becomes about `2^(n/2)` ([[SRC-07.05]]).
- Build sorted sum lists by merging, check both neighbours of the wanted value, start every list with the empty choice, use `long long`, and count runs of equal values as products ([[SRC-07.05]]).

## Use this when

**A backtracking search is correct but too slow**, and you can say what the best remaining answer could be ([[SRC-07.01]]).

**A puzzle or constraint problem has decisions with different numbers of options**, such as sudoku cells, exact cover or scheduling ([[SRC-07.02]]).

**The problem is a walk or path on a small grid** and asks for a count, a longest length or an exact length ([[SRC-07.03]]).

**You can estimate the distance to the goal** cheaply: sliding puzzles, shortest tours with small `n`, any search with a limit on cost ([[SRC-07.04]]).

**Can you combine two smaller searches cheaply?** With 40 independent yes-or-no choices, two lists of about a million sums each may fit. Trying every pair across the lists would bring back the original trillion combinations ([[SRC-07.05]]).

**Not this article:**
- Basic recursion, N-queens and the first pruning rules: [[SRC-04]].
- Meet in the middle in full, with counting and uneven splits: [[SRC-09]].
- Problems where a table over states fits in memory: [[DP-01]].
- Shortest paths when the walk may repeat squares: [[GR-01]].

## When you're stuck on a problem like this

Walk down these seven checks in order. Stop at the first line that exposes the bug.

1. **Is the estimate safe?** Compare the answer with a plain search on small inputs. A bound that is too large cuts the optimum ([[SRC-07.01]], [[SRC-07.04]]).
2. **Did you reset the best answer?** An old value of `best` can prune the winning branch of the next test case ([[SRC-07.01]]).
3. **Does every valid completion count?** A worse score can still add to the count. Discard symmetric choices only if they represent the same answer or you account for their multiplicity ([[SRC-07.01]]).
4. **Do you recount the options at every call?** A count made once at the start is stale after the first choice ([[SRC-07.02]]).
5. **Does the undo step restore the same cell you set?** With a dynamic order, keep the chosen cell in a local variable ([[SRC-07.02]]).
6. **Are the mask shifts safe?** Guard horizontal shifts at the board edge, and skip vertical shifts when the width is 64 ([[SRC-07.03]]).
7. **Does the half-and-half version start each list with the empty choice, check both neighbours, and use 64-bit sums?** ([[SRC-07.05]])

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Cut a minimisation | `if (cost + lowerBound >= best) return;` |
| Cut a maximisation | `if (size + upperBound <= best) return;` |
| Range test for `k` distinct numbers from `next..M` | smallest sum `k*next + k*(k-1)/2`, largest `k*M - k*(k-1)/2` |
| Pick the most constrained decision | scan open decisions, keep the smallest option count, stop at 0 or 1 |
| Can a walk of `L` moves reach `T`? | `dist <= left && (left - dist) % 2 == 0` |
| Flood fill in a 64-bit mask | horizontal shifts use edge masks; add vertical shifts only when `w < 64` |
| Iterative deepening | raise the limit to the smallest total that was cut; stop when the estimate reaches 0 |
| Sorted subset sums | start with `{0}`; merge the list with the list shifted by `x` |
| Nearest partner in a sorted list | binary search, then test the entry found and the one before it |
| Count equal values in a sorted list | `firstAtLeast(x + 1) - firstAtLeast(x)` |

**Numbers to remember.** `2^20` is about `10^6`, `2^30` about `10^9`, `2^36` about `6.9 · 10^10`, `2^44` about `1.8 · 10^13`. Halves of 18 numbers give 262,144 sums each, halves of 22 give 4.2 million (32 MiB per list as eight-byte `long long`). Self-avoiding walks on a square grid grow like `2.6^n`. Half of all arrangements of the eight puzzle cannot be solved.

**The three most common bugs.** A bound that is too optimistic in the wrong direction. A `best` or a `seen` table that is not reset between cases or after a branch. A 32-bit sum in a meet-in-the-middle count.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise a bound against the best answer so far (01), choosing the most constrained cell first (02), a grid walk with a reachability bound (03) and splitting a four-part sum into two pair lists (04).

**Run your code locally.** Open `learn/work/SRC-07/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Fewest guards

Read `n` (`1 ≤ n ≤ 30`) and `m` (`0 ≤ m ≤ n(n - 1)/2`), then `m` roads, each given as two different junctions `u v` (`1 ≤ u, v ≤ n`); no pair is listed twice. A guard stands at a junction and watches every road that ends there. Print the fewest guards needed to watch every road.

**Sample input**

```input
5 5
1 2
2 3
3 4
4 5
5 1

```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 01</summary>

Search over the junctions that still have unwatched roads. Take the one with the most roads left, `v`. Either `v` is a guard, or it is not and then every neighbour of `v` must be a guard (or a road at `v` would be unwatched). That gives two branches. For the bound, one guard watches at most `d` of the roads left, where `d` is the largest number of roads at one junction, so at least `ceil(roads left / d)` more guards are needed: cut when `used + ceil(roads left / d) >= best`. Start `best` at `n`. Check on the sample: five roads in a cycle, each guard watches two of them, so at least three guards, and three suffice.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — One junction and no roads

```input
1 0

```

```output
0
```

**Test 2** — A star: one junction joined to the other 29

Place one guard at the centre. Every road touches that junction. Zero guards cannot watch even the first road.

**Test 3** — Every pair of the 30 junctions joined by a road

The local checker supplies all 435 roads. Leaving any two junctions unguarded would leave the road between them unwatched. One unguarded junction is safe, so the answer is `29`.

**Test 4** — A random town of 30 junctions and 124 roads

Expected output for the fixed local case is `21`. The complete road list is in the checker.

</details>

#### 02 · Little sudoku

Read six lines of six characters. Each character is a digit from `1` to `6` or a dot for an empty cell. A board is **complete** when every row, every column and every box (two rows by three columns, six boxes in all) holds each of the digits `1` to `6` exactly once. Print the number of ways to fill the dots to make a complete board, but print `1000` if there are 1000 or more. If the given digits already break a rule, print `0`.

**Sample input**

```input
65....
2..615
1.5...
4..15.
316524
542.61
```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 02</summary>

Keep three arrays of bit masks, one for the digits used in each row, column and box. A digit can go into a cell if its bit is clear in all three masks. At every call, scan all empty cells and take the one with the fewest free digits. If some cell has none, return at once: that is what makes the last test fast, where the clash is at the very end and a reading-order search would explore millions of boards first. Stop as soon as the counter reaches 1000. Remember to check the given digits against each other before the search: a repeated digit means the answer is 0.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A complete valid board, nothing to fill

```input
123456
456123
231564
564231
312645
645312
```

```output
1
```

**Test 2** — A board with a 1 at the top of the first column and another 1 three rows below, which breaks a rule

```input
1.....
......
......
1.....
......
......
```

```output
0
```

**Test 3** — An empty board, far more than 1000 completions

```input
......
......
......
......
......
......
```

```output
1000
```

**Test 4** — A board with a contradiction at the very end: the last cell of the bottom row has no digit left

```input
......
......
......
......
12345.
.....6
```

```output
0
```

</details>

#### 03 · Scenic route

Read `h` and `w` (`1 ≤ h, w ≤ 6`, `h · w ≥ 2`), then `h` lines of `w` characters: `.` is an open square, `#` a wall, `S` the start and `T` the target (one of each). A walk moves one square at a time up, down, left or right, never enters a wall and never enters a square twice. The walk ends the moment it reaches `T`. Print the largest number of moves of such a walk, or `-1` if `T` cannot be reached.

**Sample input**

```input
3 3
S..
...
..T
```

**Sample output**

```output
8
```

<details class="spoiler">
<summary>Hint for 03</summary>

Depth-first search with a `used` table, updating `best` whenever the walk reaches `T`. Before the loop at each square, flood-fill the squares the head can still reach through unused squares. If `T` is not among them, return. If `steps + reachable <= best`, return: the walk cannot visit more squares than it can reach. On the sample the walk can visit all nine squares, so the best is 8 moves, and the bound stops every shorter attempt once that is found. The empty 6 by 6 board is the slow test: without the flood-fill bound the search wanders through millions of walks.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — Start and target next to each other on a board of two squares

```input
1 2
ST
```

```output
1
```

**Test 2** — The target is walled in, so the answer is `-1`

```input
3 3
S#.
#.#
..T
```

```output
-1
```

**Test 3** — A 2 by 2 board, where the walk cannot pass through `T` to reach more squares

```input
2 2
S.
.T
```

```output
2
```

**Test 4** — The empty 6 by 6 board with `S` and `T` in opposite corners

```input
6 6
S.....
......
......
......
......
.....T
```

```output
34
```

</details>

#### 04 · Four lists in a range

Read `n` (`1 ≤ n ≤ 1500`), `lo` and `hi` (`-4·10^9 ≤ lo ≤ hi ≤ 4·10^9`), then four lines `A`, `B`, `C`, `D` of `n` integers each (absolute values at most `10^9`). Count the quadruples `(i, j, k, l)` with `lo ≤ A[i] + B[j] + C[k] + D[l] ≤ hi`. Print the count.

**Sample input**

```input
2 -1 1
1 2
-1 0
-2 3
0 -1
```

**Sample output**

```output
4
```

<details class="spoiler">
<summary>Hint for 04</summary>

Four loops are `n^4`, far too many. Split the sum in two: all `A[i] + B[j]` form one list of `n^2` numbers, all `C[k] + D[l]` another. Sort the second list. For each sum `s` of the first list, the partners are the sums `t` with `lo - s ≤ t ≤ hi - s`: their number is the position of the first entry above `hi - s` minus the position of the first entry at least `lo - s`, two binary searches. The count can reach `n^4`, about `5 · 10^12`, so use `long long` for the sums and for the total. On the sample the pair sums are `0 1 1 2` and `-2 -3 3 2`; pairs with total in `-1..1` number 4.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — One number in each list, with `lo = hi = 0` and the numbers cancelling

```input
1 0 0
5
-5
7
-7
```

```output
1
```

**Test 2** — Four lists of 1000 zeros with `lo = hi = 0`, so every quadruple counts (the answer is `10^12`)

Each of four independent choices has 1,000 positions. Equal values still come from different positions, so the output is `1000000000000`. The checker supplies the four lists.

**Test 3** — Three numbers per list, two of size `±10^9` and one small, with the widest range, so every one of the 81 quadruples counts

```input
3 -4000000000 4000000000
1000000000 -1000000000 7
1000000000 -1000000000 8
1000000000 -1000000000 9
1000000000 -1000000000 10
```

```output
81
```

**Test 4** — A big input, four lists of 1500 random numbers and the range `-10^9 .. 10^9`

Expected output for the fixed local case is `3046747857057`. The checker stores the 6,000 input values. This result needs a 64-bit counter.

</details>
