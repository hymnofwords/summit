---
id: DS-11.06
title: "Add/remove functions"
level: L5
hard: false
prereqs: [DS-11.05]
cues: ["add and remove", "maintain answer incrementally", "frequency of frequencies", "sum of count squared times value", "rollback instead of remove", "cheap update of answer"]
---

> [!story] The party host's tally
> A host keeps a running score for the guests in the room: for each family name, the square of the number present, times a weight. Guests arrive and leave one at a time.
>
> The host never recounts the room. When a guest walks in, only that family's term changes: take the old term out, put the new one in.

In Mo's algorithm the whole problem lives in two small functions. `add` brings one element into the window, `remove` takes one out, and both keep the answer correct.

### The picture: one term changes

> [!picture] Ledger of families
> The score is a sum of one term per family. A guest changes exactly one term.
>
> | At the party | In the code |
> |---|---|
> | the room | the current window |
> | family tally | `count[v]` |
> | running score | `current` |
> | a guest arrives | `add(i)` |
> | a guest leaves | `remove(i)` |

![The window drops one element on the left and gains one on the right.](img/addremove.svg)

### The idea in plain words

**Write the answer as a function of the counts.** For example `sum over v of count[v]^2 x v`.

**Work out the change for one element.** `(c+1)^2 - c^2 = 2c + 1`, so adding `v` changes the score by `(2c + 1) x v`.

**Make** `remove` **the mirror of** `add`**.** Decrease the count first, then subtract the same expression.

### A tiny example by hand

The values are added one at a time: `3, 1, 3, 3`, then `3` and `1` are removed.

> [!pause] Before the table: predict
> By how much does the score change when the third 3 arrives?

{{trace: DS-11/addremove.trace.md}}

The third 3 finds two already there: `(2 x 2 + 1) x 3 = 15`. Removing it later subtracts the same 15, so the score returns to what it was.

### The precise version

Let `c = count[v]` before the change.

- **add v:** `current += (2c + 1) * v`, then `c + 1`.
- **remove v:** first `c - 1`, then `current -= (2 * (c - 1) + 1) * v`.

{{code: DS-11/addremove.teach.cpp region=solve}}

Rules to remember:

1. **Use the count before adding, after removing.**
2. `remove` **undoes** `add` **exactly.**
3. **Keep** `current` **in 64 bits.**
4. **Keep both functions** `O(1)` if at all possible.

### Why it works

**In one breath.** The score is a sum of independent terms, and only one term depends on the element that moves.

**Proof.** Before adding, `current` equals the sum over all values of `count^2 x value`. Adding `v` changes `count[v]` from `c` to `c + 1` and nothing else, so the sum changes by `((c+1)^2 - c^2) v = (2c+1) v`. Removal is the reverse step. By induction over pointer moves, `current` is correct at every moment, in any order of moves.

**Order does not matter.** The score depends only on which elements are present, not on the route taken. That is why Mo may visit windows in any order.

**Check on the tiny example.** Window `3 1 3 3`: `9 x 3 + 1 x 1 = 28`. ✓

### What it costs

Each move is a few arithmetic operations and one array access. With `6 * 10^7` moves, that is well under a second. A `std::map` in place of the array adds a factor of `log` and cache misses, and often turns a pass into a time limit.

### Example problem E1: the power of a range

> **Problem.** For each query `(l, r)`, print `sum over distinct v of (occurrences of v)^2 x v`.
>
> Limits: `1 ≤ n, q ≤ 10^5`, `1 ≤ a_i ≤ 10^6`.
>
> Example: `1 1 1 1 1`, query `(1,5)` gives `25`.

**Plan.** Mo with the update above.

**Testing.** The program was compared with a map per query.

**Contest version.**

{{code: DS-11/addremove.contest.cpp region=snippet}}

**Overflow check.** `10^5` copies of `10^6` gives `10^16`, which needs 64 bits.

### Frequency of frequencies

To ask "how often does the most common value occur?", keep `count[v]` and also `howMany[c]`, the number of values with count `c`, and a variable `mode`.

- add: `--howMany[c]; ++howMany[c+1]; if (c+1 > mode) mode = c+1;`
- remove: `--howMany[c]; ++howMany[c-1]; if (c == mode && howMany[c] == 0) --mode;`

The mode can drop by only one step, because the removed value now has count `c - 1`. Both functions stay `O(1)`.

### When the answer is a minimum

"Smallest value present" is easy to add and hard to remove. Two options.

