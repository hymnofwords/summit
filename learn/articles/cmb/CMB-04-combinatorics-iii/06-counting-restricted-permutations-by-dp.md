---
id: CMB-04.06
title: "Counting restricted permutations by DP"
level: L5
hard: false
prereqs: [CMB-04.05]
cues: ["permutations with limited displacement", "p_i within d of i", "window bitmask DP", "forbidden positions", "count seatings", "assignment with constraints", "profile DP on positions"]
---

> [!story] The seating shuffle
> At a long bench, `n` guests arrive with numbered tickets. To keep the peace, each guest may sit at most `d` places away from their ticket number. In how many ways can they be seated?
>
> Listing all `n!` orders is hopeless for `n = 100`. But when choosing for seat `i`, only a handful of guests are still possible.

A restriction like `|p_i - i| <= d` means that at each step only a **small window** of values can be involved. Remembering which values in the window are used is enough.

### The picture: a moving spotlight

> [!picture] Only the lit part of the line matters
> A spotlight covers guests `i-d` to `i+d`. Everyone left of the light has been seated already, everyone right of it cannot be seated yet. The state is the pattern of seated guests under the light.
>
> | On the bench | In the DP |
> |---|---|
> | seat `i` | step `i` |
> | guests in the light | values `i-d .. i+d` |
> | which of them are seated | a bitmask of `2d+1` bits |
> | the light moves on | shift the mask |
> | a guest left in the dark unseated | a dead state |

![A window of values from 3 to 5 for position 4 with band one.](img/band.svg)

### The idea in plain words

**Fill seats left to right.** For seat `i`, choose a free guest within the window. Before moving on, drop any state in which guest `i - d`, about to leave the window forever, is still standing. Then slide the window by one.

The number of states is at most `2^(2d+1)`, however large `n` is.

### A tiny example by hand

`n = 4`, `d = 1`.

> [!pause] Before the table: predict
> Which two orders can the first two seats take?

{{trace: CMB-04/band.trace.md}}

The final row has five valid seatings. For `d = 1` the counts grow as Fibonacci numbers: `1, 2, 3, 5, 8`.

Seat 1 can take value 1 or value 2. If it takes 2, then value 1 has only seat 2 left, because it may move one place at most. That branch is forced.

The state "used 1 2" after two seats collects two beginnings, `1 2` and `2 1`. From here on it does not matter which one it was. This merging is what saves the work. The five finished seatings are `1234`, `2134`, `1324`, `1243` and `2143`.

### The precise version

Let `mask` bit `b` mean that value `i - d + b` is already used, for `b = 0..2d`.

1. Start at `i = 1` with the values below 1 marked used: the low `d` bits set.
2. For each state and each free value `v = i - d + b` with `1 <= v <= n`:
   - add `v`, and require that bit 0 (value `i - d`) is now set;
   - shift right by one and add to the next step.
3. At the end, the mask with the low `d` bits set holds the answer.

{{code: CMB-04/band.teach.cpp region=solve}}

Rules to remember:

1. **The window has** `2d + 1` **bits.**
2. **Initialise values below 1 as used.**
3. **Drop states where value** `i - d` **is left unused.** This is pruning: `n` seats need `n` different guests, so such a state can never finish.
4. **Keep values within** `1..n`**,** so that every state means a real partial seating.

### Why it works

**In one breath.** After seat `i`, every value below `i - d + 1` is used, so the used set is described by the window alone.

**Proof.** Seat `j` can take only values in `[j - d, j + d]`. After seats `1..i`, any value below `i - d + 1` can never be chosen again, so it must already be used, or no full seating results. Any value above `i + d` cannot have been used. Hence the used set is "all values below the window" plus a subset of the window. Two partial seatings with the same `i` and the same subset have identical sets of completions, so the DP may merge them, adding counts. The transition enumerates each legal choice exactly once.

**Check on the tiny example.** The five seatings of `n = 4, d = 1` are `1234, 1243, 1324, 2134, 2143`. ✓

### What it costs

`O(n x 2^(2d+1) x (2d+1))` time, `O(2^(2d+1))` memory.

| `d` | masks | steps for `n = 1000` |
|:---:|:---:|:---:|
| 1 | 8 | 24,000 |
| 2 | 32 | 160,000 |
| 4 | 512 | 4.6 million |
| 8 | 131,072 | 2.2 billion |

Beyond `d = 7` or so, this gets heavy. Many masks are unreachable, so a map of reachable states can help.

### Example problem E1: the seating

> **Problem.** Count permutations of `1..n` with `|p_i - i| <= d`, modulo `10^9 + 7`.
>
> Limits: `1 ≤ n ≤ 10^4`, `0 ≤ d ≤ 4`.
>
> Example: `n = 4, d = 1` gives `5`; `n = 5, d = 0` gives `1`.

**Plan.** The window DP.

