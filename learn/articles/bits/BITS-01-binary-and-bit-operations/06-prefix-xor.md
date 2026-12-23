---
id: BITS-01.06
title: "Prefix XOR"
level: L2
hard: false
prereqs: [BITS-01.05]
cues: ["prefix XOR", "prefix xor array", "xor of a range", "xor of a subarray", "P[r] ^ P[l]", "equal prefixes", "stretch with xor zero", "count subarrays with xor zero", "xor difference array", "range xor update", "apply xor to a range", "offline updates then read", "prefix sums with xor", "cumulative xor", "xor from l to r"]
---

### Prefix sums, with xor in place of plus

You know the prefix-sum trick from [[DS-02]]: store `P[i]`, the sum of the first `i` values, and then the sum of any stretch is a difference of two prefixes, `P[r] − P[l]`. Each question costs one subtraction instead of a loop.

The same trick works for **any operation that can be undone**. Addition is undone by subtraction. And xor is undone by xor (fact 4 of the last section). So replace `+` by `^` everywhere and you get **prefix xor**:

- `P[0] = 0`, and `P[i + 1] = P[i] ^ a[i]`, the xor of the first `i + 1` values.
- The xor of the stretch `a[l], …, a[r − 1]` is `P[r] ^ P[l]`.

Why does the second line work? `P[r]` is the xor of everything before position `r`. `P[l]` is the xor of everything before position `l`. The values before `l` appear in both, so in `P[r] ^ P[l]` they appear twice and cancel (fact 2). What is left is exactly the values from `l` to `r − 1`.

This section takes the idea a little further than the sum version, because xor has one extra property that makes it more useful: **a stretch has xor zero exactly when its two end prefixes are equal**. That turns "find or count stretches with xor 0" into a search for equal numbers in the prefix array. It then covers the mirror image of prefix xor: a **difference array for xor**, which applies many "xor `x` onto a range" updates in `O(1)` each and reads the final array once at the end.

> [!picture]
> **Everyday picture: a hallway with a flip switch on every post, and a lamp that shows the state so far.** You walk down a long hallway. At each post there is a switch you may have to flip, and the lamp shows the combined state after each post. To know what happened between post 3 and post 9, you do not need to re-walk the stretch. Compare the lamp at post 9 with the lamp at post 3: the switches before post 3 were flipped in both readings and cancel, so the difference between the two readings is the effect of the posts in between.
>
> | In the hallway | In the program |
> |---|---|
> | the post number | the index `i` |
> | the switch at post `i` | the value `a[i]` |
> | the lamp after post `i` | the prefix xor `P[i + 1]` |
> | the lamp at the door | `P[0] = 0` |
> | the effect between two posts | `P[r] ^ P[l]` |
> | the lamp shows the same state at two posts | the stretch between them has xor 0 |

![The values 5, 3, 6, 2, 7, 1 and 4 with their prefix xors 0, 5, 6, 0, 2, 5, 4 and 0. The stretch of positions 1 to 3 has xor 2 xor 5, which is 7.](img/hallway.svg)

### The idea in plain words

**Building the prefix array.** One pass, `O(n)`: `P[0] = 0`, `P[i + 1] = P[i] ^ a[i]`. The array has `n + 1` entries, one more than the input, and the leading zero means that a stretch starting at position 0 needs no special case.

**A range query.** With half-open ranges `[l, r)`, the answer is `P[r] ^ P[l]`. With closed ranges `[l, r]`, it is `P[r + 1] ^ P[l]`. Pick one convention and keep it throughout. An empty range (`l = r`) gives `P[l] ^ P[l] = 0`, which is the correct xor of nothing.

**Zero-xor stretches.** The stretch `[l, r)` has xor 0 if and only if `P[l] ^ P[r] = 0`, that is, if and only if `P[l] = P[r]`. So the stretches with xor zero correspond to **pairs of equal prefixes**. If the value `v` occurs `c` times among `P[0], …, P[n]`, it gives `c·(c − 1)/2` such stretches, the counting rule of [[DS-01.03]]. To count them all, walk through the prefixes keeping a map from value to how many times it has been seen: when you meet `P[i]`, add the count already stored for it, then increase the count. To find the **longest** such stretch, store the **first** position where each value occurred, and compare `i − first[P[i]]`.

The same reasoning applies to the family "stretches whose xor equals `k`": you need `P[l] = P[r] ^ k`, so look up `P[r] ^ k` in the map ([[DS-01.03]]). Counting stretches with a given sum uses the same shape of argument, and the prefix-sum article mentions it too.

**Why not use prefix sums?** For a stretch xor you cannot subtract: `(a ^ b) − (a ^ c)` means nothing. Prefix xor gives something prefix sums cannot: the xor of a stretch. And xor has a special advantage: values stay inside the same bit-width, so there is **no overflow**, ever.