**A structure on values.** Keep value blocks: add and remove in `O(1)`, read in `O(√V)`. Mo does many updates and few reads, so this fits.

**Rollback Mo.** Arrange queries so that within a block the right pointer only grows. For each query, add the left part, read the answer, then **undo** those additions by restoring saved values. No true removal is ever needed. Short queries inside one block are answered by brute force.

### Pairs with a given XOR

Count pairs `i < j` in the range with `p_i xor p_j = k` for prefix values `p`. Adding `x`: `current += count[x ^ k]`, then `++count[x]`. Removing: `--count[x]`, then `current -= count[x ^ k]`. When `k = 0`, the order matters: the element must not pair with itself, and the two lines above guarantee it.

### Designing add and remove: a checklist

1. Write the answer as a formula in the counts.
2. Change one count by one, and simplify the difference.
3. Place the line that reads the count before or after the change, so that it uses the smaller of the two values.
4. Check that add followed by remove leaves every variable unchanged.
5. Check an empty window gives 0 or whatever the empty answer should be.

Step 4 is worth writing as a throwaway test: add a random element and remove it, and assert that `current` is the same.

### Worked example: a value that occurs as often as it says

How many values `v` occur in the window exactly `v` times? For 3, 1, 3, 3 these are 1 and 3. With one more 3, only the 1 remains.

Changing one count can only affect one value. So look at the value **before** and **after** the change:

- `add(v)`: if `count[v] == v`, lower the answer. Raise the count. If now `count[v] == v`, raise the answer.
- `remove(v)`: the same, but lower the count in the middle.

| step | counts of 1 and 3 | answer |
|:---|:---:|:---:|
| add 3 | 0, 1 | 0 |
| add 1 | 1, 1 | 1 |
| add 3 | 1, 2 | 1 |
| add 3 | 1, 3 | 2 |
| add 3 | 1, 4 | 1 |
| remove 3 | 1, 3 | 2 |

The scheme "take out the old contribution, change, put in the new one" works for **every** score that is a sum over values. You do not have to find a formula for the difference. And `remove` is the exact mirror image of `add`, which prevents most mistakes.

### Worked example: when left and right differ

For inversions the side matters. Take the window 2, 3 and add a 1 on the **right**: it forms pairs with all greater values already present, so 2 new ones. Add the 1 on the **left** instead: it forms pairs with all smaller ones, so none.

So you need four functions, and each asks how many values in the window are smaller or greater. A Fenwick tree over the values gives this in `O(log n)`, and the total becomes `n √q log n`. For `10^5` that is around 500 million steps, close to the limit. Before you accept it, look at the balance: there are many additions and few answers. A block structure with quick updates and slower reads can move the logarithm away from the frequent operation.

### Where the picture breaks

> [!picture] Where one term is not enough
> The score must change locally.
>
> | The picture says | What to remember |
> |---|---|
> | one family, one term | answers about gaps between values touch neighbours |
> | leaving undoes arriving | minima and maxima need extra structures |
> | order of arrival is irrelevant | stacks and unions depend on order; use rollback |
> | cheap bookkeeping | a set in each function may dominate the whole run |

### Mistakes and misconceptions

> [!watch] Using the new count in `add`
> The score is the sum of `count² · v`. The third 3 adds `(2 · 2 + 1) · 3 = 15`. If the count is raised first, the formula uses 3 and adds 21, which is `2v` too much. Change the score first, then the count.

> [!watch] A `remove` that does not mirror `add`
> Two copies of 3 score 12. Removing one should leave 3, a drop of 9. With the old count 2 the formula gives `(2 · 2 + 1) · 3 = 15`, and the score falls to -3. Lower the count first, then subtract `(2 · count + 1) · v`. Test: add and remove everything, the score must be 0.

> [!watch] Keeping the score in an `int`
> 100,000 copies of the value 10^5 give `10^10 · 10^5 = 10^15`. The product already overflows when `count` and `v` are both `int`. Use `long long` for the score, and convert before multiplying.

> [!watch] Removing something that is not there
> A count of -1 is the sign. The function itself is usually right: the main loop shortened the window before extending it. While testing, put `assert(count[v] > 0)` at the top of `remove`; it finds the wrong order at once.

> [!watch] Recomputing the answer in a loop
> A loop over all counts after each move costs `k` steps, and there are about `n√q` moves. For 1,000 different values that is 1,000 times slower. Find the **change** caused by one element. If you cannot, this method does not fit the question.

