---
id: DS-12.06
title: "How many blocks does each value rule? Sums over all subarrays"
level: L5
hard: false
prereqs: [DS-12.01, PRB-02.02]
cues: ["sum of subarray minimums", "sum over all subarrays of max minus min", "contribution of each element as minimum", "Cartesian tree", "for every subarray"]
---

> [!story] Every possible holiday
> A travel agency sells hikes along a mountain path with `n` daily stages. A customer may start at any stage and stop at any later one. The comfort of a hike is the comfort of its worst stage. For its yearly report the agency wants the sum of the comfort over **all possible hikes**.
>
> With 200,000 stages there are 20 billion hikes. Computing even one minimum per hike is far too slow. The way out is to stop asking the hikes and to ask the stages: "In how many hikes are you the worst one?"

### The picture

> [!picture] Each value has a territory
> Stand on stage `i` and walk left until you meet a stage that is worse. Do the same to the right. Everything in between is your territory. In each hike that contains you and stays inside, you are the worst stage.
>
> | On the path | In the program |
> |---|---|
> | the first worse stage on the left | `left[i]` |
> | the first worse stage on the right | `right[i]` |
> | possible starts of a hike | `i - left[i]` |
> | possible ends of a hike | `right[i] - i` |
> | hikes you rule | the product of the two |

![In 3 1 2 4 the value 1 has two possible starts and three possible ends, so it rules six blocks](img/territory.svg)

### The idea in plain words

The sum over all blocks can be grouped by the value that wins. If the value `a[i]` is the minimum of `ways[i]` blocks, it adds `a[i] · ways[i]` to the total. This is the contribution technique ([[PRB-02.02]]): turn a sum over many objects into a sum over the few things that decide them.

A block ruled by `a[i]` has a start in the left part of its territory and an end in the right part. Start and end can be chosen freely, so you multiply. The two borders are nearest smaller values, and a monotonic stack finds all of them in one pass ([[DS-12.01]]).

### A tiny example by hand

Take `3 1 2 4`.

| i | value | left border | right border | starts | ends | blocks | contribution |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| 0 | 3 | none (-1) | 1 | 1 | 1 | 1 | 3 |
| 1 | 1 | none (-1) | none (4) | 2 | 3 | 6 | 6 |
| 2 | 2 | 1 | none (4) | 1 | 2 | 2 | 4 |
| 3 | 4 | 2 | none (4) | 1 | 1 | 1 | 4 |

The blocks add up to `1 + 6 + 2 + 1 = 10`, and four stages have `4 · 5 / 2 = 10` hikes ✓. The total is 17.

Counting the blocks like this is a free test. If they do not add up to `n(n + 1)/2`, a border is wrong.

### The trouble with equal values

Take `2 2`. There are three blocks: the first 2, the second 2, and both together. Who rules the last one? If each value stops only at strictly smaller ones, both claim it, and it is counted twice. If each stops at smaller **or equal** ones, nobody claims it.

The rule that works treats the two sides differently. On the left, stop at a value that is smaller **or equal**. On the right, stop at a value that is strictly smaller. Then the leftmost of several equal minimums owns the block, and nobody else does.

### The precise version

1. Scan from the left with an increasing stack. Pop while the top is larger than `a[i]`. What remains on top is the nearest value `≤ a[i]`.
2. Scan from the right. Pop while the top is larger than or equal to `a[i]`. What remains is the nearest value `< a[i]`.
3. `ways[i] = (i - left[i]) · (right[i] - i)`.
4. Add `a[i] · ways[i]`, reduced modulo the prime if the statement asks for it.

{{code: DS-12/territory.main.cpp region=reach}}

### Why it works

**Every block is counted once.** Take any block and look at the leftmost position `i` of its minimum. Everything to the left of `i` inside the block is larger than `a[i]`, so the left border lies outside the block. Nothing to the right of `i` in the block is smaller, so the right border lies outside as well. So the block belongs to `i`'s territory.

