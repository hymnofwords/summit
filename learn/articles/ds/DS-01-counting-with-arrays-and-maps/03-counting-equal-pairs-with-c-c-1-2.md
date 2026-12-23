---
id: DS-01.03
title: "Counting equal pairs with c·(c−1)/2"
level: L2
hard: false
prereqs: [DS-01.02]
cues: ["count equal pairs", "pairs with equal values", "c(c-1)/2", "n choose 2", "pairs i < j", "group then count pairs", "same key pairs", "a[i] - i key", "same remainder pairs", "equal triples", "pairs of different values", "count online while scanning", "overflow in pair counts", "unordered pairs", "round robin games"]
---

### From "compare every pair" to "count every group"

Here is a task. A list has `n = 200,000` numbers. Count the pairs of positions `i < j` whose numbers are equal. The direct way tests every pair, and there are about 2 · 10¹⁰ of them. That is far too slow.

Look at the answer from the side of the values instead. Suppose the value 4 appears `c = 3` times. Those three positions form three pairs: positions (1st, 2nd), (1st, 3rd), (2nd, 3rd). No pair mixes 4 with another value, because the numbers would differ. So the pairs split into groups by value, and a group of `c` equal items holds `c · (c − 1) / 2` pairs. Count the items per value first (with the tools of [[DS-01.01]] and [[DS-01.02]]), then add `c(c − 1)/2` over the values. That takes `O(n)` or `O(n log n)`.

This idea, **group first, then count pairs inside each group**, solves a whole family of problems. The groups need not be equal values. Any rule that says "these two items may be paired" and that is an **equivalence** (same key means paired) works the same way: equal remainder, equal distance from the diagonal, equal sorted letters. You only have to find the key.

> [!picture]
> **Everyday picture: sports day with one round-robin per house.** Pupils belong to houses: red, blue, green. Every pupil must play one game against each other pupil **in the same house**, and never against another house. The red house has four pupils and plays six games, the blue house has three and plays three, and the green house has two and plays one. The organiser does not draw every possible match for the whole school. She counts each house and uses the same small formula.
>
> | On sports day | In the program |
> |---|---|
> | a house | a group of items with the same key |
> | the pupils in it | the `c` items of that group |
> | one game between two pupils | one unordered pair `i < j` |
> | games in a house of `c` | `c · (c − 1) / 2` |
> | no game across houses | pairs with different keys do not count |
> | total games | the sum over all houses |

![Three houses drawn as dots joined by lines: the red house has four dots and six lines, the blue house three dots and three lines, the green house two dots and one line. The total is 6 plus 3 plus 1, that is 10 games, and no line joins two houses.](img/houses.svg)

### The idea in plain words

**Why** `c(c − 1)/2`. Each of the `c` items can be paired with the other `c − 1`. That counts every pair twice, once from each end, so divide by 2. Equivalent view: the first item has `c − 1` partners, the second has `c − 2` new ones, and so on, which adds up to `(c − 1) + (c − 2) + … + 0`, the arithmetic sum of [[MTH-03.01]].

**Two ways to run it.**

- *Count, then add up.* Fill the counters. Then for each group, add `c(c − 1)/2`.
- *Count while scanning.* When item `x` arrives, it forms one new pair with each equal item seen before, that is `seen[x]` new pairs. Add that to the answer, then increase `seen[x]`. The sum of all the additions is the same total. This version never builds a final table and works when the items come one at a time.

**Finding the key.** Look at the pair condition and rewrite it so that the items of a pair share something.

- "equal values": the key is the value.
- "`a[j] − a[i] = j − i`": move terms to get `a[i] − i = a[j] − j`, so the key is `a[i] − i`.
- "`a[j] − a[i]` is a multiple of `k`": the two numbers must leave the same remainder modulo `k`, so the key is `a mod k`. (With `k = 2` this is the parity argument of [[NT-01.01]].)
- "the two words are anagrams": the key is the sorted word ([[DS-01.04]]).

**Related counts.**

- *Triples of equal items.* A group of `c` holds `c(c − 1)(c − 2)/6` triples.
- *Pairs of different items.* All pairs minus equal pairs: `n(n − 1)/2 − Σ c(c − 1)/2`.
- *Ordered pairs.* If order matters, a group holds `c(c − 1)` pairs.

