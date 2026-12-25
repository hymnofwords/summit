---
id: DP-04.01
title: "dp[mask]"
level: L5
hard: false
prereqs: [DP-02]
cues: ["n at most 20", "bitmask DP", "dp over subsets", "assign n jobs to n people", "which items are already used", "state is a set", "minimum cost assignment", "visit a set of things in some order"]
---

> [!story] Three chores, three flatmates
> Three flatmates share three chores. Each person dislikes each chore by a known amount. Everyone takes exactly one chore, and the total dislike should be as small as possible. With three people there are only 6 ways. With 20 people there are about 2.4 billion billion.
>
> Yet a program solves 20 in a blink. The trick: after deciding for the first few people, it no longer matters **who got what**. It only matters **which chores are gone**.

That sentence is the whole of bitmask DP. When a problem has a small set of things, up to about 20, and the future depends only on which of them are used, store one answer per subset. A subset of `n` things fits in an integer with `n` bits.

### The picture: a checklist on the fridge

> [!picture] Ticking boxes, not writing history
> The flatmates keep a checklist of chores. A tick means someone has it. The list does not say who. The next person looks only at the ticks.
>
> | On the fridge | In the program |
> |---|---|
> | the checklist | an integer `mask` |
> | box `j` ticked | bit `j` of `mask` is 1 |
> | number of ticks | people who have chosen so far |
> | cheapest way to reach this list | `dp[mask]` |
> | the next person ticking a box | moving to a mask with one more bit |

![The eight subsets of three jobs in layers by size, joined by arrows that add one job.](img/layers.svg)

### The idea in plain words

**Process people in a fixed order: A, then B, then C.** If `k` boxes are ticked, then exactly the first `k` people have chosen. So the mask alone tells you whose turn it is. For each mask, remember the cheapest total that reaches it. Extend it by letting the next person take any free chore.

Different orders of choosing lead to the same mask, and only the cheapest survives. That merging is where the saving comes from: `n!` orders collapse into `2^n` masks.

### Bit operations you need

```text
is job j in the mask?        mask >> j & 1
add job j                    mask | 1 << j
remove job j                 mask ^ 1 << j
number of jobs in the mask   __builtin_popcount(mask)
the full set of n jobs       (1 << n) - 1
lowest job in the mask       __builtin_ctz(mask)
```

### A tiny example by hand

Costs: A dislikes the chores `4, 2, 8`, B `4, 3, 7`, C `3, 1, 6`.

> [!pause] Before the table: predict
> What is `dp` for the mask holding chores 1 and 2? Two people have chosen. Guess the cheaper of the two arrangements.

{{trace: DP-04/assign.trace.md}}

Look at mask `011`. Either A has chore 1 and B chore 2, costing `4 + 3 = 7`, or A has chore 2 and B chore 1, costing `2 + 4 = 6`. The table keeps 6 and forgets how. The final row gives `12`.

### The precise version

**State.** `dp[mask]` is the minimum total cost when the first `popcount(mask)` people have taken exactly the jobs in `mask`.

**Start.** `dp[0] = 0`.

**Transition.** With `w = popcount(mask)`, for every job `j` not in `mask`:
`dp[mask + j] = min(dp[mask + j], dp[mask] + c[w][j])`.

**Answer.** `dp[2^n - 1]`.

{{code: DP-04/assign.teach.cpp region=solve}}

Rules to remember:

1. **Loop masks in increasing numeric order.** Adding a bit makes the number larger, so every mask is finished before it is used.
2. **The person index comes from the popcount,** not from a second state variable.
3. **Initialise with a large value,** and `dp[0] = 0`.
4. `1 << n` **is the table size,** which is about a million for `n = 20`.

### Why it works

**In one breath.** The cost of what remains depends only on which jobs are left, so among all ways to reach a mask only the cheapest can be part of an optimal answer.

**Proof.** Take an optimal assignment. Let `M` be the set of jobs held by the first `k` people. The cost splits into the first part and the rest, and the rest depends only on `M` and on people `k+1..n`. If a cheaper way existed to give `M` to the first `k` people, swapping it in would lower the total, which contradicts optimality. So the optimal first part costs `dp[M]`. By induction on `k`, the recurrence computes the minimum over all first parts.

**Order of evaluation.** `mask + j` is numerically larger than `mask`, so a plain increasing loop respects dependencies.

