---
id: ADH-04.05
title: "Reasoning from what any answer must look like"
level: L3
hard: false
prereqs: [ADH-04.04]
cues: ["reasoning from what any answer must look like", "lower bound and construction", "fewest moves proof", "at least and at most", "potential function", "each move changes it by at most one", "forced structure", "the answer is forced", "necessary conditions", "sort a binary string by neighbour swaps", "numbers on a circle with small differences", "neighbours of one", "prove optimal", "monovariant", "minimum number of operations by counting pairs", "why can nothing be better"]
---

> [!story] The sofa and the door frame
> Two movers must carry a sofa into a flat. The door frame is eighty centimetres wide. The first mover measures the frame and announces: "No sofa wider than eighty centimetres goes through. Whatever we do, this door sets a limit." The second mover has a sofa exactly eighty centimetres wide. She turns it on its side and slides it through. Nobody needs to try other sofas or other doors: the limit says that nothing larger is possible, and the sofa shows that the limit is reached. Together they settle the question completely. Competitive problems that ask for the *fewest* moves or the *smallest* arrangement are settled the same way: one half says "no answer can be better than this", and the other half builds an answer that is exactly this good.

Section 01 introduced the idea of an upper bound with matching construction for kings. Section 04 built answers by greedy reasoning. This section puts the two halves together on problems about the *smallest number of moves* and about *structures that are forced*. The key habit is to ask, before writing any code: "What must every valid answer look like?" Sometimes the reply is a number (at least so many moves). Sometimes it is a shape (only one circle works). In both cases, once the reply is known, the program is short.

### The picture: the door frame and the sofa

> [!picture] A limit that you can reach
> The frame says what is impossible. The sofa shows what is possible. When both numbers are equal the question is closed.
>
> | At the flat | In the problem |
> |---|---|
> | the width of the door frame | the **lower bound**: no solution uses fewer moves |
> | measuring the frame | the argument: each move can do only so much |
> | the sofa of exactly that width | the **construction**: a sequence of moves that reaches the bound |
> | the sofa passing through | the code that prints the answer |
> | a sofa a little wider | a claimed answer below the bound: impossible |
> | a sofa a little narrower | an answer above the bound: valid but not the best |
> | one mover measures, the other carries | the proof has two separate halves, and both are needed |

![Two horizontal bars on a scale from zero to eight swaps. The upper bar, up to five, is labelled impossible: fewer than five, with a note that each swap removes at most one of five pairs. The lower bar, also up to five, is labelled the sweep finishes in five, with a note that each swap removes exactly one pair. A dashed line at five joins them and the caption says they meet.](img/meet.svg)

The first trace takes the bit string `1 1 0 1 0` and sorts it by swapping neighbours. The quantity to watch is the number of *pairs* made of a `1` somewhere before a `0`. It starts at 5 and drops by exactly one with each swap, down to zero.

{{trace: ADH-04/bitsort.trace.md}}

The second trace is about shape. It writes out the circle of numbers `1..8` in which neighbours differ by at most two, with all the differences listed.

{{trace: ADH-04/ring.trace.md}}

### The idea in plain words

**Lower bound by a potential.** Define a number `P` that depends on the current state, so that the goal state has `P = 0`. Show two things. First, *no move changes `P` by more than 1* (so at least `P` moves are needed). Second, *whenever `P > 0` there is a move that lowers it by exactly 1* (so `P` moves are enough). Then the answer is the starting value of `P`. The number `P` is called a *potential*, or a *monovariant* when it only moves one way.

**Choose** `P` **by counting what is wrong.** For sorting problems the natural `P` is the number of pairs that stand in the wrong order. For a tiling problem it may be the number of uncovered cells; for a board game, the total distance of the pieces from their goals. Choose the quantity that the move changes by a small, well-known amount.