**Size.** With `n = 2 · 10⁵` equal items, there are `2 · 10¹⁰` pairs. An `int` cannot hold that, so the answer and the product `c · (c − 1)` must be `long long`.

### The precise version

Count the groups, then add up:

{{code: DS-01/pairs.cpp region=pairs-from-counts}}

The same total in one scan, adding the old counter value before incrementing it:

{{code: DS-01/pairs.cpp region=pairs-online}}

The expression `seen[x]++` returns the old value and then increases the counter, so `pairs += seen[x]++` is exactly "add the earlier equals, then record this one".

Pairs that share a computed key:

{{code: DS-01/pairs.cpp region=key-of-an-item}}

The shifted key is `a[i] − i`. For remainders, the code adds `k` before the second `%`, because C++ returns negative remainders for negative numbers ([[MTH-01.02]]).

Triples and the complement:

{{code: DS-01/pairs.cpp region=triples-and-complement}}

{{trace: DS-01/pairs.trace.md}}

The first table shows the list `4 7 4 4 9 7 1`. The value 4 appears three times (3 pairs), the value 7 twice (1 pair), and the others once (0 pairs), so there are 4 equal pairs, 1 equal triple and 17 pairs of different values. The 7 items make 21 pairs altogether, and 21 − 4 = 17. The second table computes `a[i] − i` for the list `5 6 2 8 4 9`. The keys are 5, 5, 0, 5, 0, 4, and the groups of size 3 and 2 give 3 + 1 = 4 pairs. The third table lists remainders modulo 5 of `−7 3 14 8 −1 5`, and gives 4 pairs. The last line shows the overflow: for 200,000 equal items there are 19,999,900,000 pairs, and an `int` would show −1,474,936,480.

### Example 1 · Equal marks

The list is `4 7 4 4 9 7 1`. Count the pairs of positions with equal numbers.

The value 4 occurs three times, so it gives `3 · 2 / 2 = 3` pairs. The value 7 occurs twice and gives 1 pair. The values 9 and 1 occur once and give 0. In total there are `3 + 1 = 4` pairs.

Check with the scanning method. The first 4 arrives with `seen[4] = 0`, adding 0. The 7 adds 0. The second 4 adds 1. The third 4 adds 2. The 9 adds 0. The second 7 adds 1. The 1 adds 0. The sum is `0 + 0 + 1 + 2 + 0 + 1 + 0 = 4` ✓. The program checks both methods against a plain double loop on 800 random lists.

For the complement: there are `7 · 6 / 2 = 21` pairs in all, so the pairs with different numbers number `21 − 4 = 17`. This is the cheapest way to count "different" pairs. Direct counting of different pairs needs a sum over pairs of groups; subtracting from the total needs only one more line.

### Example 2 · Equal distance from the diagonal

The list is `5 6 2 8 4 9`, with positions starting at 0. Count the pairs `i < j` with `a[j] − a[i] = j − i`. In words: the value grows exactly as fast as the position.

A direct check costs `n²`. Rewrite the condition: `a[j] − j = a[i] − i`. Compute the key `a[i] − i` for every item: 5, 5, 0, 5, 0, 4. Now the question is "count the equal pairs among the keys". The key 5 appears three times (3 pairs), the key 0 twice (1 pair), the key 4 once. The answer is 4.

Look at one of these pairs to see why it works: positions 0 and 1 have the values 5 and 6. The value grew by 1 and the position by 1. Positions 0 and 3 have 5 and 8: the value grew by 3 and the position by 3. In the picture of points `(i, a[i])` on a grid, all items with the same key lie on one line of slope 1, and the pairs we count are pairs on the same line.

This trick of **subtracting the index** turns a condition on differences into a condition on equality. It works whenever the condition has the form `f(a[j]) − f(a[i]) = g(j) − g(i)`. Moving everything for `i` to one side and everything for `j` to the other leaves a key that depends on one item only.

### Example 3 · Same remainder

Count the pairs in `−7 3 14 8 −1 5` whose difference is a multiple of 5. The difference of two numbers is a multiple of 5 exactly when they leave the same remainder after division by 5. Compute the remainders in `0 … 4`: `−7 → 3`, `3 → 3`, `14 → 4`, `8 → 3`, `−1 → 4`, `5 → 0`. The remainder 3 occurs three times (3 pairs), the remainder 4 twice (1 pair), and the remainder 0 once. The answer is 4.