**Check on the tiny example.** The six orders give totals `13, 12, 12, 12, 13, 14`. The minimum is `12`. ✓

### What it costs

`2^n` masks, each trying `n` jobs: `O(2^n * n)` time and `O(2^n)` memory. For `n = 20` that is about 21 million steps and a million cells. For comparison:

| `n` | `n!` | `2^n x n` |
|:---:|:---:|:---:|
| 8 | 40,320 | 2,048 |
| 12 | about 479 million | 49,152 |
| 20 | about `2.4 x 10^18` | about 21 million |

### Example problem E1: the chore list

> **Problem.** Given an `n x n` table of costs, give each of `n` people a different job so that the total cost is smallest.
>
> Limits: `1 ≤ n ≤ 20`, costs may be negative, up to `10^9` in size.
>
> Example: the table above gives `12`.

**Plan.** `dp[mask]` as described, with `long long` because twenty costs near `10^9` exceed 32 bits.

**Testing.** The program was compared with a brute force over all permutations for `n <= 8`, including negative costs.

**Contest version** pulls instead of pushes: the last person to choose took one of the jobs in the mask.

{{code: DP-04/assign.contest.cpp region=snippet}}

**Reading the loop.** `rest &= rest - 1` removes the lowest set bit, so the loop visits exactly the jobs in the mask.

### Recovering the assignment

The table gives the cost, not the plan. To get the plan, note for every mask **which job** gave its best value, then walk backwards from the full mask.

```text
mask = full
while mask > 0:
    worker = popcount(mask) - 1
    job    = choice[mask]
    worker does job
    mask   = mask without job
```

On the example the full mask `111` costs 12, and here all three last steps tie. Suppose the table kept "C takes chore 3". The walk goes to mask `011`, where B took chore 1, and then to mask `010`, where A took chore 2. The plan is A with chore 2, B with chore 1 and C with chore 3, costing `2 + 4 + 6 = 12`.

A tie means several plans are equally good. The program returns one of them, and which one depends on the order of comparisons.

### Top-down or bottom-up

The same recurrence can be written as a recursion with a memo, asking "what does it cost to finish from this mask?".

| style | strength | weakness |
|:---|:---|:---|
| bottom-up loop | short, fast, no recursion depth | computes every mask |
| memoised recursion | visits only reachable masks | call overhead, needs a "not computed" mark |

For assignment every mask is reachable, so the loop wins. When rules forbid most choices, the recursion can skip large parts of the table.

### Recognising the pattern

Look for these signs together:

- a limit near 20, often oddly small compared with the other limits;
- items that are each used once;
- a cost that depends on the item and on how many were used before;
- a brute force over orders that would otherwise be your only idea.

A cost that depends on **how many** were used is free in this state, since the count is inside the mask. A schedule in which job `j` is penalised by its finishing time is a good case: the finishing time is the sum of the lengths of the jobs in the mask, so it needs no extra dimension.

That observation is worth pausing on. Anything that can be **computed from the mask** never belongs in the state: the number of items, their total weight, the number of items of one colour. Adding it only multiplies the table by a factor that brings no information.

### Worked example: counting instead of minimising

Now some people cannot do some chores, and the question is: in how many ways can the three be assigned? Let A do chores 1 and 2, B do 2 and 3, and C do 1 and 3. Replace the minimum with a sum, and start with `dp[000] = 1`.

| people placed | masks (chore 3, 2, 1) and counts |
|:---|:---|
| none | `000`: 1 |
| A | `001`: 1, `010`: 1 |
| A, B | `011`: 1, `101`: 1, `110`: 1 |
| A, B, C | `111`: 2 |

Look at the last row. From `011` the free chore is 3, which C can do. From `110` the free one is 1, which C can do as well. From `101` only chore 2 is left, and C cannot do that. So there are 2 ways: A1, B2, C3 and A2, B3, C1. ✓

The number that this DP computes is called the **permanent** of the table. It looks like a determinant without the minus signs. But no fast method like Gaussian elimination is known for it. For `n = 20`, `2^20 · 20`, about 20 million steps, is an excellent price compared with `20!`.

### Where the picture breaks

