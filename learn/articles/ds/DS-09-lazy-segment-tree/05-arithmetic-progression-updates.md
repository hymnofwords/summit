---
id: DS-09.05
title: "Arithmetic-progression updates"
level: L5
hard: false
prereqs: [DS-09.02]
cues: ["add 1 2 3 4 to a range", "add a, a+d, a+2d to consecutive elements", "increasing values along a segment", "polynomial lazy updates", "staircase added to a subarray"]
---

> [!story] Stacking the bleachers
> A theatre builds a ramp. Over seats 1 to 6 it adds 2 cm of extra height to the first seat, 5 cm to the second, 8 cm to the third and so on, rising by 3 cm each seat. Between such builds the manager asks for the total added height over some stretch.
>
> A plain lazy tag says "add v to everyone". Here each seat gets a different amount, so one number cannot describe a note. Writing each seat separately costs n per build.

The amounts differ, but they are not random. They rise by the same step. A note can say where the staircase starts and how steep it is, and two numbers is all it needs.

### The picture: a ramp that gets rebuilt in pieces

> [!picture] A ramp described by its first step and its slope
> A foreman does not list every plank height. The note says: "starting at 2 cm on your leftmost seat, go up 3 cm per seat". A manager whose block starts further along reads the same note with a different starting height: the first seat of their block is where the ramp has already climbed. The slope is the same for everyone.
>
> | In the theatre | In the tree |
> |---|---|
> | Height added at the block's leftmost seat | `first` |
> | Extra height per further seat | `step` |
> | The note on a manager's door | the pair (first, step) on a node |
> | A second ramp on the same seats | add the pairs field by field |
> | A right-hand team starting later | shift `first` by `step` times the left block's length |

**Where the picture breaks.** A real ramp starts where the foreman says. In a tree, the start is relative to each node's left end, so the same update writes different `first` values on different nodes.

### The idea in plain words

Give each node two tag numbers: what to add to its leftmost element, and how much more each next element gets. The total added to a block of `len` seats is `first`·len plus `step`·(0 + 1 + … + (len − 1)). Two ramps on the same block add into one ramp. When a note goes down, the right child receives the same slope, but a `first` that has already climbed.

### A tiny example by hand

Start with zeros on eight seats. Add the ramp 2, 5, 8, 11, 14, 17 to seats 1 to 6.

{{trace: DS-09/05.trace.md}}

![A staircase rising by three on seats 1 to 6, with the note on the block of seats 4 and 5 reading first 11, step 3.](img/05.svg)

Look at node 6, the block of seats 4 and 5. Seat 4 is the fourth seat of the ramp, counting from seat 1. Its value is 2 + 3·3 = 11. So its note says first 11, step 3, and its sum is 11 + 14 = 25, which matches the table. Node 5, the block of seats 2 and 3, says first 5, step 3: sum 5 + 8 = 13.

The leaf for seat 1 holds 2 and the leaf for seat 6 holds 17. Both are single seats, so their step is never read.

> [!pause] Recap: each node stores its own start
> Which `first` does a block starting at seat 3 get from this ramp?

<details class="answer">
<summary>Answer</summary>

Seat 3 is two places after seat 1, so 2 + 2·3 = 8.

</details>

The second half of the trace adds a falling ramp, 10, 0, −10, to seats 3 to 5. The total over all seats stays 57 because these three numbers add to zero. Seat 5 had 14 and receives −10, giving 4.

### The precise version

Let a node cover [lo, hi] with len = hi − lo + 1. Its tag (A, D) means: element lo + j gains A + D·j for j from 0 to len − 1.

- **apply(k, len, A, D)**: add A·len + D·len·(len − 1)/2 to the sum, then A to the node's `first` and D to its `step`.
- **push(k)**: let L = mid − lo + 1 be the left child's length. The left child gets (A, D). The right child gets (A + D·L, D). Then clear (A, D).
- **update on [left, right] with first term a and step d**: at a covering node, its leftmost element is lo, which is term number lo − left. So the note is (a + d·(lo − left), d).