The remainder of a negative number needs care. In C++, `−7 % 5` is `−2`, not 3. If you use the raw `%` result as a key, `−7` lands in a different group from `3` and `8`, and the count is wrong. The fix is `((x % k) + k) % k`. With `k = 2`, the groups are "even" and "odd", and the answer is the number of pairs of numbers with the same parity, the very pairs counted in the first practice problem of [[NT-01]].

Why are keys with equal remainders the right ones? If `x = qk + r` and `y = pk + r`, then `x − y = (q − p)k`. Conversely, if `k` divides `x − y`, the remainders must agree. This two-way argument is what makes the group count exact: a pair is counted if and only if it satisfies the condition.

> [!why]
> **Why grouping counts every pair exactly once.** Define "same key" as an equivalence: reflexive, symmetric, transitive. Such a relation cuts the items into disjoint groups, and two items are related exactly when they are in the same group. So a pair is either inside one group, counted once by that group's `c(c − 1)/2`, or between two groups, counted by none. The method fails for conditions that are not equivalences, for example "`|a[i] − a[j]| ≤ 1`": the relation is not transitive (1 is close to 2, 2 is close to 3, but 1 is not close to 3), so the items do not fall into groups.

### What it costs

| Task | Time | Extra memory |
|---|---|---|
| equal pairs with a counter array | `n + V` | `V + 1` slots |
| equal pairs with a `map` | `O(n log n)` | one entry per different key |
| equal pairs after sorting | `O(n log n)` | none |
| equal pairs in one scan | same as the structure used | same |
| the direct double loop | `O(n²)` | none |

The counts themselves can be huge. The number of pairs is at most `n(n − 1)/2`, which for `n = 2 · 10⁵` is about `2 · 10¹⁰`, and for `n = 10⁶` is `5 · 10¹¹`. Both need `long long`. The number of triples is at most `n(n − 1)(n − 2)/6`, which for `n = 10⁶` is about `1.7 · 10¹⁷`, still inside `long long`, but the **product** `c(c − 1)(c − 2)` before the division is `10¹⁸`, close to the limit. Beyond about `c = 2.09 · 10⁶` the product alone overflows, so divide early or use `__int128` ([[MTH-03.02]]).

### Where the picture breaks

- **Houses are fixed in advance.** In a program the key must be computed from the item alone. A condition that compares two items in a way that cannot be split into a key for each ("their sum is 10") is not a grouping problem.
- **Every pupil is in exactly one house.** An item has one key. If a pair is allowed when it shares **any** of several keys, the groups overlap, and pairs would be counted twice.
- **A game between two pupils is symmetric.** The formula counts unordered pairs. If the problem asks for ordered pairs, double it.
- **Houses are well separated.** With an approximate condition ("values within 1 of each other"), the groups blur, and `c(c − 1)/2` does not apply.
- **A school has finite pupils.** The result is always at most `n(n − 1)/2`. If your total is larger, a counter has overflowed.

### Common mistakes

> [!watch]
> **Computing** `c * (c - 1) / 2` **in** `int`. Symptom: negative or small answers for large `n`. Cause: at `c = 200,000`, the product is `39,999,800,000`. It overflows signed 32-bit arithmetic before division, so the behaviour is undefined. Fix: store counts as `long long`, or cast before multiplying.

> [!watch]
> **Dividing by 2 too early.** Symptom: off-by-one answers. Cause: `c / 2 * (c - 1)` is wrong when `c` is odd. Fix: multiply first, then divide, in `long long`.

> [!watch]
> **Using** `x % k` **as a key for negative** `x`. Symptom: pairs of numbers with the same remainder land in different groups. Cause: C++ keeps the sign of the dividend. Fix: `((x % k) + k) % k`.

> [!watch]
> **Adding the new item to the counter before adding the pairs.** Symptom: each item pairs with itself, so the answer is too big by `n`. Cause: `++seen[x]` before `pairs += seen[x]`. Fix: add the old count first, or use `pairs += seen[x]++`.

> [!watch]
> **Counting ordered pairs when the problem asks for unordered ones.** Symptom: an answer exactly twice too large. Cause: `c(c − 1)` counts both `(i, j)` and `(j, i)`. Fix: divide by 2 or use `c(c − 1)/2`.

> [!watch]
> **Forgetting the key when the condition has two items.** Symptom: a slow double loop, or a wrong greedy. Cause: not rewriting the condition so each side depends on one item. Fix: move all terms with `i` to the left and all terms with `j` to the right, and name the key.