**The xor difference array.** Now flip the direction. You have an array of `n` cells, starting at zero, and many updates of the form "xor the value `x` into every cell from `l` to `r`". Doing each by a loop costs `O(n)`. The **difference array** `D` makes an update `O(1)`: 

- `D[l] ^= x` and `D[r + 1] ^= x`.

At the end, one pass of running xor, `a[i] = D[0] ^ D[1] ^ … ^ D[i]`, rebuilds the cells. Why it works: the running xor at position `i` has seen `D[l] = x` for every update whose range started at or before `i`, and has seen the second `x` (at `r + 1`) for every update whose range ended before `i`. An update that covers `i` has been seen once, so `x` stays in. An update that finished before `i` was seen twice, and cancels. An update that starts after `i` has not been seen. So the running xor at `i` is the xor of exactly the updates covering `i`.

This is the xor version of the sum difference array in [[DS-02]], and it is simpler: both ends use the same operation, and no minus sign is needed.

**Reading answers about the final array.** Once you have the final cells, you can build their prefix xor and answer range questions as before. For questions about the whole array (the xor of all cells, their sum, their maximum), one pass is enough.

### The precise version

Building the prefix array, and a query from two prefixes:

{{code: BITS-01/prefxor.cpp region=build-prefix-xor}}

{{code: BITS-01/prefxor.cpp region=range-xor}}

Counting stretches with xor zero, and finding the longest:

{{code: BITS-01/prefxor.cpp region=zero-xor-stretches}}

Many range updates by xor, applied in `O(1)` each and read once:

{{code: BITS-01/prefxor.cpp region=xor-range-update}}

{{trace: BITS-01/prefxor.trace.md}}

The first table builds the prefix xors of `5 3 6 2 7 1 4`. The second answers five range queries two ways, by a loop and by two prefixes. The next lines count the stretches with xor 0 in `3 5 6 3 5 6 1`: the prefixes are `0 3 6 0 3 6 0 1`, with five equal pairs, and the longest stretch has length 6. The last two tables apply three updates to eight cells, showing the final values and the difference array. The program compared everything with double loops on 3,000 random arrays.

### Example 1 · Range queries from two prefixes

The array is `5 3 6 2 7 1 4`. The prefix xors are:

| `i` | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---|---|---|---|---|---|---|---|
| `P[i]` | 0 | 5 | 6 | 0 | 2 | 5 | 4 | 0 |

(`P[1] = 5`, `P[2] = 5 ^ 3 = 6`, `P[3] = 6 ^ 6 = 0`, `P[4] = 0 ^ 2 = 2`, `P[5] = 2 ^ 7 = 5`, `P[6] = 5 ^ 1 = 4`, `P[7] = 4 ^ 4 = 0`.)

The xor of the stretch `a[1], a[2], a[3]` (`3, 6, 2`) is `P[4] ^ P[1] = 2 ^ 5 = 7`. Check by hand: `3 ^ 6 = 5`, `5 ^ 2 = 7` ✓.

The xor of positions 2 to 5 (`6, 2, 7, 1`) is `P[6] ^ P[2] = 4 ^ 6 = 2`. Check: `6 ^ 2 = 4`, `4 ^ 7 = 3`, `3 ^ 1 = 2` ✓.

The whole array: `P[7] ^ P[0] = 0 ^ 0 = 0`. The array has total xor 0.

The array `P` shows something more. `P[3] = 0 = P[0]`, so `a[0], a[1], a[2]` (`5 3 6`) xor to zero: `5 ^ 3 = 6`, `6 ^ 6 = 0` ✓. And `P[7] = 0` as well, so any pair of the three zero entries `P[0], P[3], P[7]` gives a zero stretch: positions 0–2, 3–6 and 0–6.

### Example 2 · Counting zero-xor stretches

The array is `3 5 6 3 5 6 1`. The prefix xors are `0 3 6 0 3 6 0 1`.

Group the positions by value:

- value 0: positions 0, 3, 6 (3 times) gives `3·2/2 = 3` pairs
- value 3: positions 1, 4 (2 times) gives 1 pair
- value 6: positions 2, 5 (2 times) gives 1 pair
- value 1: position 7 (once) gives 0 pairs

Total: `3 + 1 + 1 = 5` stretches with xor zero.

The longest: for value 0, the first position is 0 and the last is 6, a stretch of length 6 (`3 5 6 3 5 6`); for value 3, positions 1 to 4, length 3; for value 6, positions 2 to 5, length 3. So the longest has length 6.

In code, you do not need to group first. Walk through `P[0], P[1], …`, and keep a map `seen[v]` (how many times `v` has appeared) and `first[v]`. At position `i`, add `seen[P[i]]` to the answer, set `first[P[i]]` if it is new, update the longest with `i − first[P[i]]`, and increase `seen[P[i]]`. Total time `O(n log n)` with a `map`, or `O(n)` with a hash map or a sorted array and a sweep.