> [!watch] Counting in a map
> Values up to 10^9 do not fit as array indices, so a map looks natural. It makes each of the 6·10^7 moves about 50 times slower. Sort the distinct values once, replace each by its rank, and keep the original in a second array for the score.

> [!watch] Updating a maximum on removal
> The window holds 5 and 9, with the stored maximum 9. After removing 9, nothing tells you that 5 is next. Adding is easy for a maximum, removing is not. Use counts per block of values, or the variant of Mo that only adds and then rolls back.

### Check yourself

**1. Predict.** Adding a fourth copy of value 5 changes the score by?

<details class="answer">
<summary>2c + 1</summary>

`7 x 5 = 35`.

</details>

**2. True or false.** The final score depends on the order of additions.

<details class="answer">
<summary>Only contents</summary>

False. The score depends only on the final counts: it is the sum of `count² · v`. Each order of additions leads to the same counts.

</details>

**3. Find the bug.** `remove: current -= (2*count[v]+1)*v; --count[v];`

<details class="answer">
<summary>Order</summary>

The count must fall first: `--count[v]`, then subtract `(2 · count[v] + 1) · v`. With two copies of 3 the wrong order subtracts 15 instead of 9.

</details>

**4. What changes if...** the score is the number of values occurring exactly twice?

<details class="answer">
<summary>Two checks</summary>

On each change, subtract one if the old count was 2 and add one if the new count is 2.

</details>

**5. Compute by hand.** Score of window `2 2 5`.

<details class="answer">
<summary>Squares</summary>

`4 x 2 + 1 x 5 = 13`.

</details>

**6. Explain it back.** Why can the mode fall by at most one?

<details class="answer">
<summary>The removed value</summary>

Removing one element lowers one count by one. The value that had the top count `mode` still has `mode - 1` copies, so the new top is at least that.

</details>

### A worked trace for the mode

Keep `count`, `howMany` and `mode`. Add the values `7, 7, 2`, then remove one 7.

1. Add 7: its count goes from 0 to 1, `howMany[1] = 1`, mode 1.
2. Add 7: its count goes to 2. `howMany[1]` falls to 0, `howMany[2]` becomes 1, mode 2.
3. Add 2: its count goes to 1, `howMany[1] = 1`, mode stays 2.
4. Remove 7: its count falls to 1. `howMany[2]` becomes 0 while the mode is 2, so the mode drops to 1. Now `howMany[1] = 2`.

Step 4 never needs a search. The value that left the top level landed one level below, so that level is occupied.

### Keeping the functions small

The two functions run tens of millions of times. A few habits keep them fast.

- Compress values once, before the loops, so that `count` is an array indexed by small numbers.
- Replace `a[i]` by its compressed code in the array itself, to avoid a second lookup.
- Keep `count` as `int` even when the answer needs `long long`; a smaller table fits better in cache.
- Avoid division and maps inside them.

### When removal is the hard part

A disjoint-set union is the clearest example. Adding an edge is a single union. Removing an arbitrary edge is not supported. Rollback works because removals happen in the reverse order of additions: save each changed cell on a stack, and pop to restore.

So ask of your structure two questions. Can it add? Can it undo the last addition? If both are yes, rollback Mo applies even though true removal does not exist. It costs one extra stack and a short brute force for the queries that fit inside a single block.

### Testing the pair

Take a random multiset. Apply `add` to all elements in one order, note the answer, then rebuild it in a shuffled order. The answers must match. Then remove half the elements and compare with a fresh build of the other half. These two checks catch nearly every mistake in the functions before Mo is involved.

### Change one thing

The score is `count[v]^3 x v`. Predict the change on adding. `(3c^2 + 3c + 1) x v`, still `O(1)`; watch the overflow, since `10^15 x 10^6` no longer fits in 64 bits, so check the limits.

### Variants and extensions

- **Counts of counts.** Keep `cnt[x]` and `how[c]`, the number of values that occur `c` times. Both change in one step.
- **Median or `k`-th value.** Split the values into blocks and store the count per block. Changes cost 1, the search costs `√n`.
- **Joining groups.** A DSU cannot remove an edge from the middle, but it can undo the last ones ([[DS-16.06]]).
- **Bitsets** for "is value present" combined across queries.
- If adding is easy but removing is not, as with a maximum, use the version without removals: [[DS-16.06]].

### What to practise next

- Write `add` and `remove` for the mode.
- Test that they are inverses.
- Continue with few distinct sizes.

### Quick recap

- The answer changes by one term.
- Mirror `add` in `remove`.
- Read the smaller count.
- Keep both `O(1)`.
