---
id: DP-06.04
title: "DP over permutations with < and > signs"
level: L5
hard: false
prereqs: [DP-06.03]
cues: ["permutations matching a pattern of < and >", "count arrangements with up and down steps", "insertion DP", "rank of the last element", "prefix sums to speed up DP", "alternating permutations"]
---

> [!story] The line of children
> A teacher wants to line up `n` children of different heights. A card between each neighbouring pair says whether the next child must be **taller** or **shorter**. How many line-ups obey every card?
>
> The teacher does not need to know which child is which, only how tall the last one is compared with those already in line. That is one small number.

Counting permutations by trying them all is `n!`. The trick is to build the permutation left to right and remember only the **rank** of the last element among those placed.

### The picture: a queue that renumbers itself

> [!picture] Only the relative order matters
> When a new child joins, you do not care about actual heights yet. You care where the newcomer ranks among everyone present. Later children squeeze in between, and the ranks shift, but the comparisons already made stay true.
>
> | In the line | In the DP |
> |---|---|
> | children placed so far | length `len` |
> | the last child's rank among them | state `j` |
> | "next is taller" | new rank above `j` |
> | "next is shorter" | new rank at most `j` |
> | the finished line | every `j` at length `n` |

![The counts by rank of the last value for each length of the pattern less, greater, less.](img/perm.svg)

### The idea in plain words

**Think of relative order, not values.** After placing `len` elements, relabel them `0 .. len-1` by size. The state is the label of the last one.

**Adding an element** means choosing its rank `k` among the `len + 1`. All old labels of `k` or higher shift up by one. If the sign is `<`, the new element must exceed the last one, so `k > j`. If `>`, then `k <= j`.

**Sum a range** of old states, using prefix sums.

### A tiny example by hand

The pattern `< > <`, so four elements.

> [!pause] Before the table: predict
> With two elements and the sign `<`, what rank can the last one have?

{{trace: DP-06/perm.trace.md}}

Length 2: only rank 1, one arrangement. Length 3 with `>`: the newcomer goes below the previous one, rank 0 or 1. Length 4 with `<`: the newcomer goes above. The final counts add to `5`, the known number of "up-down-up" arrangements of four.

### The precise version

Let `d_len[j]` be the number of valid arrangements of length `len` whose last element has rank `j`. Start with `d_1[0] = 1`.

For the sign `s` between positions `len - 1` and `len`, with new rank `k` in `0 .. len-1`:

- `s = '<'`: `d_len[k] = sum of d_{len-1}[j] for j < k`.
- `s = '>'`: `d_len[k] = sum of d_{len-1}[j] for j >= k`.

With `pre[j] = d[0] + ... + d[j-1]` these are `pre[k]` and `pre[len-1] - pre[k]`.

{{code: DP-06/perm.teach.cpp region=solve}}

Rules to remember:

1. `pre` **has one extra slot,** `pre[0] = 0`.
2. **Ranks run from 0 to** `len - 1`**,** and the old ranks to `len - 2`.
3. **Keep subtractions non-negative** modulo `M`.
4. **The sign for length** `len` **is** `s[len - 2]`**.**

### Why it works

**In one breath.** A valid arrangement of length `len` is a valid relative order of the first `len - 1` plus a choice of rank for the last one.

**Proof.** Take an arrangement of `0 .. len-1` whose signs match. Remove the last element `k` and relabel the rest to `0 .. len-2`, keeping their order. The relabelled arrangement still satisfies the first `len - 2` signs. Its last element has old label `j` which maps to new label `j` if `j < k` and `j + 1` if `j >= k`. So "last-but-one is smaller than `k`" means `j < k`, and "larger than `k`" means `j >= k`. The map from arrangements to pairs (smaller arrangement, `k`) is reversible, so counting pairs counts arrangements.

**Check on the tiny example.** `d_4 = 0, 1, 2, 2`, total 5. The five are `1324, 1423, 2314, 2413, 3412`. ✓

### What it costs

`O(n^2)` time with prefix sums, `O(n)` memory. Without prefix sums it is `O(n^3)`, too slow beyond `n = 500`.

| version | per length | total |
|:---|:---:|:---:|
| direct sum | `O(n^2)` | `O(n^3)` |
| prefix sums | `O(n)` | `O(n^2)` |

For `n = 3000` the faster version does about 4.5 million steps.

### Example problem E1: the line-up

> **Problem.** Given `n` and a string of `n - 1` signs, count permutations of `1 .. n` with `p_i < p_{i+1}` where the sign is `<` and `p_i > p_{i+1}` where it is `>`. Answer modulo `10^9 + 7`.
>
> Limits: `1 ≤ n ≤ 3000`.
>
> Example: `<>` with `n = 3` gives `2`: `132` and `231`.

