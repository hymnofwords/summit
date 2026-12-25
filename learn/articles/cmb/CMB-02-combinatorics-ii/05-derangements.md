---
id: CMB-02.05
title: "Derangements"
level: L4
hard: false
prereqs: [CMB-02.04]
cues: ["derangement", "nobody gets their own", "no fixed points", "permutation with exactly k fixed points", "secret santa", "hat check problem", "no element in original position"]
---

> [!story] The hat check
> Four guests hand in four hats. The clerk loses the tickets and hands the hats back at random. In how many of the 24 ways does **nobody** get their own hat?
>
> The answer is 9. With 10 guests it is 1,334,961 out of 3,628,800, about 37 percent. Oddly, that share hardly changes as the party grows.

A permutation where no element stays in its place is a **derangement**, and `D(n)` counts them: `1, 0, 1, 2, 9, 44, 265, ...` from `n = 0`. This section finds it two ways, and then counts permutations with exactly `k` items in place.

### The picture: passing hats round

> [!picture] Follow the hat that person 1 takes
> Person 1 takes the hat of some other person `j`. Now ask where person `j`'s hat-story goes. Either `j` takes hat 1, and the two have swapped, leaving a smaller problem. Or `j` does not, and we can pretend hat 1 is "the forbidden one" for `j`.
>
> | In the cloakroom | In the maths |
> |---|---|
> | a guest | an element |
> | own hat | a fixed point |
> | nobody has own hat | a derangement |
> | swap between 1 and `j` | case leaving `D(n - 2)` |
> | `j` avoids hat 1 | case leaving `D(n - 1)` |

![Person 1 takes hat j, and the case splits into a swap or a longer chain.](img/derange.svg)

### The idea in plain words

**Choose where person 1's hat choice goes, then shrink.** There are `n - 1` choices of `j`. In the swap case, the two are done and `n - 2` remain. Otherwise, `n - 1` people remain, each with exactly one forbidden hat, which is a derangement of size `n - 1`.

### A tiny example by hand

> [!pause] Before the table: predict
> Of the nine derangements of `1234`, how many are two swaps?

{{trace: CMB-02/derange.trace.md}}

Three rows are swaps of 1 with some `j`, and six are longer chains. The formula gives `3 x (D(3) + D(2)) = 3 x (2 + 1) = 9`.

Follow one letter to see where the formula comes from. Letter 1 must leave its place, so it has 3 other places to go to. Say it goes to position 2. Now there are two cases:

- Letter 2 goes to position 1. The other two letters must be deranged among themselves: `D(2) = 1` way.
- Letter 2 goes somewhere else. Then position 1 is a forbidden place for letter 2, just like the own place of the other two letters. Three letters each avoid one place: `D(3) = 2` ways.

That makes 3 for each landing place, and `3 x 3 = 9` in total.

### The precise version

**Recurrence.** `D(0) = 1`, `D(1) = 0`, `D(n) = (n - 1) * (D(n - 1) + D(n - 2))`.

**One-term form.** `D(n) = n * D(n - 1) + (-1)^n`.

**Closed form.** `D(n) = sum over j = 0..n of (-1)^j * n! / j!`.

**Exactly** `k` **fixed points.** `C(n, k) * D(n - k)`.

{{code: CMB-02/derange.teach.cpp region=solve}}

Rules to remember:

1. `D(0) = 1`**:** the empty permutation has no fixed point.
2. **The recurrence works under any modulus,** since it needs no division.
3. **Exactly** `k` **fixed: choose them, derange the rest.**
4. **Exactly** `n - 1` **fixed points is impossible,** since `D(1) = 0`.

### Why it works

**In one breath.** Every derangement falls into exactly one of the two cases, and each case is a smaller derangement.

**Proof of the recurrence.** Let person 1 take hat `j != 1`. If `j` takes hat 1, the other `n - 2` people form a derangement of their own hats. If `j` takes some hat other than 1, relabel: give hat 1 the role of "j's own". The `n - 1` people other than 1 each have one forbidden hat, so this is a derangement of size `n - 1`. The map is reversible. So the count is `(n - 1)(D(n-1) + D(n-2))`.

**Proof of the closed form.** Let condition `i` be "person `i` gets own hat". A chosen set of `j` conditions fixes those people, leaving `(n - j)!` arrangements. By the previous section, `D(n) = sum (-1)^j C(n, j) (n - j)!`, and `C(n, j)(n-j)! = n!/j!`.

**The one-term form.** Write `E(n) = D(n) - n D(n-1)`. The recurrence gives `E(n) = -E(n-1)`, and `E(1) = -1`, so `E(n) = (-1)^n`.

**Check on the tiny example.** `D(4) = 4 x 2 + 1 = 9`, and `24 - 24 + 12 - 4 + 1 = 9`. ✓

**The 37 percent.** Dividing the closed form by `n!` gives `1 - 1 + 1/2 - 1/6 + 1/24 - ...`, which approaches `1/e`, about `0.3679`.