If the values are small (say below `2^20`), use an array in place of the map.

### Example 3 · Many xor updates on a lamp row

Eight lamp cells, all starting at 0. Apply, in order: xor 5 on cells 1 to 4, xor 3 on cells 3 to 6, xor 8 on cells 0 to 7.

The difference array `D` has nine entries, starting at 0. Each update changes two of them.

- xor 5 on `[1, 4]`: `D[1] ^= 5`, `D[5] ^= 5`.
- xor 3 on `[3, 6]`: `D[3] ^= 3`, `D[7] ^= 3`.
- xor 8 on `[0, 7]`: `D[0] ^= 8`, `D[8] ^= 8`.

So `D = 8, 5, 0, 3, 0, 5, 0, 3, 8` (the entry for `D[8]` lies outside the eight cells and is never read). A running xor over `D[0..7]`:

| cell | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---|---|---|---|---|---|---|---|
| `D` | 8 | 5 | 0 | 3 | 0 | 5 | 0 | 3 |
| running xor | 8 | 13 | 13 | 14 | 14 | 11 | 11 | 8 |

Check cell 3: it is covered by all three updates, so it holds `5 ^ 3 ^ 8 = 14` ✓. Cell 5 is covered by xor 3 and xor 8, but not xor 5 (which ended at cell 4): `3 ^ 8 = 11` ✓. Cell 0 only has xor 8 ✓.

The cost: three updates took six array writes. If there had been a million updates on a million cells, the loop version would do up to `10^12` steps, and the difference array does `2·10^6` writes plus one pass over the cells.

Whenever a problem asks for facts about the final array, and the updates all come before the questions, this is the plan.

> [!why]
> **Why equal prefixes mean a zero stretch.** `P[r] ^ P[l]` is the xor of the stretch. It is zero exactly when `P[r]` and `P[l]` have the same bits in every column, in other words when they are equal numbers. No other condition is involved. That makes xor special among the prefix operations: for sums, "the stretch sums to zero" is also a "two prefixes are equal" condition, but it only covers sum zero, and the sum is allowed to overflow on the way. For xor, the prefix values never leave the bit-width, so an array of values below `2^k` has prefixes below `2^k`. There are at most `2^k` different prefixes, which gives a direct-index table instead of a map when `k` is small.

### What it costs

| Task | Time | Memory |
|---|---|---|
| build the prefix array | `O(n)` | `O(n)` |
| one range xor | `O(1)` | none extra |
| count zero-xor stretches (sorted or hashed) | `O(n log n)` or `O(n)` | `O(n)` |
| count zero-xor stretches (values below `2^k`) | `O(n + 2^k)` | `O(2^k)` |
| one range-xor update | `O(1)` | none extra |
| read all cells after `m` updates | `O(n + m)` | `O(n)` |

A loop for each query costs `O(n)`, so with `q` queries the naive total is `O(nq)`. For `n = q = 2·10^5` that is `4·10^10`, and prefix xor brings it to `4·10^5`.

### Where the picture breaks

- **A hallway only goes forward.** The lamp readings come in order from the door. If values change between queries, the prefix array becomes stale, and a structure that supports updates ([[DS-07]]) is needed.
- **The lamp shows one number.** It cannot tell you which switches were flipped. Only the combined effect is known, and the individual values are lost unless you keep the array.
- **Two equal lamp readings do not mean "nothing happened".** They mean the flips in between cancel in every column. Several switches may have been flipped, but they cancel in pairs.
- **A queue of questions is not part of the hallway.** The difference array defers all the work to the end, so you cannot ask about the current cell value between updates, unless you rebuild the running xor.
- **The hallway has a first and a last post.** The update `D[r + 1] ^= x` needs `D` to have `n + 1` cells, or it writes outside the array when `r = n − 1`.

### Common mistakes

> [!watch]
> **Using** `P[r] ^ P[l − 1]` **with half-open ranges.** Symptom: queries off by one element. Cause: mixing closed and half-open conventions. Fix: for `[l, r)` use `P[r] ^ P[l]`; for `[l, r]` use `P[r + 1] ^ P[l]`.

> [!watch]
> **Forgetting the leading zero.** Symptom: wrong answers or a crash for stretches that start at position 0. Cause: the prefix array has no entry for the empty prefix. Fix: `P[0] = 0`, so `P` has `n + 1` entries.

> [!watch]
> **Not counting the empty prefix in a zero-xor count.** Symptom: stretches that start at the beginning are missed. Cause: the map starts empty. Fix: insert `P[0] = 0` before the loop, which the code does by starting the loop at `i = 0`.