{{code: DS-09/progression.hpp region=apply}}

{{code: DS-09/progression.hpp region=ops}}

### A second example: follow the ramp downwards

Start with eight empty seats. Add the ramp with first term 1 and step 2 to seats 0 to 7, so the seats hold 1, 3, 5, 7, 9, 11, 13 and 15. Only the root is touched. Its note is (1, 2) and its sum is 1·8 + 2·28 = 64.

Now ask for the total of seats 4 to 7. The root is partly covered, so it pushes. The left child, seats 0..3, gets (1, 2). The right child, seats 4..7, starts four seats later, so it gets (1 + 2·4, 2) = (9, 2). Its sum is 9·4 + 2·6 = 48. Check by hand: 9 + 11 + 13 + 15 = 48. The query stops there and returns it.

Next add 10 to each of seats 4 to 7, which is the ramp with first 10 and step 0. The right child is fully covered. Its note becomes (9 + 10, 2 + 0) = (19, 2), and its sum becomes 48 + 40 = 88. That is 19 + 21 + 23 + 25. The root recomputes from 16 and 88 and reports 104.

Two things are worth noticing. The left child still holds (1, 2) and has told nobody. And the combined note on the right is exact without listing any seat. A leaf below it, say seat 6, will get (19 + 2·2, 2) = (23, 2) when someone finally looks, which is 13 + 10.

### Why it works

**The reason in one breath:** the sum of two ramps is a ramp, and a ramp restricted to the right half of a block is again a ramp with the same slope.

Three facts carry the proof.

1. **A ramp over a block adds a known total.** The amounts are A, A + D, …, A + D(len − 1). There are len of them. Their total is A·len plus D times 0 + 1 + … + (len − 1), and that last sum equals len(len − 1)/2.
2. **Ramps add.** (A₁ + D₁j) + (A₂ + D₂j) = (A₁ + A₂) + (D₁ + D₂)j. So the composed tag is the pair of sums, in either order.
3. **A ramp splits.** For the right child, element number j in the child is element number L + j in the parent. So it gains A + D(L + j) = (A + DL) + Dj, a ramp with slope D.

The formula in step 1 keeps the node's sum current. Steps 2 and 3 mean the pending information stays exact through composing and pushing. The remaining argument, about the walk and disjoint nodes, is the same as in [[DS-09.02]].

Additions commute here, so the order of composing does not matter. Compare that with [[DS-09.03]], where it did.

### What it costs

Each operation is **O(log n)**. Each node stores a sum and two tag numbers: 24 bytes times 4n is about 19 MB for n = 200,000.

The numbers grow fast. With d = 10^6 on 200,000 seats, the last seat gains 2·10^11 in one update, and a single update's total is 2·10^16. Repeat 200,000 times and the sum overflows. Check the limits, and take the answer modulo a prime if the statement says so.

### Example problem E1 · Paving a queue

A walkway of n tiles starts at height 0. Workers arrive in order. Each paves tiles l to r: the first tile gets 1 layer, the second 2, the third 3, and so on. After some jobs, someone asks for the total layers over tiles l to r. Up to 200,000 operations.

**Restate.** Each job adds the ramp with first term 1 and step 1. Each question is a range sum.

**Fit.** `add(l, r, 1, 1)` and `query(l, r)`. There is no new code.

**Check.** n = 5, job on tiles 1..3 gives 0, 1, 2, 3, 0. A second job on tiles 0..1 gives 1, 3, 2, 3, 0. The total over 1..3 is 8. Run it to confirm.

**A second route.** A ramp is the running total of a constant. So a difference array of differences could answer point values with prefix sums. It works for point reads but gets awkward for range sums, which would need two more layers. The lazy tree handles sums directly.

### Where the picture breaks