> [!picture] Where the checklist stops being enough
> A checklist forgets who did what and in which order.
>
> | The picture says | What to remember |
> |---|---|
> | only the ticks matter | if the next cost depends on the last item, add it to the state, see [[DP-04.02]] |
> | people go in a fixed order | if people may skip, the mask no longer tells whose turn it is |
> | each box is ticked once | items used several times need counts, not bits |
> | the list is short | beyond about 22 items the table no longer fits |

**When there is a polynomial method.** The assignment problem itself can be solved in `O(n^3)` by the Hungarian algorithm. Bitmask DP is the tool to reach for when `n` is tiny and the rules are stranger than a plain assignment, such as "person 3 must get a job next to person 2's".

### Mistakes and misconceptions

> [!watch] Using the person index as a second dimension
> A table `dp[person][mask]` works but wastes a factor of `n`, because the person is already `popcount(mask)`.

> [!watch] Forgetting parentheses in bit tests
> `mask & 1 << j == 0` parses as `mask & ((1 << j) == 0)`. Write `(mask >> j & 1) == 0`.

> [!watch] Shifting past the width
> `1 << 40` overflows an `int`. With `n <= 20` it is safe; use `1LL << j` for wide masks.

> [!watch] Initialising dp with zero
> All costs are positive, but the program prints 0. A minimum starts from what is already in the cell, and `min(0, 7)` is 0. The zero claims that this set can be reached for nothing. Fill the table with a large value, and set only `dp[0] = 0`.

> [!watch] Adding a cost to the sentinel
> If unreached masks hold `LLONG_MAX`, then adding 4 wraps to a negative number. That number wins every minimum, and the final cost is absurd. Skip masks that are still unreached, or use a sentinel such as 10^18.

> [!watch] Going through the masks downwards
> A forward step goes from `mask` to a larger mask. If you start at the full mask, nothing has been reached yet, and only `000` is extended, at the very end. The answer stays infinite. Every step adds a bit, so counting upwards is always right.

> [!watch] Reading the full mask when there are more chores than people
> With three people and five chores only three bits get set, and `dp[11111]` is never reached. The answer is the minimum over all masks with exactly three bits. If there are more **people** than chores, swap the roles or add free chores.

### Check yourself

**1. Predict.** How many masks have exactly two jobs when `n = 4`?

<details class="answer">
<summary>Choose 2 of 4</summary>

`C(4, 2) = 6`: choose which two of the four jobs are taken.

</details>

**2. True or false.** Two different orders of assigning can give the same mask.

<details class="answer">
<summary>Look at mask 011</summary>

True. The mask records only who is assigned, not in which order. Many orders share one state, and that is why the method is fast.

</details>

**3. Find the bug.** The loop uses `c[popcount(mask) - 1][j]` when pushing forward.

<details class="answer">
<summary>Who is about to choose?</summary>

When pushing from `mask`, the chooser is person number `popcount(mask)`, counting from zero. Subtracting one is right only when pulling into a mask.

</details>

**4. What changes if...** there are more jobs than people, say 3 people and 5 jobs?

<details class="answer">
<summary>Stop at a layer</summary>

The masks have 5 bits, and the answer is the minimum over masks with exactly 3 bits set.

</details>

**5. Compute by hand.** `dp` of mask `100` in the example.

<details class="answer">
<summary>Only A has chosen</summary>

`8`. One chore is ticked, so only A has chosen, and A takes chore 3.

</details>

**6. Explain it back.** Why can the table forget who took which chore?

<details class="answer">
<summary>What does the future depend on?</summary>

The remaining people care only about which chores are still free.

</details>

### Change one thing

Ask for the **number** of optimal assignments as well. Predict the change. Keep a count next to each value: when a better value arrives, replace the count; when an equal one arrives, add it.

### Variants and extensions

- **Counting.** Add the ways instead of taking the smallest. The start value becomes 1 for the empty mask and 0 elsewhere.
- **Maximum.** Then "not reachable" must be a very small number, not a very large one.
- **Extra state** such as the last item gives [[DP-04.02]].
- **Recovering the choice** stores the job that produced each value and walks back from the full mask.

### What to practise next

- Fill the table for a 4 by 4 matrix by hand, layer by layer.
- Add path recovery to the code.
- Continue with the travelling salesman.

### Quick recap

- State is the set of used items, stored in bits.
- Whose turn: `popcount(mask)`.
- `O(2^n * n)`, fine up to `n` around 20.
- Increasing mask order is a valid order.