### What it costs

`O(n)` time for the recurrence, `O(1)` memory. With factorials precomputed, `C(n, k) * D(n - k)` is `O(1)` per query once a table of `D` exists. `D(21)` already exceeds 64 bits, so use a modulus.

### Example problem E1: the hat check

> **Problem.** Count the ways to return `n` hats so that exactly `k` guests get their own. Answer modulo `10^9 + 7`.
>
> Limits: `0 ≤ k`, `0 ≤ n ≤ 10^6`.
>
> Example: `4 0` gives `9`. `4 3` gives `0`. `5 7` gives `0`.

**Plan.** If `k > n`, print `0`. Else `C(n, k) * D(n - k)`.

**Testing.** The program was compared with a brute force over all permutations for `n <= 8`, counting fixed points.

**Contest version,** using the one-term recurrence:

{{code: CMB-02/derange.contest.cpp region=snippet}}

**Cost.** `O(n)`.

### Related counts

**At least one fixed point** is `n! - D(n)`. For `n = 4` that is `15`.

**Expected number of fixed points** of a random permutation is exactly `1`, because each person keeps their own hat with probability `1/n`, and there are `n` people. This holds for every `n`, a fact that probability articles explain with linearity.

**Partial restrictions.** "Persons `1..m` must not get their own, the rest are free": the conditions are only those `m`, giving `sum over j of (-1)^j C(m, j) (n - j)!`. For `n = 3, m = 2`: `6 - 4 + 1 = 3`.

**Forbidding a pattern.** If each element has its own set of forbidden positions, the problem becomes a rook-placement or permanent count, which is hard in general; small boards are handled by a bitmask DP.

### Worked example: a shorter way to the numbers

There is a recurrence with only one earlier term: `D(n) = n · D(n-1) + (-1)^n`.

`D(2) = 1`, `D(3) = 3 - 1 = 2`, `D(4) = 8 + 1 = 9`, `D(5) = 45 - 1 = 44`, `D(6) = 264 + 1 = 265`. ✓

It follows from the sum formula: going from `n - 1` to `n` multiplies every old term by `n`, and adds the one new term.

There is even a rule without any recurrence. `D(n)` is the whole number nearest to `n! / e`. For `n = 5`: `120 / 2.71828 = 44.15`, so 44. For `n = 6`: `720 / e = 264.87`, so 265. The error is always below `1/(n+1)`. In `double` this works up to about `n = 18`; for a modulus it is of no use.

### Worked example: one ring for the gifts

Friends draw names, nobody may draw their own. At the party the first gives a gift to the person drawn, who passes on the turn, and so on. How likely is it that the chain runs through everybody and closes only at the end?

There are `(n - 1)!` permutations that form a single ring. All of them are derangements. For `n = 4`: `6 / 9`, two thirds. For `n = 5`: `24 / 44`, about 55 percent. For large `n` the chance is about `e / n`.

If you want one ring for certain, do not draw at random and test. Shuffle the friends into a row, and let each give to the next one, the last to the first. That is quick, always valid, and every ring is equally likely.

### Worked example: two disagreeing rows

A table with 2 rows and `n` columns shall contain each number from 1 to `n` once in every row, and no column may have the same number twice. The first row can be any of the `n!` orders. For each of them the second row is a derangement in relation to the first. So `n! · D(n)`: for `n = 3` that is `6 · 2 = 12`.

The point: "fixed point" need not mean `p(i) = i`. It is enough that every place has exactly **one** forbidden value, all of them different. Then rename the values.

### Where the picture breaks

> [!picture] Where the hats stop helping
> The hat story assumes one forbidden hat per person.
>
> | The picture says | What to remember |
> |---|---|
> | each person avoids one hat | avoiding two hats each gives the ménage problem, with a different formula |
> | hats are different | identical hats change what counts as distinct |
> | only the end result matters | cycle structure questions need Stirling numbers |
> | everyone takes exactly one hat | if hats can be shared, it is a function count, `(n-1)^n` |

### Mistakes and misconceptions

> [!watch] Setting `D(0)` to 0
> Then `D(2) = 1 · (D(1) + D(0)) = 0`, but two people can swap their hats. Nobody without a hat is a valid case: `D(0) = 1` and `D(1) = 0`.

> [!watch] Wrong sign in the one-term form
> `D(n) = n D(n-1) + (-1)^n`. Using `- (-1)^n` gives `D(2) = -1`.

> [!watch] Counting at least k fixed points
> `C(n, k) (n - k)!` counts fixed sets with other points free, so arrangements with more than `k` fixed are counted several times.

> [!watch] Using the float formula n!/e
> Rounding `n!/e` works only while `n!` is exact in floating point, about `n <= 18`.

> [!watch] A negative value under the modulus
> The form `n · D(n-1) ± 1` subtracts 1 for odd `n`. If the remainder before was 0, C++ gives -1, and the next steps carry it on. Add the modulus before you take the remainder.