**Forced structure by necessary conditions.** Sometimes the opposite works better: look at one object and list what *must* hold for it. In a circle of the numbers `1..n` where neighbours differ by at most 2, the number 1 has two neighbours and only 2 and 3 are close enough. So the neighbours of 1 are forced. Then the neighbours of those are forced, and so on. The whole circle follows, and the program only prints it.

**Prove both directions every time.** A lower bound without a construction is a guess about how good an answer could be. A construction without a bound is only an upper limit. The pair is what makes the answer exact.

**Let a brute force confirm the shape.** Section 03's habit helps here. The runs below enumerate all strings and all circles for small sizes and show that the bound is never beaten and that exactly two circles exist.

### A tiny example by hand

**Sorting bits.** Take `1 1 0 1 0`. The pairs with a `1` before a `0`: the first `0` (position 3) has two `1`s before it, the last `0` (position 5) has three `1`s before it. In total `2 + 3 = 5`. Each neighbour swap changes the order of exactly the two swapped characters. If they are `1 0` the pair they form is removed; if `0 1` a pair is created; if equal nothing changes. So a swap changes `P` by at most one. A sorted string has no `1` before a `0`, so `P = 0`. So at least 5 swaps are needed. The trace shows 5 swaps that reach the sorted string, each swapping an adjacent `1 0`.

**Numbers on a ring.** Take `n = 6` and ask for a circle of `1..6` in which neighbours differ by at most 2. The number 1 has two neighbours, and only 2 and 3 are within distance 2, so they are the neighbours of 1: the path `2 1 3`. The number 2 needs a second neighbour within 2: the candidates are `1, 3, 4` (0 does not exist). The neighbour 1 is already used, and 3 would close a triangle `1 2 3`, which is not a circle of six. So 2's other neighbour is 4. In the same way 3's other neighbour is 5. Now 4 and 5 are the ends of the path; 4 needs a neighbour: 6. And 5 needs a neighbour within 2: 6 is the only one left. The circle closes at 6. Reading from 1 in the direction of 2: `1 2 4 6 5 3`.

### The precise version

**Sorting bits by neighbour swaps.** Let `P` be the number of pairs `i < j` with `s_i = 1` and `s_j = 0`.
- *Lower bound.* A swap of neighbours at positions `i, i+1` changes the relative order of the characters at those two positions only. Any other pair keeps its characters on the same sides of each other. So `P` changes by `-1` (for `10 -> 01`), `+1` (for `01 -> 10`) or `0` (equal characters). The goal strings (all zeros before all ones) are exactly those with `P = 0`. So at least `P` moves are needed.
- *Construction.* While `P > 0` some neighbouring pair is `1 0` (if no neighbouring pair is `10`, the string has the form `0...01...1`, which has `P = 0`). Swap it. Each swap lowers `P` by exactly 1, so `P` swaps suffice.

{{code: ADH-04/snippets.cpp region=swap-pairs}}

The matching construction in code (used as a check, not as the solution):

{{code: ADH-04/snippets.cpp region=sort-by-swaps}}

**The ring.** For `n >= 3`, the neighbours of 1 are 2 and 3. Grow the circle outwards: suppose the numbers `1..m` form a path whose two ends are `m - 1` and `m` (start: `m = 3`, the path `2 1 3`, ends 2 and 3). The end `m - 1` needs one more neighbour within 2 and not already placed: only `m + 1` fits. The end `m` then needs one more: `m + 1` would close the circle (if `n = m + 1`), otherwise it must be `m + 2`. So the circle is forced. In dictionary order, read from 1 towards 2: `1, 2, 4, 6, ...` up the evens, and back down the odds.

{{code: ADH-04/snippets.cpp region=smallest-ring}}

Rules to remember:

1. **Ask what every valid answer must look like** before you search or simulate.
2. **For a minimum number of moves,** find a quantity `P` that the goal has at 0 and that no move changes by more than one.
3. **Show that a move lowering** `P` **by one exists** whenever `P > 0`.
4. **For a forced shape,** start from one object (the number 1, the largest number) and follow the necessary conditions outwards.
5. **Write the two halves separately** in your notes: "at least" and "at most".
6. **Check with a brute force** on small inputs that the bound and the construction agree.