**Testing.** The program was compared with all permutations up to `n = 8` and every `d` from 0 to 4, including `d` at least `n`.

**Contest version.**

{{code: CMB-04/band.contest.cpp region=snippet}}

**When** `d >= n`**,** nothing is restricted and the answer is `n!`.

### Very large n

The transition from step `i` to `i+1` is the same for every `i` away from the ends, so it is a fixed matrix on the masks. Raising that matrix to a power computes `n = 10^18` with about `states^3 x 60` work. Only reachable masks matter: for `d = 1` there are two, giving the familiar Fibonacci matrix.

### Other restrictions, other states

**Arbitrary allowed cells, small** `n`**.** Seats in order, mask of used guests, `2^n` states, `O(2^n n)`. The popcount of the mask is the seat number. See [[DP-04]].

**Comparisons between neighbours.** Keep the rank of the last value, [[DP-06.04]].

**Few forbidden cells.** Inclusion–exclusion over the number of forbidden cells used: `sum (-1)^j r_j (n-j)!`, where `r_j` counts ways to pick `j` forbidden cells in different rows and columns. These are **rook numbers**.

**Forbidden adjacent values.** Count permutations of `1..n` with no `p_{i+1} = p_i + 1`. Insert the largest value into smaller permutations, tracking the number of bad adjacencies: a two-dimensional DP.

The general question is: what must be remembered about the past to know which choices remain legal? The smaller that is, the faster the DP.

### Worked example: derangements by recurrence

Derangements, where no `p_i = i`, satisfy `D_n = (n - 1)(D_{n-1} + D_{n-2})`. Seat 1 goes to some guest `j != 1`, `n - 1` choices. Either guest 1 takes seat `j`, leaving `D_{n-2}`, or not, which is a derangement of `n - 1` items with seat `j` standing in for seat 1: `D_{n-1}`. The values are `1, 0, 1, 2, 9, 44`.

### Worked example: up, down, up

How many orders of `1..4` have the pattern "rises, falls, rises", such as `1 3 2 4`? Neighbours are compared, so the state must know the last value. But which values are still free? The trick is to store only the **rank** of the last one among those placed so far.

Let `f(i, j)` be the number of orders of `i` things in which the last is the `j`-th smallest. A new last element with rank `j` pushes the older ones with rank `≥ j` up by one. So:

- after a **rise**: `f(i, j) = f(i-1, 1) + … + f(i-1, j-1)`,
- after a **fall**: `f(i, j) = f(i-1, j) + … + f(i-1, i-1)`.

| `i` | step | `j = 1` | 2 | 3 | 4 | sum |
|:---:|:---|:---:|:---:|:---:|:---:|:---:|
| 1 | | 1 | | | | 1 |
| 2 | rise | 0 | 1 | | | 1 |
| 3 | fall | 1 | 1 | 0 | | 2 |
| 4 | rise | 0 | 1 | 2 | 2 | 5 |

Five orders: `1324, 1423, 2314, 2413, 3412`. ✓ With prefix sums each entry costs a constant, so `O(n²)` altogether. Any pattern of rises and falls works in the same way.

### Worked example: a few forbidden seats

If only a few cells are forbidden, count with rooks. Three guests, three seats. Guest 1 may not take seats 1 and 2, and guest 2 may not take seat 2.

Let `r_j` be the number of ways to choose `j` forbidden cells with no two in the same row or column. Here `r_0 = 1`, `r_1 = 3`, and `r_2 = 1`: only cells (1, 1) and (2, 2) go together. By inclusion–exclusion the number of permitted seatings is

`3! - 3·2! + 1·1! = 6 - 6 + 1 = 1`.

Indeed guest 1 must take seat 3, guest 2 seat 1, guest 3 seat 2. ✓

Derangements are the case where the forbidden cells are the diagonal: `r_j = C(n, j)`. If the forbidden cells fall into separate blocks, the rook numbers of the blocks are multiplied like polynomials.

### Which state for which restriction?

| restriction | state | cost |
|:---|:---|:---|
| near the own place | window mask | `n · 2^(2d+1)` |
| comparisons of neighbours | rank of the last | `n²` |
| few forbidden cells | rook numbers | depends on the shape |
| any cells, `n ≤ 20` | mask of used values | `2^n · n` |

If two restrictions meet, combine their states into one.

### Where the picture breaks

> [!picture] Where the spotlight stops being enough
> The window works because restrictions are local.
>
> | The picture says | What to remember |
> |---|---|
> | only nearby guests matter | a restriction on arbitrary pairs needs all used values |
> | the window is fixed width | per-seat intervals of different widths may need sorting and a product |
> | guests are distinct | identical guests need counting by types |
> | seats in order | sometimes order by the most constrained seat first |

### Mistakes and misconceptions

> [!watch] Leaving the guests below 1 free
> For seat 1 with `d = 1` the window shows the guests 0, 1, 2. Guest 0 does not exist. If the bit says "free", the DP seats this guest or waits for them, and the counts are wrong from the first step. Mark all numbers below 1 as used at the start.