**No block is counted twice.** Suppose a block lies in the territory of `i` and contains `i`. Then no value left of `i` in the block is `≤ a[i]`, and none on the right is `< a[i]`. So `i` is the leftmost minimum, and there is only one of those.

**In one breath.** One owner per block, chosen by a tie rule, makes the counts add up.

### What it costs

Two stack passes, `O(n)` time and memory. For `n = 2 · 10^5` it takes a few milliseconds. The products reach `n²/4 = 10^10`, which needs `long long`. Multiplied by a value of `10^9`, even 64 bits are not enough, so reduce `ways[i]` before you multiply.

### Example problem E1: the sum of all spreads

> **Problem.** For each block of an array, take the largest value minus the smallest. Print the sum over all blocks modulo `10^9 + 7`.
>
> Limits: `n ≤ 2 · 10^5`, `|values| ≤ 10^9`.
>
> Example: `3 1 2 4` gives 13.

**From first reading to a plan.** The sum of differences is the difference of the sums. The sum of minimums is done. For the maximums you could write the mirrored stack. A shorter way is to change the sign of all values: the largest value of `a` is minus the smallest value of `-a`.

For the example the sum of minimums is 17. The sum of maximums: 4 rules the four blocks that end at the last place and gives 16; 3 rules three blocks and gives 9; 2 rules two, `1 2` and `2`, and gives 4; 1 rules only itself and gives 1. Together that is 30, and `30 - 17 = 13` ✓.

**A trap in the wording.** Sometimes the task demands at least two elements per block. For spreads this makes no difference, since a single value has the spread 0. For the sum of minimums it does: subtract the sum of the array.

### Worked example: the tree behind the stack

There is a tree hidden in the borders. Make the smallest value the root. Everything to its left forms the left subtree, everything to its right the right subtree, and each part is built in the same way. This is the **Cartesian tree** of the array.

For `3 1 2 4`, the root is 1. Its left child is 3. The right part `2 4` has the root 2, and 4 is the right child of 2.

You can build it in one pass. The stack is the right edge of the tree. A new value pops everything larger. The last popped element becomes its left child, and the new value becomes the right child of what remains on top.

{{code: DS-12/territory.main.cpp region=cartesian}}

What is the tree good for?

- The territory of `i` is exactly the subtree of `i`. So "for each value, something about its territory" becomes a tree DP.
- The smallest value of a range is the lowest common ancestor of its two ends. This is the bridge between range minimum and LCA ([[TR-03.07]]).
- Problems that say "split at the minimum, then solve both sides" are recursions on this tree. The array may be very uneven, so the recursion can be `n` deep. Walk in stack order if that is a risk.

**A small-to-large trick on the same tree.** Suppose you must count the blocks where some condition links both ends to the minimum, for example `a[l] + a[r] ≤ min`. At each node, loop over the **smaller** side and answer the other side with a data structure. Each element is in the smaller side at most `log n` times, so the total is `O(n log n)` loop steps.

### Other things a territory can carry

- **Largest rectangle.** The width of the territory times the height is the biggest rectangle limited by bar `i` ([[DS-12.02]]).
- **Sum times minimum.** For non-negative values, the best block ruled by `a[i]` is its whole territory. With prefix sums it costs `O(1)` per value.
- **For every length, the best minimum.** The territory of `i` has a width `w`. So `a[i]` is a candidate for the length `w`. Take the maximum per length and then a running maximum from long to short.
- **AND, OR and gcd over all blocks.** Bits have territories as well: treat each bit as its own 0/1 array.

### How to recognise it

Three words appear together: "all subarrays", "sum" and "minimum" or "maximum". Sometimes the sum is hidden in an expected value: "a random block is chosen; what is its average minimum?" is the same total, divided by the number of blocks.

### Where the picture breaks

> [!picture] Where territories end
>
> | The picture suggests | What is true |
> |---|---|
> | a value rules its land alone | equal values share it; the tie rule decides who owns a block |
> | one pass finds every statistic | sums of the **second** smallest value need two borders per side |
> | territories survive a change | one changed value can move many borders; with updates you need another tool |