### Why it works

**In one breath.** If every move changes `P` by at most one and the goal has `P = 0`, no sequence is shorter than `P`; and if a move that lowers `P` by exactly one is always available, a sequence of length `P` exists; so the minimum is `P`.

**The full argument for the bits.** *Claim:* the fewest swaps is `P`. *At least `P`:* let a sequence of `t` swaps take the string to a sorted one. Each swap changes `P` by `+1`, `0` or `-1`, so after `t` swaps `P` has dropped by at most `t`. It must drop from the starting `P` to 0, so `t >= P`. *At most `P`:* assume `P > 0`. Then some `1` stands before some `0`. Take such a pair with the smallest distance between the two characters. Every character between them would be a `0` (then it forms a closer pair with the `1`) or a `1` (then it forms a closer pair with the `0`), so there is nothing between them: they are neighbours, `1 0`. Swapping them removes this pair and changes no other pair, so `P` drops by exactly 1. Repeat until `P = 0`. This takes exactly `P` swaps.

**The full argument for the ring.** *Neighbours of 1.* In a circle of at least three numbers, each number has two different neighbours. A neighbour of 1 differs from 1 by at most 2, so it is 2 or 3. Two different neighbours means both 2 and 3. *Induction.* Suppose the numbers `1..m` form a path (a chain of neighbours) with ends `m - 1` and `m`, where `m >= 3`, and suppose `n > m`. The numbers `1..m-2` lie inside the path and already have two neighbours each, so only the two ends still need one. The end `m - 1` needs a neighbour within 2 of it, which leaves `m - 3, m - 2, m, m + 1`. The first two are full. The number `m` is the other end, and joining the two ends would close a circle of only `m` numbers, but `n > m`. So the neighbour is `m + 1`. Now the end `m` needs a neighbour within 2: `m - 2` is full, `m - 1` now has both neighbours, so the choice is `m + 1` or `m + 2`. Taking `m + 1` closes a circle of the numbers `1..m+1`, which is allowed only when `n = m + 1`. If `n >= m + 2` the neighbour must be `m + 2`, and the new path covers `1..m+2` with ends `m + 1` and `m + 2`. When the numbers run out, the two ends are neighbours and the circle closes. So there is exactly one circle, up to the reading direction. *Smallest.* Reading from 1, the two directions start with 2 and with 3. The smaller list starts with 2 and then goes up through the evens, around the top, and down through the odds.

**Check on the tiny examples.** For `1 1 0 1 0` the formula gives 5 and the sort took 5 swaps. The run below tries every bit string of length up to 10 with a search over all swap sequences and never finds a shorter way. For the ring, the second run counts the valid circles for `n` from 3 to 10: there are exactly two each time, a circle and its mirror image.

### What it costs

Counting `P` takes one pass: `O(n)` time. The pair count can reach about `n²/4`, so for `n = 2 * 10^5` it is up to `10^10`, which does not fit in `int`: use `long long`. Printing the ring takes `O(n)` time.

The first run sorts every bit string of each length up to 10 by breadth-first search over swap sequences and compares the number of swaps with `P`.

{{code: ADH-04/bitsort.run.md}}

The second run enumerates every circle for `n` from 3 to 10 and counts those whose neighbours all differ by at most 2.

{{code: ADH-04/ring.run.md}}

The number of circles read from 1 grows like `(n - 1)!`, but only two satisfy the rule. That tiny number is why the necessary-conditions argument works: there is almost no freedom.

### Example problem E1: sorting bits by neighbour swaps

> **Problem.** A string has `n` characters, each `0` or `1`. In one move you swap two neighbouring characters. Print the smallest number of moves after which every `0` stands before every `1`.
>
> Limits: `1 <= n <= 2 * 10^5`.
>
> Sample input: `11010`. Sample output: `5`.