**Plan.** Run the recurrence, sum the last row.

**Testing.** The program was compared with enumeration of all permutations up to `n = 8`, including `n = 1` and all-equal signs.

**Contest version.**

{{code: DP-06/perm.contest.cpp region=snippet}}

**The single element.** With `n = 1` there is no sign line to read, and the answer is 1.

### Why "rank of last" is enough

The future signs compare each new element only with the one before it. Everything earlier no longer matters except through how many numbers lie below the last one. Two partial arrangements with the same length and last rank have exactly the same completions. That is the definition of a good state: it forgets what cannot affect the future.

### Worked example: a relative of the pattern

**Count permutations with exactly** `k` **ascents.** Now the sign is free, but you track how many `<` steps have happened. State `(len, ascents)`: inserting the largest new element into a permutation of length `len - 1` gives `E[len][a] = (a + 1) E[len-1][a] + (len - a) E[len-1][a-1]`. These are the Eulerian numbers. For `len = 3` they are `1, 4, 1`.

Inserting the new **largest** element is a different, equally useful viewpoint. Choose the viewpoint that makes the new element's effect simple.

### Worked example: alternating patterns

For the pattern `< > < > ...` the answers are `1, 1, 2, 5, 16, 61, 272`, the "zigzag" numbers. They grow about like `n! (2/π)^n`, so even modest `n` needs the modulus. A quick test for your code is that the first five match.

### Choosing the direction of the states

For `<` you read a prefix, for `>` a suffix. Some people prefer to keep two arrays; the one prefix array handles both, since a suffix is the total minus a prefix.

An alternative builds differences: write into `d[k]` the change from `d[k-1]` and take a running sum at the end. It is the same work, shaped differently.

### Worked example: how many rises altogether?

Now the pattern is not given, only the number of `<` signs. How many orders of four elements have exactly one rise? Insert the **largest** element last. In an order of `n - 1` elements with `k` rises there are `n` places for it:

- In front, or inside a fall: a fall `b > c` becomes `b < n > c`. In front, the number of rises stays. Inside a fall it goes up by one.
- Inside a rise: `b < c` becomes `b < n > c`. The number stays.
- At the end: one more rise.

So `k + 1` places keep the number and the other `n - k - 1` raise it by one:

`A(n, k) = (k + 1) · A(n-1, k) + (n - k) · A(n-1, k-1)`.

| elements | 0 rises | 1 | 2 | 3 | 4 |
|:---:|:---:|:---:|:---:|:---:|:---:|
| 3 | 1 | 4 | 1 | | |
| 4 | 1 | 11 | 11 | 1 | |
| 5 | 1 | 26 | 66 | 26 | 1 |

For four elements and one rise: `2 · 4 + 3 · 1 = 11`. ✓ The row adds up to 24. So a random order of four has exactly one rise with chance `11/24`.

These are the **Eulerian numbers**. Compare the two methods. Here the largest element is inserted anywhere, and only a count must be remembered. In the main method the elements are placed from left to right, and the rank of the last one is needed. Which one fits depends on whether the **places** of the signs matter.

### Worked example: drawing a random order with a given pattern

The table also lets you build a fair random order. Go backwards. Choose the rank of the last element with weights from the last row, then the rank before it with weights from the allowed part of the row above, and so on. For `<>`: the last row is `1, 1, 0`, so rank 1 or 2 with equal chance. For rank 2, the element before must have been larger: rank 2 among two. The result is `1 3 2`. For rank 1 it is `2 3 1`.

### Where the picture breaks

> [!picture] Where renumbering stops helping
> The line only compares neighbours.
>
> | The picture says | What to remember |
> |---|---|
> | each card compares neighbours | a rule about children two apart needs two ranks, a bigger state |
> | relative order is enough | a rule about actual heights, such as "first is at least 3", needs values |
> | ranks shift on insert | with repeated heights, the ranks are no longer a permutation |
> | left to right | some rules are easier inserting the largest element |

### Mistakes and misconceptions

> [!watch] Storing the real value of the last element
> "The last one is 7" does not tell which numbers are still free. You would need the set of used numbers too, `2^n` states. The rank among the first `len` elements is enough, because only the order counts, not the numbers themselves.

> [!watch] Swapping `<` and `>`
> A `<` means that the **new** element is larger, so it follows all smaller old ranks. If both cases are swapped, the total is even right, because turning all values around is a mirror image. But each entry is wrong: `1, 1, 0` instead of `0, 1, 1` for `><`. A question about the last element shows it.