> [!watch]
> **Updating the first position for the longest stretch.** Symptom: shorter stretches than expected. Cause: overwriting `first[v]` with later positions. Fix: store the position only when `v` is new.

> [!watch]
> **Writing** `D[r + 1]` **in an array of size** `n`. Symptom: a crash on the last cell, or a quiet memory error. Cause: `r + 1` can equal `n`. Fix: make `D` have `n + 1` cells.

> [!watch]
> **Mixing sums with xors in one prefix array.** Symptom: nonsense totals. Cause: a sum can only be recovered from a prefix sum, and a xor from a prefix xor. Fix: keep a separate array for each operation.

> [!watch] **Counting pairs in an** `int`. Symptom: a negative count for long arrays. Cause: if all numbers are 0, every stretch has xor 0, and for `n = 200,000` there are about `2 · 10^10` stretches. Fix: use `long long` for the counter. The prefix values themselves may stay `int`.


### Check yourself

1. **Q1:** The array is `2 4 6 1`. Build the prefix xor array.

<details class="answer">
<summary>Show answer</summary>

Start with `P[0] = 0` for the empty prefix. XOR each element into the last result. The successive values are `0 ^ 2 = 2`, `2 ^ 4 = 6`, `6 ^ 6 = 0` and `0 ^ 1 = 1`. The full array is `[0, 2, 6, 0, 1]`.

</details>

2. **Q2:** With that `P`, what is the xor of `4 6 1` (positions 1 to 3)?

<details class="answer">
<summary>Show answer</summary>

The inclusive positions 1 through 3 form the half-open range `[1, 4)`. In `P[4] ^ P[1]`, the first element occurs twice and cancels. That leaves `1 ^ 2 = 3`, matching `4 ^ 6 ^ 1`.

</details>

3. **Q3:** Prefixes are `0 5 5 2 5`. How many stretches have xor 0?

<details class="answer">
<summary>Show answer</summary>

The value 5 appears 3 times, giving 3 pairs. The values 0 and 2 appear once each. The answer is 3.

</details>

4. **Q4:** An update "xor 6 onto cells 2 to 5" in an array of 10 cells. What does it change in `D`?

<details class="answer">
<summary>Show answer</summary>

Apply `D[2] ^= 6` and `D[6] ^= 6`. The prefix scan picks up the first toggle at cell 2. At cell 6 the second toggle cancels it because `6 ^ 6 = 0`. Cell 5 still gets the update.

</details>

5. **Q5:** Why does a difference array for xor need no subtraction?

<details class="answer">
<summary>Show answer</summary>

Xor undoes itself, so the same operation both starts and ends a range. The second `x` at `r + 1` cancels the first one in the running xor.

</details>

6. **Q6:** The prefix xors of an array are `0 3 1 3`. What was the array?

<details class="answer">
<summary>Answer</summary>

`3 2 2`. Each element is the xor of two neighbouring prefixes: `0 ^ 3 = 3`, `3 ^ 1 = 2`, `1 ^ 3 = 2`.

</details>

### Variants and extensions

- **Stretches with a given xor.** Count pairs of prefixes whose xor is `k`: look up `P[r] ^ k` in the map ([[DS-01.03]]).
- **Prefix sums.** The ordinary version, with differences instead of xor, and the matching difference array ([[DS-02]]).
- **Per-bit counting.** To handle updates with *different operations*, such as adding, keep a counting difference array for each bit position.
- **Two dimensions.** A 2D prefix xor is built the same way as a 2D prefix sum, with four terms in a rectangle query.
- **Queries with updates.** If cells change between queries, a Fenwick tree or segment tree stores xors instead of sums ([[DS-07]], [[DS-08]]).
- **Prefix and, prefix or.** Those do not undo, so a range query needs a different structure, such as a sparse table or a segment tree ([[DS-08]]).

### What to practise next

- **Drill 1:** by hand, build the prefix xors for `9 12 5 5 3 10` and list every stretch with xor 0.
- **Drill 2:** write the count of zero-xor stretches and test it against a double loop on 1,000 random arrays with values below 8 ([[CON-03.07]]).
- **Drill 3:** write `XorUpdates`, run 6 random updates per array, and compare the final array with a loop version.

### Quick recap

- `P[0] = 0` and `P[i + 1] = P[i] ^ a[i]`. The xor of `[l, r)` is `P[r] ^ P[l]`.
- A stretch has xor zero exactly when its two end prefixes are equal.
- Count the pairs of equal prefixes with a map, and use first positions for the longest stretch.
- To apply xor to every position from `l` through `r` inclusive, toggle `D[l]` and `D[r + 1]` by `x`. The running xor switches the change off just after `r`.
- The difference array needs `n + 1` cells, and the final array is the running xor of `D`.
- Xor never overflows, so prefix values stay within the same bit-width as the input.