> [!watch] **Counting an element as its own partner.** Symptom: for "pairs with the sum 10" the single number 5 gives one pair. Cause: `cnt[10 − 5]` contains the 5 itself. Fix: look up the partner **before** adding the current element. Then every pair consists of two different positions.


### Check yourself

**When does a value pair with itself?** Read 8, 8, 8 in order. Count pairs of distinct positions carrying equal values. How many new pairs does each arrival create?

<details class="answer">
<summary>Show the reasoning</summary>

The arrivals contribute 0, 1 and 2. Add the old frequency before incrementing it. Reversing those operations counts 1, 2 and 3, adding a pair of each position with itself. A one-element input catches the bug immediately.

</details>

1. **Q1:** A list has 6 items equal to 3, 4 items equal to 8, and 1 item equal to 5. How many pairs of equal items?

<details class="answer">
<summary>Show answer</summary>

`6 · 5 / 2 + 4 · 3 / 2 + 0 = 15 + 6 = 21`.

</details>

2. **Q2:** For the list `1 2 3 4`, how many pairs `i < j` satisfy `a[j] − a[i] = j − i`?

<details class="answer">
<summary>Show answer</summary>

The keys `a[i] − i` are `1, 1, 1, 1` with positions from 0 (the values are 1 − 0, 2 − 1, 3 − 2, 4 − 3). All four keys are equal, so there are `4 · 3 / 2 = 6` pairs, which is every pair.

</details>

3. **Q3:** How many pairs of the numbers `10 15 20 25 30` have a difference that is a multiple of 10?

<details class="answer">
<summary>Show answer</summary>

The remainders modulo 10 are 0, 5, 0, 5, 0. Three zeros give 3 pairs and two fives give 1 pair, so the answer is 4.

</details>

4. **Q4:** There are 12 items, and the equal pairs number 9. How many pairs have different values?

<details class="answer">
<summary>Show answer</summary>

All pairs number `12 · 11 / 2 = 66`, so the pairs with different values number `66 − 9 = 57`.

</details>

5. **Q5:** Why does `|a[i] − a[j]| ≤ 1` not fit the group method?

<details class="answer">
<summary>Show answer</summary>

The relation is not transitive: 1 is within 1 of 2, and 2 of 3, but 1 and 3 are not within 1 of each other. The items do not split into groups where every pair qualifies, so the formula `c(c − 1)/2` has no meaning.

</details>

### Variants and extensions

- **Pairs of different groups.** If the group sizes are `c₁, c₂, …` and `n` is their sum, the number of pairs from different groups is `(n² − Σ cᵢ²)/2`.
- **A pair of groups with a condition.** Pairs `(x, y)` with `y = 2x`: for each value, multiply `cnt[x]` by `cnt[2x]`. Two groups, one product.
- **Counting triples with a shared key.** Use `c(c − 1)(c − 2)/6`. For a condition of the form `a[j] − a[i] = d`, group by `a mod d` first.
- **Counting inside a moving window.** Keep the counters of the window and update the pair total when an item enters or leaves ([[SRC-02]]).
- **Weighted pairs.** If each pair has a value that depends on the two items, you may still sum over groups, as long as the value depends only on the key.
- **Probability.** The chance that two random items are equal is `(Σ c(c − 1)) / (n(n − 1))`, a measure of how uneven the groups are.

### What to practise next

- **Drill 1:** by hand, count the equal pairs of `2 2 5 2 5 9`, then check with the scanning method.
- **Drill 2:** write `sameShiftPairs` and compare it with a double loop on 500 random lists ([[CON-03.07]]).
- **Drill 3:** change the remainder key to work with negative numbers, and write a test that fails if you use the raw `%`.

### Quick recap

- A group of `c` items holds `c(c − 1)/2` unordered pairs, and `c(c − 1)(c − 2)/6` triples.
- Group first, then add up. In one scan: `pairs += seen[key]++`.
- Rewrite the condition so each item has its own key: `a[i] − i`, `a mod k`, a sorted word.
- Pairs of different items are all pairs minus equal pairs.
- The answers need `long long`: `n(n − 1)/2` passes 2 · 10¹⁰ at `n = 2 · 10⁵`.
- Use `((x % k) + k) % k` for remainders of negative numbers.
- The method needs "same key" to be an equivalence.
