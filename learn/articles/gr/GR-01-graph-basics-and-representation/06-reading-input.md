---
id: GR-01.06
title: "Reading graph input correctly"
level: L3
hard: false
prereqs: [GR-01.02]
cues: ["reading a graph", "graph input format", "n and m then m edges", "0-indexed or 1-indexed nodes", "off by one in node numbers", "multiple test cases", "clear between tests", "parent array input", "tree given as n minus one edges", "adjacency matrix as strings", "fast input", "scanf and cin with sync", "grid as input", "edge cases n equals 1", "m equals 0", "sum of n over all tests", "array size n plus one"]
---

> [!story] The registration desk
> Tomas works the desk at a conference. Visitors hand in forms, and the form says "Table 1" to "Table 12". His seating chart is a row of boxes, and the first box, he notices, is numbered 0. A visitor for Table 12 would go in box 12, which does not exist: there are twelve boxes, numbered 0 to 11. The first week he moves everyone one box to the left, and it works until a visitor for Table 1 is put in the box for Table 0. The second week he adds a spare box at the front that is never used, and then every table number is the box number. The third week a new conference starts, and the chart still has last week's names in it. Reading a graph is the same desk: numbers that start at 1, arrays that start at 0, and a chart that must be wiped between events.

Most graph bugs that are not in the algorithm are in the input. The graph is correct in the head and wrong in the array: a node off by one, an edge read twice, a test case that sees the last test's edges. This short article lists the input formats you will meet, the two ways to handle the numbering, and the habits that make multi-test input safe.

### The picture: a registration desk

> [!picture] Numbers on forms and boxes in a row
> The forms say 1 to `n`; the boxes say 0 to `n - 1`. One rule, applied everywhere, decides which number goes into which box.
>
> | At the desk | In the program |
> |---|---|
> | the number on the form | a node label in the input, usually `1..n` |
> | the row of boxes, numbered from 0 | an array: positions `0..size - 1` |
> | a spare box at the front, never used | an array of size `n + 1`; position 0 is empty |
> | moving every form one box left | subtracting 1 when reading: `--u; --v;` |
> | wiping the chart for the next event | clearing exactly the part used by the next test |
> | the whole input in one pass | reading `n`, `m`, then `m` pairs, once, in order |
> | forms for two events in the same pile | several test cases in one input; the sum of the sizes is bounded |

![Statement numbers 1 to 4 against array positions: an array of size n plus one with position zero unused, and an array of size n with one subtracted from every vertex label.](img/labels.svg)

The trace reads three small graphs from one input. For each it makes a fresh array of zeros, reads the edges, and reports the largest degree and how many nodes have it.

{{trace: GR-01/input.trace.md}}

Graph 2 has the loop `1-1`, which adds 2 to node 1's degree. Graph 3 has no edges: every degree is 0, so the largest degree is 0 and all four nodes have it. Each graph starts with a new array of zeros, so nothing from the graph before it survives.

### The idea in plain words

**Common input formats.**

1. *`n m`, then `m` lines `u v` (or `u v w`).* The standard form: edges listed one by one.
2. *`n`, then `n - 1` lines `u v`.* A tree, given as its edges ([[TR-01]]).
3. *`n`, then `n - 1` numbers `p_2 … p_n`.* A rooted tree as a parent array: node `i` hangs under `p_i`. Often `p_i < i`, which makes the depth of node `i` computable in one pass.
4. *`n` lines of `n` characters (or numbers).* An adjacency matrix, one row per line. Read each row as a string.
5. *`R` lines of `C` characters.* A grid. It is a graph by the neighbour function of [[GR-01.05]].
6. *`n` numbers `next_1 … next_n`.* A functional graph: each node has one outgoing edge.

**The numbering rule.** Pick one of two, and keep it for every number you read.

- *Spare box.* Make every array of size `n + 1` and use the labels as they are. Position 0 is unused. The code reads like the statement, and the loops run `for v = 1..n`.
- *Shift by one.* Read `u`, `v`, subtract 1, use arrays of size `n`. Loops run `0..n - 1`. Add 1 back only when printing a vertex label. Counts, weights and distances keep their original meaning.

The first is easier to get right in a hurry. The second is needed when the labels are used as bit positions or the structure forbids a spare position.

**Multiple test cases.** The input starts with `T`. For each case you read a graph, solve and print. Two rules keep it safe:

- Build the graph's arrays *inside* the loop (so they start empty), or clear exactly the part the case uses (`n + 1` entries, not the whole `10^5`-sized array, or the cost is `T × 10^5`).
- Check the statement's bound on the *sum* of `n` and `m` over the tests. It is what makes the total work small. A bound only on each test is no protection from a thousand tests of maximum size.

**Fast input.** For `m` up to `2 · 10^5` lines, `cin` with `ios::sync_with_stdio(false); cin.tie(nullptr);` is enough. `scanf` is also fast. Mixing `cin` and `scanf` after turning off the sync is a bug.

**Edge cases the tests always contain.**

- `n = 1` (no edge, or a loop).
- `m = 0` (all nodes isolated; some loops over edges never run).
- A loop `u = v`, when it is not forbidden.
- The same pair repeated.
- Two components, so that a search from node 1 does not see everything.
- The largest `n` and `m`, for the time limit.

### A tiny example by hand

The input `2`, then `3 2 / 1 2 / 2 3`, then `2 1 / 1 1`.

- `T = 2`. First graph: `n = 3`, `m = 2`. Array `degree` of size 4 (positions 0..3), all zeros. Edge `1 2`: `degree[1] = 1`, `degree[2] = 1`. Edge `2 3`: `degree[2] = 2`, `degree[3] = 1`. Largest degree 2, held by one node. Output `2 1`.
- Second graph: `n = 2`, `m = 1`. A new array of size 3. Edge `1 1`: both ends are node 1, so `degree[1] = 2`. Largest 2, one node. Output `2 1`.
- If the array had been kept from the first graph, `degree[1]` would start at 1 and end at 3, and the second answer would be wrong.

### The precise version

The reading function for the standard format. For an undirected graph it adds both directions; for a directed graph, only one.

{{code: GR-01/snippets.cpp region=read-graph}}

Rules to remember:

1. **Pick the numbering rule once.** Write it at the top of the program as a comment if you like.
2. **Read in the order of the input.** `n`, `m`, then the edges. If the statement gives `m` after the edges, or reads the queries after, follow the order literally.
3. **Declare per-test arrays inside the test loop,** or clear exactly `n + 1` entries.
4. **Use the** `sum` **bound,** not the per-test bound, to decide whether clearing and building are fast enough.
5. **A string row has no spaces.** Read matrix rows with `cin >> s`, not character by character with `cin >> c` unless you want to skip spaces.
6. **Print shifted numbers back** if you used the shift rule.

### Why it works

**In one breath.** Arrays are indexed by position, the statement by label, and a fixed correspondence between them means that every value is read and written at the same place.

**The full argument.** Let the labels be `1..n` and the correspondence be `label ↦ position`. With a spare box it is the identity `f(v) = v`, and with shifting it is `f(v) = v - 1`. A read-write pair is consistent if both go through the same `f`. The bugs are all inconsistencies: reading with `f(v) = v` and writing with `f(v) = v - 1`, or sizing an array for the shifted rule and indexing it with the identity (a write at `n` goes past the end of `n` entries).

For the multi-test loop, correctness is a statement about what each iteration may read. If iteration `t` reads only data it built itself (local arrays, or the `n + 1` entries it cleared), then its output depends on its own input alone, which is what the problem requires. Any entry not cleared could still hold iteration `t - 1`'s data, and breaks that.

The cost argument: clearing `n_t + 1` entries in test `t` costs `Σ (n_t + 1)`, which is at most the sum of `n` plus `T`, the allowed total. Clearing the whole `10^5`-sized array costs `T × 10^5`, which for `T = 10^4` tests is `10^9`.

**Check on the tiny example.** The second graph has `n = 2`, so it clears 3 entries (positions 0, 1, 2); the 4-entry array of the first graph could have been reused only if every entry were set back to 0.

### What it costs

Reading is `O(n + m)` per test, with a fast reader. Clearing the used part is `O(n)` per test. Storing a graph with `m = 2 · 10^5` as lists is half a million integers. Over `T` tests the total is bounded by the sum of the sizes, as long as nothing is sized by the *maximum* `n` in every test.

### Example problem E1: several graphs in one input

> **Problem.** The input has `T` graphs (`1 <= T <= 10^4`). Each starts with `n` and `m`, then `m` edges `u v` (loops and repeated pairs allowed). The sum of `n` over all graphs is at most `2 · 10^5`, and so is the sum of `m`. For each graph print the largest degree (a loop adds 2) and how many nodes have it.
>
> Sample input: `3`, then `3 2 / 1 2 / 2 3`, then `2 1 / 1 1`, then `4 0`. Sample output: `2 1`, `2 1`, `0 4`.