**Plan.**
1. **Potential.** `P` = the number of pairs with a `1` before a `0`.
2. **At least** `P`, because a swap changes `P` by at most one.
3. **At most** `P`, because an adjacent `10` always exists while `P > 0`.
4. **Count** `P` with one pass: for each `0`, add the number of `1`s seen so far.

{{code: ADH-04/bitsort.teach.cpp region=solve}}

The program was compared with a slow one that searches over all strings reachable by swaps and stops at the first sorted one, on strings of length up to 10, mixing balanced strings, strings with mostly zeros and strings with mostly ones. The hand-made inputs include `0`, `1`, `10`, `01`, `0011`, `1100`, `1010`, `111000`, `0101010101`, `1111111111` and `1000000001`.

**Cost.** `O(n)` time, `O(1)` extra memory. The answer needs `long long`.

**Contest version.**

{{code: ADH-04/bitsort.contest.cpp region=snippet}}

### Example problem E2: numbers on a ring

> **Problem.** Seat the numbers `1..n` around a circle so that any two neighbours (the last and the first count as neighbours) differ by at most 2. Among all such circles, write each one as a list that starts with 1 and goes round the circle in one of the two directions, and print the lexicographically smallest list. For `n = 1` print `1`, and for `n = 2` print `1 2`.
>
> Limits: `1 <= n <= 2 * 10^5`.
>
> Sample input: `7`. Sample output: `1 2 4 6 7 5 3`.

**Plan.**
1. **Forced shape.** The neighbours of 1 are 2 and 3, and the circle grows outwards in steps of two.
2. **Choose the direction** that starts with 2.
3. **Print** the evens upwards, then the odds downwards (excluding 1).

{{code: ADH-04/ring.teach.cpp region=solve}}

For `n = 1` the loop for evens does nothing and `top` is 1, so the list is `1`. For `n = 2` the list is `1 2`. For `n = 3` it is `1 2 3`.

The program was compared with a slow one that tries all permutations that start with 1 in dictionary order and prints the first circle whose neighbours all differ by at most 2, for `n` up to 9. The hand-made inputs are every `n` from 1 to 9.

**Cost.** `O(n)` time.

**Contest version.**