> [!watch] Expecting a case that cannot occur
> "Exactly 3 of 4 people get their own hat": the last hat must then also be right, so there are 0 ways. If your list 9, 8, 6, ?, 1 does not add up to 24, look here first. The formula gives `C(4, 3) · D(1) = 0` by itself.

> [!watch] Treating the guests as independent
> Each of four guests misses their own hat with the chance 3/4. The product gives `24 · (3/4)^4`, about 7.6, which is not even a whole number. The truth is 9. If one guest has a foreign hat, the chances of the others change.

### Check yourself

**1. Predict.** `D(5)`?

<details class="answer">
<summary>Use D(4) and D(3)</summary>

`4 x (9 + 2) = 44`.

</details>

**2. True or false.** `D(n)` is always even.

<details class="answer">
<summary>Look at the list</summary>

False: `D(2) = 1`, `D(4) = 9`.

</details>

**3. Find the bug.** `D(n) = n * (D(n-1) + D(n-2))`.

<details class="answer">
<summary>How many choices for j?</summary>

`j` cannot be `1`, so the factor is `n - 1`.

</details>

**4. What changes if...** exactly one guest gets their own hat, `n = 4`?

<details class="answer">
<summary>Choose then derange</summary>

`C(4, 1) x D(3) = 8`.

</details>

**5. Compute by hand.** Add `C(4, k) D(4 - k)` over all `k`.

<details class="answer">
<summary>Sum the cases</summary>

`9 + 8 + 6 + 0 + 1 = 24`, all permutations.

</details>

**6. Explain it back.** Why does the swap case leave exactly `n - 2`?

<details class="answer">
<summary>Who is finished?</summary>

Persons 1 and `j` have each taken the other's hat, so both are done.

</details>

### Worked example: the recurrence, built up

| n | (n-1) | D(n-1) + D(n-2) | D(n) | n! | share |
|:---:|:---:|:---:|:---:|:---:|:---:|
| 2 | 1 | 0 + 1 | 1 | 2 | 0.500 |
| 3 | 2 | 1 + 0 | 2 | 6 | 0.333 |
| 4 | 3 | 2 + 1 | 9 | 24 | 0.375 |
| 5 | 4 | 9 + 2 | 44 | 120 | 0.367 |
| 6 | 5 | 44 + 9 | 265 | 720 | 0.368 |

The share settles quickly. Already at `n = 6` it agrees with `1/e` to three places.

### Worked example: drawing names

A group of `n` friends draws names for gifts, and nobody may draw their own. The simplest program shuffles the names and repeats while someone has their own. Since the share of good shuffles is about `0.37`, the expected number of tries is about `1 / 0.37`, which is under three, whatever `n` is. That is fast, and every derangement is equally likely.

A tempting shortcut is to swap a fixed point with a neighbour after one shuffle. It produces a derangement, but not a uniformly random one. When fairness matters, reject and retry.

### Worked example: a mixed rule

Five people, five hats. Persons 1 and 2 must not get their own hats; the other three are free. The conditions are only two, so `5! - 2 x 4! + 3! = 120 - 48 + 6 = 78`. For all five restricted the sum runs to `j = 5` and gives `44`. Restricting more people can only lower the count, and that is a useful sanity check for any program.

### A note on cycles

A permutation splits into cycles, and a fixed point is a cycle of length one. So a derangement is a permutation whose cycles all have length at least two. For `n = 4` those are the `6` four-cycles and the `3` pairs of swaps, giving `9`. This view explains the recurrence too: removing element 1 from its cycle leaves a shorter cycle (the `D(n-1)` case), unless that cycle was a swap, which vanishes entirely (the `D(n-2)` case).

### Change one thing

Require that no two people swap hats either, with no fixed points. Predict `n = 4`. Fixed points and 2-cycles are banned, leaving only the 4-cycles: `3! = 6`.

### Variants and extensions

- **Only some items are restricted.** If `m` of `n` items must leave their place, sum `(−1)ʲ C(m, j) (n − j)!` over `j`.
- **Counting by cycles.** A derangement is a permutation without a cycle of length 1. Stirling numbers count permutations by their number of cycles ([[CMB-05.06]]).
- **Any forbidden squares.** Let `rₖ` be the ways to put `k` non-attacking rooks on forbidden squares. The answer is the sum of `(−1)ᵏ rₖ (n − k)!`.
- **A test by chance.** Shuffle many times and count. The share of derangements should be near `1/e ≈ 0.368`.

### What to practise next

- Compute `D(6)` three ways.
- Show that `sum C(n, k) D(n - k) = n!`.
- Continue with multinomials.

### Quick recap

- `D(n) = (n - 1)(D(n-1) + D(n-2))`, `D(0) = 1`.
- `D(n) = n D(n-1) + (-1)^n`.
- Exactly `k`: `C(n, k) D(n - k)`.
- Share tends to `1/e`.