**Plan.**
1. **Read** `T`. Then loop over the tests.
2. **A fresh degree array** of size `n + 1` inside the loop.
3. **Count the degrees,** then take the maximum over `1..n` and count how many nodes have it.

{{code: GR-01/multi.teach.cpp region=solve}}

The program was compared with a brute-force program that stores the edge ends and, for every node, scans all the edges to count its ends. The random inputs have 1 to 5 graphs of up to 7 nodes and up to 9 edges, with the ends chosen freely so that loops and repeated pairs occur. The hand-made inputs include one graph with a single node and no edge, one with a single node and a loop, two graphs where the second has no edge, a mix of three graphs with loops and an empty graph, and a pair of graphs where one has only loops and the other is a triangle.

**Cost.** `O(sum of n + sum of m)`.

**Contest version.** One global array, and `fill(degree + 1, degree + n + 1, 0)` at the start of each test: it clears exactly what the test uses.

{{code: GR-01/multi.contest.cpp region=snippet}}

### Example problem E2: a rooted tree from its parent array

> **Problem.** A rooted tree has `n` nodes (`1 <= n <= 10^5`), node 1 is the root. The second line gives `p_2 … p_n`, where `p_i < i` is the parent of node `i`. Print three numbers: the number of leaves (nodes with no child), the height (the largest depth, with the root at depth 0), and the largest number of nodes on one level.
>
> Sample input: `7` and `1 1 2 2 3 3`. Sample output: `4 2 4`.

Nodes 4, 5, 6, 7 are leaves; the deepest nodes are at depth 2; and level 2 has four nodes.

