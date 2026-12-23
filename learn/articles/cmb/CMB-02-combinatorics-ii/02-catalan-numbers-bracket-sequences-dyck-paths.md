---
id: CMB-02.02
title: "Catalan numbers (bracket sequences, Dyck paths)"
level: L4
hard: false
prereqs: [CMB-01]
cues: ["Catalan number", "balanced bracket sequences", "Dyck path", "never go below zero", "count binary trees", "ways to triangulate", "non-crossing handshakes", "stack-sortable sequences", "ballot problem"]
---

> [!story] The café queue
> A café has an empty till. Six customers arrive in a line. Three pay with a 5 coin and three pay with a 10 note for a 5 coffee, so each note-payer needs a coin in change. In how many arrival orders does the barista never run out of coins?
>
> Write `(` for a coin and `)` for a note. The barista survives exactly when the string is a balanced bracket sequence. There are five good orders for three of each. For twenty of each there are 6,564,120,420.

Balanced brackets, mountain paths that stay above ground, binary trees and triangulations all give the same sequence: `1, 1, 2, 5, 14, 42, 132, ...`. These are the **Catalan numbers**. This section derives them by reflecting the bad paths.

### The picture: a walker and a mirror

> [!picture] A walk that must not go underground
> A walker takes `n` steps up and `n` steps down and finishes at ground level. A walk is good if the walker never goes underground. For a bad walk, hold a mirror at the first moment below ground, and flip every step up to that moment.
>
> | On the hill | In the string |
> |---|---|
> | a step up | `(` |
> | a step down | `)` |
> | height | brackets opened and not closed |
> | going underground | a `)` with nothing to close |
> | flipping the start | swapping `(` and `)` in the first bad prefix |

![A path dips below the ground after three steps. Mirroring those three steps makes a path ending two units higher.](img/dyck.svg)

### The idea in plain words

**Count all walks and subtract the bad ones.** All walks with `n` ups and `n` downs number `C(2n, n)`. Every bad walk, after flipping its first bad prefix, becomes a walk that ends two units higher, with `n + 1` ups and `n - 1` downs. The flip is reversible. So there are exactly as many bad walks as walks of that second kind, `C(2n, n + 1)`.

### A tiny example by hand

> [!pause] Before the table: predict
> Out of the 20 strings with three of each bracket, how many are good? Guess, then count the rows marked "never".

{{trace: CMB-02/catalan.trace.md}}

Five strings never dip. The other fifteen, once mirrored, each hold four `(` and two `)`. There are `C(6, 4) = 15` such strings, and each appears exactly once in the right column. So the good count is `20 - 15 = 5`.

### The precise version

**Catalan numbers.** `C_n = C(2n, n) - C(2n, n + 1) = C(2n, n) / (n + 1)`, with `C_0 = 1`.

**Recurrence.** `C_n = sum over i = 0..n-1 of C_i * C_(n-1-i)`. The first bracket opens a pair; `i` pairs go inside it, and `n - 1 - i` pairs go after it.

**With a given start.** If a prefix is already written, with height `h` (opens not closed), `up` opens still to place and `L` characters left, the good endings number `C(L, up) - C(L, up + h + 1)`.

{{code: CMB-02/catalan.teach.cpp region=solve}}

Rules to remember:

1. **Check the prefix first.** If it already dips, or uses more than `n` opens, the answer is `0`.
2. **Do not divide by** `n + 1` **under a modulus** unless it is invertible; subtracting two binomials avoids the division.
3. **The recurrence needs** `O(n^2)`**,** the formula `O(n)`.
4. `C_n` **grows like** `4^n / n^1.5`**,** so reduce modulo from the start.

### Why it works

**In one breath.** Flipping up to the first dip is a perfect matching between bad paths and paths that end at height 2.

**Proof of the reflection.** Take a bad string and its first prefix that ends at height `-1`. Swap every bracket in that prefix. Its height changes from `-1` to `+1`, and the rest of the string is unchanged, so the whole string now ends at height `+2`: it has `n + 1` opens and `n - 1` closes. In the other direction, any string that ends at `+2` must first reach `+1` somewhere. Swapping up to that first moment gives back a bad string. The two operations undo each other.

**The general form.** From height `h`, a path dips below zero when it reaches `-1`. Reflect about `-1`: a path that starts at `h` and dips is matched with a path that starts at `-2 - h`. It needs `h + 1` more ups than before, giving `C(L, up + h + 1)` bad endings.

**The closed form.** `C(2n, n + 1) = C(2n, n) * n / (n + 1)`, so the difference is `C(2n, n) / (n + 1)`.