> [!watch] Shifting without testing the leaving bit
> The dead states are merged with live ones once the bit that records the fault has gone, so the masks no longer mean what you think.

> [!watch] Not testing whether a guest already sits
> Without the test `mask >> k & 1`, guest 2 may take seat 1 and seat 2. For `n = 2`, `d = 1` you then count `2, 2` as an order. Only guests whose bit is 0 may be seated.

> [!watch] A wrong final mask
> After the last shift, the low `d` bits stand for the guests just below `n + 1`. They must all be seated. The higher bits are guests above `n`, who do not exist and must be free. So the right mask is `(1 << d) - 1`, not "all ones".

> [!watch] Adding up all final states
> For `n = 1`, `d = 1`, guest 1 or guest 2 can take the seat. The sum over all states gives 2, but guest 2 does not exist, and the answer is 1. Read only the one valid mask.

> [!watch] A window of width `d`
> With `d = 1`, seat 5 can take guest 4, 5 or 6: three guests. A mask of `d` or `d + 1` bits forgets some, and the count is too small. The width is `2d + 1`.

> [!watch] Writing the new layer into the old one
> If the same array holds the states before and after seat `i`, a freshly written state is read again in the same round and seats two guests on one chair. Fill a new array, starting with zeros, and swap.

### Check yourself

**1. Predict.** Answer for `n = 3, d = 1`?

<details class="answer">
<summary>Fibonacci</summary>

`3`: `123`, `213` and `132`. The other three move somebody by two places.

</details>

**2. True or false.** For `d = 0` the answer is always 1.

<details class="answer">
<summary>Identity only</summary>

True. Nobody may move, so only the original order remains.

</details>

**3. Find the bug.** The start state is `dp[0] = 1`.

<details class="answer">
<summary>Values below 1</summary>

They look unused, so every state dies when they leave the window. The low `d` bits must be set.

</details>

**4. What changes if...** the condition is `-1 <= p_i - i <= 2`?

<details class="answer">
<summary>Asymmetric window</summary>

At place `i` the values `i − 1` to `i + 2` are possible: a window of four, so masks with 4 bits. The rest of the DP stays the same.

</details>

**5. Compute by hand.** `D_4`.

<details class="answer">
<summary>3 (2 + 1)</summary>

`9`: `D_4 = 3 · (D_3 + D_2) = 3 · (2 + 1)`.

</details>

**6. Explain it back.** Why can two histories with the same mask be merged?

<details class="answer">
<summary>Same future</summary>

Legal completions depend only on the step and used set.

</details>

### Worked example: band two for four guests

With `d = 2` and `n = 4`, a guest may move up to two places. Only seatings that move someone three places are excluded: those with value 4 in seat 1 or value 1 in seat 4. There are `24` seatings, `6` with 4 in seat 1, `6` with 1 in seat 4, and `2` with both, so `24 - 6 - 6 + 2 = 14`. This is a good cross-check for the window program, and it is inclusion–exclusion again.

### Which masks are really reachable

At step `i`, exactly `i - 1` values are used. Values below the window account for `i - 1 - d` of them, so the window always holds exactly `d` used values. Therefore only masks with `d` set bits among `2d + 1` occur, at most `C(2d+1, d)`: for `d = 4` that is `126` rather than `512`, and for `d = 7` it is `6435` rather than `32768`. Indexing just those masks makes larger `d` practical and makes the transition matrix small enough to raise to a power.

For `d = 1` the masks with one bit are three, of which two are reachable, matching the Fibonacci behaviour.

### From counting to choosing

The same states solve optimisation versions: "seat every guest within `d` places and maximise the total happiness". Replace addition by maximum and counts by scores. Recording which choice gave each best score lets you rebuild the seating. Counting and optimising differ only in the two operations used to combine states.

### Change one thing

Additionally, no guest may sit in their own seat. Predict. In the loop, skip `v == i`; everything else is unchanged.

### Variants and extensions

- **Huge `n`.** If each item may move only a few places, the state is a small mask of used places. Then matrix powers do `n = 10¹⁸` ([[ALG-01.06]]).
- **Broken profile DP** for tilings, the same idea on grids.
- **Any allowed table.** The number of allowed permutations is the permanent of a 0/1 matrix. A DP over masks needs `n·2ⁿ` steps ([[DP-04.04]]).
- **Few forbidden squares.** Then inclusion–exclusion over rooks on these squares is faster than masks ([[CMB-04.01]]).

### What to practise next

- Run the masks for `n = 5, d = 1` by hand.
- Add the no-fixed-point rule.
- Then try the practice pack.

### Quick recap

- Local restriction gives a small window.
- Mask of used values in the window.
- Drop states that abandon a value.
- `O(n 2^(2d+1) d)`.