### Mistakes and misconceptions

> [!watch] The same comparison on both sides
> With "strictly smaller" on both sides, `2 2` gives the total 8 instead of 6. With "smaller or equal" on both sides it gives 4.

> [!watch] Forgetting the borders of the array
> If there is no smaller value on the left, the border is -1, not 0. On the right it is `n`, not `n - 1`.

> [!watch] Multiplying before reducing
> `ways` can be `10^10` and the value `10^9`. Their product does not fit in 64 bits.

> [!watch] A negative remainder
> For the array `-1` the sum is -1, and C++ prints `-1 % MOD = -1` where the judge expects `MOD - 1`. After every step that can be negative, compute `(x % MOD + MOD) % MOD`.

> [!watch] Adding instead of multiplying
> The value has 3 possible starts and 4 possible ends. Each start goes with each end: 12 stretches. The sum 7 counts neither starts nor stretches. Check with the total: for `n` elements all counts together give `n(n + 1)/2`.

> [!watch] `starts · ends` in 32 bits
> In the middle of 100,000 values stands the smallest one. It has 50,000 starts and 50,000 ends, so 2.5 · 10^9 blocks, more than an `int` holds. The error comes before you multiply by the value. Compute both numbers in `long long`.

> [!watch] Turning only one comparison round for the maximum
> For "largest minus smallest" you need both sums. If you change `<` to `>` on the left and forget the right side, each value stops at the wrong border, and `3 1 2 4` gives a wrong sum of maxima. Run the same function on `-a[i]` instead: the maximum is minus the minimum of the negatives.

### Check yourself

**1. Compute by hand.** The sum of minimums over all blocks of `1 2 3`.

<details class="answer">
<summary>Answer</summary>

1 rules 3 blocks, 2 rules 2 and 3 rules 1. The total is `3 + 4 + 3 = 10`.

</details>

**2. Predict.** An array is strictly increasing. What is `ways[i]`?

<details class="answer">
<summary>Answer</summary>

The left neighbour is smaller, so there is one start. There is no smaller value on the right, so there are `n - i` ends. The count is `n - i`.

</details>

**3. Explain it back.** Why does the sum of all `ways[i]` equal `n(n + 1)/2`?

<details class="answer">
<summary>Answer</summary>

Each non-empty block has exactly one owner, its leftmost minimum. So the counts add up to the number of blocks.

</details>

**4. Find the bug.** A program returns 8 for the array `2 2`.

<details class="answer">
<summary>Answer</summary>

The block with both values is counted for both of them. One of the two comparisons must stop at equal values.

</details>

**5. What changes if.** only blocks of length at least `L` count?

<details class="answer">
<summary>Answer</summary>

The choices are no longer independent. For each `i`, loop over the shorter side of its territory and count the partners on the other side with a formula. By the argument above, that is `O(n log n)` in total.

</details>

**6. Check it.** How can you test the block counts without knowing the final sum?

<details class="answer">
<summary>Answer</summary>

Every block has exactly one winner. So the numbers of blocks must add up to `n(n + 1) / 2`. For `3 1 2 4` they are 1, 6, 2 and 1, together 10, and `4 · 5 / 2 = 10`. If equal values are counted twice, this test shows it at once.

</details>

### Change one thing

The comfort of a hike is now the product of its best and its worst stage. Predict whether two separate territories still suffice.

They do not. The two rulers belong to the same block, so their choices depend on each other. This version is solved by divide and conquer: split in the middle, and for blocks that cross the middle, sweep one end while two fingers mark where the minimum and maximum change sides ([[SRC-10.01]]).

### Quick recap

- A sum over all blocks becomes a sum over values: value times the number of blocks it rules.
- Number of blocks: possible starts times possible ends.
- Borders come from two stack passes, one strict and one not strict.
- Test: the counts must add up to `n(n + 1)/2`.
- Splitting at the minimum again and again gives the Cartesian tree, and a territory is a subtree.