**Plan.**
1. **Read the parents,** and store the children of each node as a list (`n + 1` entries; the root's parent is never read).
2. **The depth of** `i` **is the depth of its parent plus 1.** Because `p_i < i`, the parent's depth is already known when node `i` is read.
3. **One pass** over the nodes counts leaves, tracks the height, and counts how many nodes are at each depth.

{{code: GR-01/parents.teach.cpp region=solve}}

The program was compared with a brute-force program that, for each node, follows the parents up to the root to find its depth. The random inputs have 1 to 10 nodes, where each parent is the previous node (a path), the root (a star), or a random earlier node. The hand-made inputs include one node (an empty second line), two nodes, a chain of three, a star of three, a balanced tree on seven nodes, a path of six, a star of six, and a ten-node tree with levels of 1, 2, 3 and 4 nodes.

**Cost.** `O(n)`.

**Contest version.** No lists are needed: keep the number of children per node, the depth, and a count per depth.

{{code: GR-01/parents.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] The desk has one clerk and one list
> Tomas reads each form once, in the order of the pile. A real input has more ways to go wrong.
>
> | The desk says | The input can also hold |
> |---|---|
> | the forms are in order | a statement that gives `m` first and then more numbers on the same line as `n`, or a different order of `u v w` |
> | each form is a tidy pair | a count `m` of 0 and no edge lines at all; an empty line for `n = 1` |
> | one event at a time | `T` events and a limit on their total, not on each |
> | labels are table numbers | labels can start at 0, or be strings (names); a string needs a map to numbers |
> | forms are never lost | a read that fails (end of input) leaves the old values in your variables; check the stream if the input may be short |

### Mistakes and misconceptions

> [!watch] Array of size `n` with 1-based labels
> Writing `deg[n]` into an array of `n` entries is one past the end. In a plain array it may pass silently and corrupt a neighbour; in a checked build it stops. Use `n + 1`.

> [!watch] Mixing the two numbering rules
> Subtracting 1 on read, but printing `v` instead of `v + 1`; or subtracting for the edges and not for the start node of a query. Apply the rule to every number from the input.

> [!watch] Clearing the whole array for every test
> `memset` of a `10^5`-sized array for each of `10^4` tests is `10^9` byte writes. Clear only `n + 1` entries.

> [!watch] Forgetting to clear at all
> A global array carries the previous test's values. The first test passes, the second is wrong, and the sample alone does not show it.

> [!watch] Mixed `cin` and `scanf`
> You read `n` with `cin` and the edges with `scanf`. After `ios::sync_with_stdio(false)`, `cin` fetches a large block of the input for itself. `scanf` then begins somewhere behind it, and edges are missing. On a small file it may read nothing at all. Use one of the two in the whole program.

> [!watch] A loop or repeated pair that the format allows
> A formula that assumes simple graphs gives the wrong answer on the loop `1 1`. Read the constraints for loops and repeated pairs before choosing the formula.

> [!watch] Overlooking the third number of a road
> The roads `1 4 7` and `2 3 5` have weights. If you read two numbers for each road, you get 1-4 and then 7-2. Node 7 does not exist, and everything after it is shifted too. Compare the number of values in one line of the sample with your reading loop.

**Trace a record through the conversion.** A weighted road arrives as `1 4 7` on a four-node graph. With zero-based storage it becomes `0 3 7`. If you report the destination and cost to the user, print `4 7`. Subtracting one from every input field and adding one back to every output can seem to work on a single edge. A two-edge journey with costs 7 and 5 exposes the bug. The altered weights sum to 10, and adding one back gives 11 instead of 12.

### Check yourself

**1. Size.** Nodes are numbered `1..n`. How many entries must a per-node array have, and what is the index of node `n`?

<details class="answer">
<summary>Show answer</summary>

`n + 1` entries, and node `n` is at index `n`. Position 0 is unused. With `n` entries and a shift by one, node `n` is at index `n - 1`.

</details>

**2. Cost.** `T = 5000`, each graph has `n ≤ 20`. A global array of size `10^5` is cleared fully in each test with `memset`. How much work is spent on clearing?

<details class="answer">
<summary>Show answer</summary>

`5000 × 10^5 = 5 · 10^8` writes of a byte (or four times as many bytes for `int`). That is wasteful for graphs of at most 20 nodes. Clear only the `n + 1` entries used.

</details>

**3. Parent array.** With `p_i < i`, why can depths be computed while reading?

<details class="answer">
<summary>Show answer</summary>

When node `i` is read its parent has a smaller number, so it was read before and its depth is known. The depth of `i` is that plus 1. No search is needed.

</details>

**4. Empty second line.** `n = 1` for the parent-array format. What does the second line contain, and what does the loop do?

<details class="answer">
<summary>Show answer</summary>

It is empty (there are no parents to give). The loop `for i = 2..n` runs zero times, so nothing is read, and the answer comes from the single node: 1 leaf, height 0, widest level 1.

</details>

**5. Spot the bug.** A program reads `T`, then for each test builds `vector<vector<int>> adj(n)` and reads edges `u v` straight into `adj[u]`. It passes the sample (where all labels are below `n`) and fails a test. Why?

<details class="answer">
<summary>Show answer</summary>

Labels run from 1 to `n`, so `adj[n]` is out of range. The sample never mentions node `n`, so it passes. Size the vector `n + 1`, or subtract 1 when reading.

</details>

**6. Loops.** The statement says "`u` and `v` may be equal". What changes in the degree count?

<details class="answer">
<summary>Show answer</summary>

Nothing, if you write `++deg[u]; ++deg[v];`: a loop adds 2 to the same node by itself. Code that tests `u != v` first would skip loops and lose 2 from the degree.

</details>

### Variants and extensions

- **Edge lines with weights.** `u v w`: read three numbers, and store `(v, w)` in the list.
- **Names for nodes.** Map strings to numbers with an `unordered_map<string, int>` as the labels first appear, then use the numbers.
- **Queries after the graph.** Read `q`, then `q` lines. Apply the numbering rule to them too.
- **Very large input.** A custom reader with `fread` or `getchar_unlocked` is the next step above `cin`; at `2 · 10^5` lines it is not needed.
- **Binary or implicit input.** Some problems give a generator (a seed and a formula) instead of edges. Then the graph is implicit, as in [[GR-01.05]].

### What to practise next

- Go on to [[GR-02]]: traversals with depth-first and breadth-first search, built on everything in this article.
- Rewrite one of your earlier graph programs with the spare-box rule, then with the shift rule, and compare the code.
- Run a graph program with `n = 1`, `m = 0` and with one loop. If it crashes, add the missing case to your habits.

### Quick recap

- Read the label range first. For labels 1 through n, allocate `n + 1` entries or subtract one from each vertex label. Leave the edge count, weights and other fields alone.
- Follow the input order exactly; handle `m = 0`, `n = 1`, loops and repeated pairs.
- With several tests, build per-test arrays inside the loop or clear exactly the part used; the sum of sizes bounds the work.
- Parent arrays with `p_i < i` give depths in one pass.
- Use `cin` with the sync off, or `scanf`, but not both.