{{code: ADH-04/ring.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the sofa stops helping
> The door frame and the sofa are a good model of a bound with a matching construction. They miss several things.
>
> | The movers say | What to remember |
> |---|---|
> | the frame gives the limit | in a problem the "frame" is an argument you must find; a lower bound that is too weak (say `P / 2`) is true but does not close the question |
> | the sofa can be built to fit | the construction must be a legal sequence of moves; a sofa that fits only in theory (a swap of non-neighbours) proves nothing |
> | there is one frame | some problems need several different bounds, each valid in a different range of inputs, and the answer is their maximum |
> | the numbers meet | sometimes they never meet. Then the problem is hard, and the honest answer is a search or a cleverer bound |

### Mistakes and misconceptions

> [!watch] Proving only the lower bound
> "At least `P` swaps" is a fact, not an answer. Show a sequence of exactly `P` swaps, or the answer might be bigger.

> [!watch] Proving only the construction
> A method that uses `P` swaps shows that `P` is enough. Nothing yet says that fewer cannot work. Show that each move changes the potential by at most one.

> [!watch] A move that changes the potential by two
> Check every kind of move. In this section the swap of neighbours changes one pair; a swap of two characters that are far apart can change many pairs, and the bound would collapse.

> [!watch] Counting the wrong pairs
> The bound counts pairs with a `1` *before* a `0`. Counting pairs with a `0` before a `1` gives a different number: for `1100` it is 0 and the answer is 4.

> [!watch] Reading the ring in the wrong direction
> There are two circles (mirror images), and the smallest list starts with 2, not 3. Printing the evens last gives `1 3 5 ... 6 4 2`, which is larger.

> [!watch] Using `int` for the pair count
> `P` can reach `10^10` for `n = 2 * 10^5`. A 32-bit counter wraps around silently.

> [!watch] Using a bound that no method can reach
> "Each swap repairs at most two items, so `n/2` swaps are needed." For sorting `1 1 0 1 0` that gives 3, but 5 neighbouring swaps are necessary. The bound is true, only too weak, and as an answer it is wrong. If your best method and your bound differ, one of the two must be improved.

### Check yourself

**1. Count the pairs.** What is `P` for the string `1 0 1 1 0 0`, and what is the answer?

<details class="answer">
<summary>Show answer</summary>

The first `0` (position 2) has one `1` before it, the second `0` (position 5) has three, the third `0` (position 6) has three: `1 + 3 + 3 = 7`. The answer is 7 swaps.

</details>

**2. Why only one?** Why can a single swap of neighbours never remove two of these pairs?

<details class="answer">
<summary>Show answer</summary>

A swap of the characters at positions `i` and `i + 1` changes the order of that one pair only. Any other character stays on the same side of both swapped characters, so the pairs it forms with them keep their status. Only the swapped pair can change.

</details>

**3. A string with the answer zero.** Which strings need no swaps?

<details class="answer">
<summary>Show answer</summary>

Exactly the strings of the form zeros followed by ones (`0...01...1`), including all zeros and all ones.

</details>

**4. Hand run.** Write the ring for `n = 6`.

<details class="answer">
<summary>Show answer</summary>

`1 2 4 6 5 3`. The neighbours of 1 are 2 and 3, the evens go up to 6 and the odds come back down.

</details>

**5. How many circles?** For `n = 7`, how many different circles (as lists starting with 1) satisfy the rule?

<details class="answer">
<summary>Show answer</summary>

Exactly two: `1 2 4 6 7 5 3` and its mirror image `1 3 5 7 6 4 2`. The run shows two for every `n` from 3 to 10.

</details>

**6. Spot the bug.** A student says that the answer for sorting bits is the number of `1`s times the number of `0`s. Which input shows the mistake?

<details class="answer">
<summary>Show answer</summary>

`0011`: there are two `1`s and two `0`s, so the formula gives 4, but the string is already sorted and the answer is 0. The product counts *all* pairs of a `1` and a `0`, not only those with the `1` first. It is right only for strings of the form `1...10...0`.

</details>

### Variants and extensions

- **Sorting numbers by neighbour swaps.** For a permutation, `P` is the number of out-of-order pairs and the same proof gives the answer `P`. Counting `P` quickly needs a merge-sort count or a Fenwick tree.
- **Information bounds.** Any method that sorts by comparing two numbers at a time needs at least `log2(n!)` comparisons, because each comparison splits the possible orders in two at best. This is the same idea with a different potential.
- **Several bounds at once.** If the answer is the larger of two lower bounds, prove both and build a solution that reaches the larger.
- **Forced shapes with a choice.** Sometimes the structure is forced except for a free choice at one step; the lexicographic order then picks one branch, as with the direction of the ring.
- **Hard problems.** Proofs of impossibility, with several invariants and a matching construction, are the subject of [[ADH-12]]. The habit of checking both halves comes from this section.

### What to practise next

- Return to [[ADH-04.02]] and find the potential behind the lamp problem.
- Try this: a move swaps two *neighbouring* numbers of a permutation of `1..n` and the goal is to reach `n, n-1, ..., 1`. How many moves are needed in the worst case, and for which permutation?
- Change the ring so that neighbours may differ by at most 3. How many circles of `1..8` are there now, according to a brute force?

### Quick recap

- A bound and a construction that meet give an exact answer.
- A potential `P` that every move changes by at most one, and that some move lowers by exactly one, gives "fewest moves = starting `P`".
- For a minimum number of neighbour swaps to sort bits, `P` counts the `1`-before-`0` pairs.
- A forced shape comes from the necessary conditions of one object, followed outwards.
- Always write the "at least" half and the "at most" half separately.
- A brute force on small inputs checks both halves at once.