> [!watch] pre built from new instead of old
> The new row is still empty when you build the running sums. If you build them from it, all sums are 0, and the program counts 0 orders for every pattern. The sums describe the **previous** row. Build `pre` first, then write the new row, then swap.

> [!watch] Off by one in the range for >
> The old ranks `j >= k` map to labels above `k`; `j = k` belongs here.

> [!watch] Prefix sums without the modulus
> Entries near 10^9 fit in an `int`, but the third one added passes 2.1·10^9 and turns the sum negative. Even with `long long`, reduce after each addition. The difference of two prefixes can be negative, so add the modulus there.

> [!watch] Returning a single entry
> For `><` the last row is `0, 1, 1`. If you return only the entry for the highest rank, you get 1. The arrangements 213 and 312 end with different ranks. Add up the complete row.

> [!watch] Confusing signs and elements
> A pattern with 3 signs belongs to 4 elements. If you run the loop only up to the third element, `<<` is counted instead of `<<<`, and for `<><` you get 2 instead of 5. The start is one element with one arrangement, and each sign adds one.

### Check yourself

**1. Predict.** The answer for `<<<`?

<details class="answer">
<summary>Sorted only</summary>

`1`: only the rising order fits.

</details>

**2. True or false.** Reversing all signs keeps the count.

<details class="answer">
<summary>Complement</summary>

True. Replace each value `v` by `n + 1 - v`. Every rise becomes a fall, and no arrangement is lost.

</details>

**3. Find the bug.** `next[k] = s == '<' ? pre[k + 1] : pre[len-1] - pre[k + 1];`

<details class="answer">
<summary>Ranges</summary>

`pre[k + 1]` also includes the old rank `k`. The new element must be larger, so only `j < k` counts: `pre[k]`.

</details>

**4. What changes if...** a sign may be `?`, either way?

<details class="answer">
<summary>Both ranges</summary>

Then every old rank fits: `next[k] = pre[len-1]`, the complete sum, for every `k`.

</details>

**5. Compute by hand.** `><` for three elements.

<details class="answer">
<summary>Low in the middle</summary>

Two: `213` and `312`.

</details>

**6. Explain it back.** Why does the state not need the earlier ranks?

<details class="answer">
<summary>Future only</summary>

The next sign compares only with the last element. The earlier ones are already in the right order.

</details>

### Worked example: all four patterns of length three

For three elements there are four sign patterns, and the counts must add to `3! = 6`, since every permutation has exactly one pattern.

| pattern | permutations | count |
|:---:|:---|:---:|
| `<<` | 123 | 1 |
| `<>` | 132, 231 | 2 |
| `><` | 213, 312 | 2 |
| `>>` | 321 | 1 |

This identity is a strong test for any implementation: run all `2^(n-1)` patterns for `n = 7` and check that the answers add to `5040`.

### The same idea with inclusion–exclusion

If every sign is `<`, there is one permutation. A `>` sign can be read as "no constraint, minus the cases with `<`". Expanding all `>` signs this way leaves only patterns made of `<` and "free". Such a pattern splits the positions into increasing blocks of lengths `l1, l2, ...`, and the count is the multinomial `n! / (l1! l2! ...)`. That gives another `O(n^2)` DP, on the position where the last block starts, with alternating signs.

It is useful when the question is about subsets of the signs, and it shows that the two techniques of this article connect.

### Why the order of ranks can be read either way

Some solutions define `j` as the rank counted from the top. All formulas mirror. Pick one convention, write it in a comment, and test it on `<` with `n = 2`: the only permutation is `12`, so the state with the larger rank must hold 1. If your array says rank 0 holds it, the convention or the signs are flipped.

### Memory and speed

Only the previous row is needed, so two vectors of size `n` suffice. The inner loop is a single pass with no branches apart from the sign, chosen once per row. A program for `n = 10^4` does about `5 * 10^7` steps and runs comfortably.

### Change one thing

Require `p_i < p_{i+1}` to hold **at least** `k` times, instead of a fixed pattern. Predict the state. Add the count of ascents as a second dimension and use the Eulerian recurrence.

### Variants and extensions

- **Inclusion–exclusion** on `>` signs gives another `O(n^2)` method.
- **Free places.** A `?` allows both signs: add the results for `<` and `>`.
- **Up and down in turn.** The pattern `<><>…` counts zigzag permutations: 1, 1, 2, 5, 16, 61 for `n = 1…6`.
- **Sequences with bounded values** use the same prefix trick.

### What to practise next

- Fill the rows for `><>` by hand.
- Check the zigzag numbers with your code.
- Continue with large states under a modulus.

### Quick recap

- Build left to right; keep the rank of the last.
- `<` sums lower ranks, `>` sums the rest.
- Prefix sums make it `O(n^2)`.
- Sum the final row.