**Check on the tiny example.** `20 - 15 = 5 = 20 / 4`. ✓

### What it costs

With factorial tables, one value costs `O(1)` after `O(n)` setup. The recurrence costs `O(n^2)`, fine for `n` up to about `5000`. Note that `C_35` already passes `64` bits, so use a modulus or big integers.

### Example problem E1: the café with customers already served

> **Problem.** The café sees `2n` customers. The first few have already paid, written as a string of `(` and `)`. In how many ways can the rest arrive without the till running out? Answer modulo `10^9 + 7`.
>
> Limits: `0 ≤ n ≤ 10^6`.
>
> Example: `n = 3` and no one yet gives `5`; `(((` gives `1`.

**Plan.** Validate the prefix, compute the current height, then apply the reflected count.

**Testing.** The program was compared with a brute force over all `2^(2n)` strings for `n <= 8`, including broken prefixes.

**Contest version.**

{{code: CMB-02/catalan.contest.cpp region=snippet}}

**Cost.** `O(n)` time and memory.

### Where else the numbers appear

The same recurrence means the same sequence.

| object with size `n` | why it splits the same way |
|:---|:---|
| binary trees with `n` nodes | the root splits into left and right subtrees |
| triangulations of an `(n+2)`-gon | the triangle on one side splits the rest |
| non-crossing handshakes of `2n` people round a table | the first person's partner splits the circle |
| stack output orders of `1..n` | push is `(`, pop is `)` |
| products of `n+1` factors, bracketed | the last multiplication splits |

When a problem splits into a "left part" and a "right part" whose sizes add to `n - 1`, test the first few values against `1, 1, 2, 5, 14`.

**The ballot problem** is the same idea. If candidate A gets `a` votes and B gets `b < a`, the number of counting orders in which A is always strictly ahead is `(a - b) / (a + b) * C(a + b, a)`.

### Worked example: a stack in a train yard

Wagons 1, 2, 3 arrive in this order. Each is pushed into a dead-end track, and at any time the last one may leave. Which orders can leave the yard?

Write `(` for "push" and `)` for "leave". Then every balanced string gives one order: `((()))` gives 3 2 1, `(()())` gives 2 3 1, `(())()` gives 2 1 3, `()(())` gives 1 3 2, `()()()` gives 1 2 3. That makes 5 of the 6 orders. Missing is `3 1 2`. If 3 leaves first, 1 and 2 are both in the track with 2 on top. So 2 must leave before 1.

In general an order is possible exactly when no three of its numbers have the pattern "large, small, middle". With this you can test an order in `O(n)`: just play it with a real stack.

### A second proof by turning

The mirror proof is elegant, but here is one that some people find easier to remember. Take one opening bracket more than closing ones: `n + 1` of `(` and `n` of `)`. Write the string on a **ring**. Then exactly one starting point makes the balance stay above zero all the time.

Why exactly one? Draw the balance along the ring as a mountain path that rises by one per round. Start right after the **last** lowest point. From there the path never returns to that height. Every other start does.

There are `C(2n+1, n)` strings and `2n + 1` starting points per ring, all different. So `C(2n+1, n) / (2n+1)` good strings. Each begins with a `(`, and without it a balanced string remains. For `n = 3`: `35 / 7 = 5`. ✓

The same trick, called the **cycle lemma**, works for other step sizes, where no mirror is available. For example, it counts trees in which every inner node has three children: `C(3n, n) / (2n + 1)`, that is 1, 3, 12, 55 for `n = 1` to 4.

### Where the picture breaks

> [!picture] Where the mirror stops helping
> Reflection handles one boundary. Other shapes need more.
>
> | The picture says | What to remember |
> |---|---|
> | one floor to stay above | a floor and a ceiling need repeated reflections or a DP |
> | steps are only up or down | flat steps give Motzkin numbers |
> | all brackets are one kind | with `t` kinds, multiply by `t^n` |
> | paths start at ground | a general start needs the `h + 1` shift, not the plain formula |

### Mistakes and misconceptions

> [!watch] Counting all strings with equal brackets
> `C(2n, n)` includes `)(`. For `n = 1` it gives `2`, but only `()` is valid.

> [!watch] Testing only the total
> `())(()` has three of each kind, but after the third character more are closed than opened. A counter that looks only at the end calls it good. Test after **every** character that the balance is not negative.

> [!watch] Integer division under a modulus
> `C(2n, n) / (n + 1)` on residues is not division. Use the difference, or multiply by the inverse of `n + 1`.