The foreman's note is friendly because the ramp is linear. If the added amount were j², the right child would see (L + j)² = L² + 2Lj + j². The new note has three parts. The idea still works if you store coefficients of a polynomial of fixed degree k, and k + 1 sums of powers. Laaksonen's books sketch this for any polynomial. Beyond a small degree, the constants and the bookkeeping grow quickly.

> [!booknote] The books' version
> Both of Laaksonen's books treat updates p(u) = t_k u^k + … + t_1 u + t_0 as "polynomial updates". The shift formula they give for degree two is the three-term version of our "right child" rule. Our code is the degree-one case.

### Mistakes and misconceptions

> [!watch] The same first value for every node
> The ramp 2, 5, 8, … begins at seat 1. The node for the seats 4 and 5 must begin with 11, not with 2. For each node compute `first + step · (left end − l)`.

> [!watch] Handing both children the same note
> A node over 4 seats has the note (1, 3). The left child gets (1, 3), and the right one begins two seats later: `1 + 2 · 3 = 7`, so (7, 3). With (1, 3) for both, the ramp starts again in the middle.

> [!watch] Using the parent's length for the right child
> A node over 6 seats has the note (1, 3). The left child covers 3 seats, so the right one begins with `1 + 3 · 3 = 10`. With the parent's length 6 you get 19, and the ramp jumps in the middle. `L` is the length of the **left** child.

> [!watch] Computing len·(len − 1)/2 in 32 bits
> With len = 200,000 the product is 4·10^10. Use 64-bit values.

> [!watch] Clearing only half of the note
> If `first` is reset after the push but `step` is not, the next push applies the slope again. Elements in the middle of the block grow with each visit, even when you only ask. Reset both numbers together.

> [!watch] Testing only `first` before the push
> The note (0, 2) means "add 0, 2, 4, …". If you push only when `first != 0`, this ramp stays above, and the children never hear of it. Test `first != 0 || step != 0`.

> [!watch] Indexing the ramp from the wrong end
> "Add 1, 2, 3 from l" means term number i − l. If the statement counts backwards, negate the step and change the first term.

### Check yourself

What is added in total by (first 4, step 2) on five seats?

<details class="answer">
<summary>Two parts</summary>

4·5 + 2·10 = 40. The seats get 4, 6, 8, 10, 12.

</details>

A node covering 6 seats holds (1, 3). What does its right child receive?

<details class="answer">
<summary>L = 3</summary>

(1 + 3·3, 3) = (10, 3).

</details>

Two ramps (2, 1) and (5, −1) are pending. What is the combined note?

<details class="answer">
<summary>Add fields</summary>

`(7, 0)`: first terms `2 + 5 = 7`, steps `1 + (−1) = 0`. So every seat gets 7, a level addition.

</details>

Why is the order of composing irrelevant here?

<details class="answer">
<summary>Addition commutes</summary>

Both fields are added, and addition gives the same result in either order.

</details>

For an update on [2, 9] with first term 7 and step 2, what `first` goes to a node starting at seat 6?

<details class="answer">
<summary>Count from the left end</summary>

7 + 2·(6 − 2) = 15.

</details>

A leaf holds (first 3, step 9). What value does its sum gain?

<details class="answer">
<summary>Only one element</summary>

3. A single element has j = 0, so the step never acts.

</details>

Can we handle "add j² " with two numbers?

<details class="answer">
<summary>Degree</summary>

No. The note needs three coefficients, and the node must also keep the facts needed to sum them.

</details>

**Change one thing.** In `push`, give the right child (A, D) instead of (A + D·L, D). Predict which seats in the first trace would read too small, then run it.

### Variants

**Point reads only.** Store the pairs on covering nodes and add A + D·(i − lo) along the path to the leaf, as in the stage 2 tree of [[DS-09.01]].

**Ramps combined with assignment.** An assignment sets all elements to x, then later ramps add to it. The tag becomes (sets, x, A, D) and composition follows [[DS-09.03]].

### Quick recap

A ramp is (first, step). Ramps add field by field. The right child starts `step × left length` higher.