> [!watch] Setting `C_0` to 0
> Each term of the recurrence is a product, and `C_1 = C_0 · C_0`. With 0 at the start, all values are 0. The empty string counts as one valid string, so `C_0 = 1`.

> [!watch] Shifting by h instead of h + 1
> The mirror is at `-1`, not at `0`. With `h = 0` the bad count must be `C(L, up + 1)`.

> [!watch] Using the formula when a beginning is given
> `C_3 = 5` counts from an empty start. After `(((` only `)))` fits, a single ending. After `(` there are still 5. For a given beginning you need the version with a start height from [[CMB-04.03]].

> [!watch] Putting in the length instead of the number of pairs
> "Bracket strings of length 6" means three pairs, so `C_3 = 5`. With `C_6` you print 132. And for an odd length the answer is 0, not "half, rounded down". Halve the length first.

### Check yourself

**1. Predict.** What is `C_4`?

<details class="answer">
<summary>Use the formula</summary>

`C(8, 4) / 5 = 70 / 5 = 14`.

</details>

**2. True or false.** With one `(` already written and `n = 2`, there are two completions.

<details class="answer">
<summary>List them</summary>

True: `(())` and `()()`.

</details>

**3. Find the bug.** A DP sets `C[n] = sum C[i] * C[n - i]`.

<details class="answer">
<summary>Which size is used up?</summary>

One pair is the outer one, so the second index is `n - 1 - i`. With `n - i` the sum includes `C[n]` itself.

</details>

**4. What changes if...** the till starts with `k` coins?

<details class="answer">
<summary>Move the floor</summary>

That is the same as height `h = k` at the start: `C(2n, n) - C(2n, n + k + 1)`.

</details>

**5. Compute by hand.** How many rooted binary trees have 3 nodes?

<details class="answer">
<summary>Catalan</summary>

`C_3 = 5`.

</details>

**6. Explain it back.** Why does the mirrored string end at height 2?

<details class="answer">
<summary>Change in height</summary>

The prefix height turns from `-1` into `+1`, adding `2`, and the rest is unchanged.

</details>

### Worked example: the k-th bracket sequence

The completion count does more than count. It can build the `k`-th balanced string in dictionary order, with `(` before `)`, without listing the earlier ones.

Find the 4th string for `n = 3`, so `k = 4`. Each step asks one question: how many strings start with what I have plus `(`?

| built so far | strings starting with built + `(` | decision | k left |
|:---|:---:|:---|:---:|
| (nothing) | 5 | 4 <= 5, write `(` | 4 |
| `(` | 3 | 4 > 3, write `)`, subtract 3 | 1 |
| `()` | 2 | 1 <= 2, write `(` | 1 |
| `()(` | 1 | 1 <= 1, write `(` | 1 |

The last two brackets are forced, giving `()(())`. The list in order is `((()))`, `(()())`, `(())()`, `()(())`, `()()()`, and the 4th entry agrees.

The step that trips people is the second one. The block for prefix `((` holds three strings, not two, because `(())()` also begins with `((`. Its size is `C(4, 1) - C(4, 4) = 3`. Always take block sizes from the formula, never from memory.

The algorithm is: at each position, ask how many strings begin with the current prefix plus `(`. If `k` is at most that number, write `(`. Otherwise subtract it and write `)`. It runs in `O(n)` calls.

### A faster one-step recurrence

`C_(n+1) = C_n x 2(2n+1) / (n+2)`. From `C_3 = 5`: `5 x 14 / 5 = 14`. From `14`: `14 x 18 / 6 = 42`. The division is always exact in whole numbers. Under a modulus, divide by multiplying with the inverse of `n+2`.

### Change one thing

Allow the till to owe exactly one coin, so height `-1` is fine but `-2` is not. Predict the count for `n = 3`. Mirror at `-2`: bad strings are those with `n + 2` opens, so the answer is `C(6, 3) - C(6, 5) = 20 - 6 = 14`.

### Variants and extensions

- **Ballot sequences** with unequal counts use the same mirror.
- **Narayana numbers** split the Catalan count by the number of peaks.
- **Generating functions** give the recurrence a closed form.
- **Stack permutations** explain which orders a stack can produce.

### What to practise next

- Draw all five paths for `n = 3`.
- Prove the recurrence by the first matching bracket.
- Continue with inclusion–exclusion.

### Quick recap

- `C_n = C(2n, n) - C(2n, n+1)`.
- Recurrence: split at the first pair.
- With a prefix at height `h`, subtract `C(L, up + h + 1)`.
- Reflect at the first dip.
