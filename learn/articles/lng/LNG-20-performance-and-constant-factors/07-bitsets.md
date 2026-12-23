---
id: LNG-20.07
title: "Bitsets"
level: L5
hard: false
prereqs: [LNG-20.06]
cues: ["bitset", "subset sum speed up", "word parallelism", "64 at once", "bitset shift or", "reachable sums"]
---

> [!story] The attendance sheet
> A teacher has 64 pupils. In place of writing down the names of those present, she has a sheet with 64 small boxes. To find out who was there on Monday **and** on Tuesday, she lays one sheet over the other and holds them against the light. One look, 64 answers.
>
> For the processor, a word of 64 bits is such a sheet. "And", "or" and shifting treat all 64 boxes at once. A bitset is a pile of these sheets.

### The picture: sheets against the light

> [!picture] Boxes and sheets
> A yes-or-no question for each number needs only one box.
>
> | At school | In the program |
> |---|---|
> | one box | one bit |
> | a sheet with 64 boxes | one machine word |
> | a class of 100,000 pupils | `bitset<100000>`: 1563 words |
> | holding two sheets against the light | `a & b` |
> | moving the sheet by three boxes | `a << 3` |
> | counting the crosses | `a.count()` |

![Shifting the reachable set and or-ing adds an item to all totals at once.](img/bitset.svg)

### The idea in plain words

"Which sums can be formed from some of these numbers?" Let the bit `s` say whether the sum `s` is reachable. A new number `x` makes `s + x` reachable from each reachable `s`. For all `s` at once, that is a shift by `x`. "Without or with the number": `can |= can << x`. One line, and it treats 64 sums per step.

### A tiny example by hand

{{trace: LNG-20/bitset.trace.md}}

After the item 5: the old ones (0, 3) and the shifted ones (5, 8).

> [!pause] Predict first
> Add an item 2. Which sums are reachable then?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 0, 2, 3, 5, 7, 8, 10. (5 arises twice.)
>
> </details>

Think of a row of lamps, where lamp number `s` is on when the total `s` is reachable. At the start only lamp 0 is on. `b << 3` moves every light 3 places up, and the OR keeps the old lights too. Each old total either leaves the item or takes it.

The point of a bitset: one machine step moves 64 lamps at once.

### The precise version

`bitset<N>` has a fixed size that must be known when compiling. Positions run from 0 to `N − 1`.

{{code: LNG-20/bitset.teach.cpp region=solve}}

| Command | Meaning | Cost |
|---|---|---|
| `b[i]`, `b.set(i)`, `b.reset(i)`, `b.flip(i)` | one bit | `O(1)` |
| `&`, `\|`, `^`, `~`, `<<`, `>>` | all bits | `O(N/64)` |
| `b.count()` | number of ones | `O(N/64)` |
| `b.any()`, `b.none()`, `b.all()` | is there a one? | `O(N/64)` |
| `b._Find_first()`, `b._Find_next(i)` | next one (GCC) | `O(N/64)` at most |

### Why it works

**The invariant.** After the items `x1 … xi`, the bit `s` is 1 exactly when a selection of them has the sum `s`. For the next item: either it is left out (the bit was already 1) or taken (the bit `s − x` was 1). That is the "or" of the old set with the shifted one.

**Each item only once.** The right side is completely calculated from the **old** set before anything is stored. So an item cannot be added twice. With single cells, one had to take care of the direction ([[DP-02.01]]); here it happens by itself.

**In one breath.** A shift is an addition for the whole set.

**Check on the tiny example.** {0, 3} shifted by 5 gives {5, 8} ✓.

### What it costs

`O(n·S/64)` in place of `O(n·S)`. In a local run with 1000 items and sums up to 100,000: 1.9 ms with the bitset, 21 ms with a `char` array. Memory: 12.5 kilobytes in place of 100.

### Example problem E1: reachable sums

> **Problem.** Given items, answer queries "is total `s` reachable".
>
> Limits: items and totals up to `10^5`.
>
> Example: items `2 4 6`: total 7 is `NO`, total 12 is `YES`.

**From first reading to a plan.** Build the bitset once, then answer each query in constant time.

**Testing.** The result was compared with building the set of all sums up to the query.

{{code: LNG-20/bitset.contest.cpp region=snippet}}

### Sets of vertices: common neighbours

Give each vertex a bitset of its neighbours. Then `(adj[u] & adj[v]).count()` is the number of common neighbours.

**All pairs.** For 2000 vertices, there are 2·10^6 pairs with 2000 comparisons each: 4·10^9 single steps. In a local run it took 171 ms with bitsets. With `char` arrays, done side by side by the compiler, it took 592 ms.

**Counting triangles.** Add up the common neighbours over all **edges**, and divide by 3. For 10^5 edges and 2000 vertices: `10^5·32` words, a few milliseconds.

**An example.** The edges 0–1, 0–2, 1–2, 2–3. Neighbours: 0: {1, 2}, 1: {0, 2}, 2: {0, 1, 3}, 3: {2}. The edge 0–1 has the common neighbour 2, 0–2 has 1, 1–2 has 0, and 2–3 none. Together 3, divided by 3: one triangle ✓.

### Reachability

"Which vertices can be reached from each one?" For all pairs, `n²` bits are needed.

- **Graph without cycles:** go through the vertices in reverse topological order: `reach[v] = {v}` or-ed with `reach[w]` for all edges `v → w`: `O(m·n/64)`.
- **Any graph:** the triple loop of Warshall with a bitset as the innermost loop: `if (reach[i][k]) reach[i] |= reach[k]`: `O(n³/64)`. For `n = 2000`, that is 1.25·10^8 word steps.

**BFS on dense graphs.** Keep a bitset of the vertices not yet visited. From `v`, the new ones are `adj[v] & unvisited`, and `_Find_first` gives them one after another. Each vertex is taken out only once: `O(n²/64 + n)` in place of `O(n²)`.

### Which items were used?

The items 3, 5, 2, and the wanted sum 10. After each item, look only at the sums that are **new**: `(can << x) & ~can`.

| item | shifted | new ones | note |
|:---:|---|---|---|
| 3 | 3 | 3 | 3: item 3 |
| 5 | 5, 8 | 5, 8 | 5 and 8: item 5 |
| 2 | 2, 5, 7, 10 | 2, 7, 10 | 2, 7 and 10: item 2 |

The 5 was reachable before the item 2 and keeps its note. Now go back from 10: item 2, rest 8. Item 5, rest 3. Item 3, rest 0. The selection is 2, 5, 3 ✓.

Why can no item be used twice? The rest `s − x` was already reachable **before** `x` was treated. So its note belongs to an earlier item. The notes on the way back become earlier and earlier.

Each sum gets a note only once. So the notes cost `O(S)` in all, no matter how many items there are, and `_Find_next` leads directly from one new sum to the next.

### Going through the ones

With `for (i = b._Find_first(); i < b.size(); i = b._Find_next(i))`, one jumps from one to one. In a bitset with 100,000 places and 1000 ones, this took 0.003 ms, against 0.073 ms for testing all places. The two names begin with an underscore: they belong to GCC and not to the standard. With your own words (`vector<uint64_t>`), do the same with `countr_zero` and `x &= x − 1` ([[BITS-02]]).

### Searching text

For each letter `c`, a bitset `at[c]` of the places at which it stands in the text. For a pattern `p`: begin with all ones, and for each `j` do `ok &= at[p[j]] >> j`. The remaining ones are the starts of the matches. That costs `O(|p|·n/64)`. The strength lies in the variants: a joker is a skipped step, a choice of letters an "or" of several bitsets, and changing one letter of the text costs `O(1)`.

**Example.** The text `abcab`, the pattern `ab`. `at[a]` = {0, 3}, `at[b]` = {1, 4}. `at[a] >> 0` = {0, 3}, `at[b] >> 1` = {0, 3}. And: {0, 3} ✓.

### Two equal halves, a classic

"Divide the numbers into two groups with sums as equal as possible." Build the bitset of all sums, and look for the reachable sum closest to half of the total. For 3, 1, 4, 2, 2: the total is 12. All sums from 0 to 12 are reachable, so 6 as well: 4 + 2 against 3 + 1 + 2 ✓. With `n = 1000` numbers up to 100, sums up to 100,000 arise, and only up to half of it is needed: a bitset with 50,001 places. The work is `1000·782` word steps, about a millisecond.

If the numbers have a **total** of `S`, there is one more gain: at most `√(2S)` different values can occur. Together with grouping equal numbers, this gives `O(S·√S/64)` ([[DP-10.07]]). For `S = 10^6`, that is about 2·10^7 steps.

### When the size is not known

`bitset<N>` needs a fixed `N`. Three ways:

- **The largest size** of the statement. Simple, but wasteful if there are many small test cases.
- **Several sizes:** a template function `solve<N>` that calls itself with double the size until `n` fits.
- **An own class** with `vector<uint64_t>`. The shift by `x` is the only difficult part: `x / 64` whole words and `x % 64` bits, with the case `x % 64 = 0` treated separately, since shifting a word by 64 is undefined.

> [!pause] Quick check
> `n = 5000` sets with up to 5000 elements. How much memory do the bitsets need?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `5000·5000/8 ≈ 3.1` megabytes.
>
> </details>

### Where the picture breaks

> [!picture] Where the attendance sheet differs
> A sheet shows at a glance who is there. The program must still count.
>
> | The picture suggests | What is true |
> |---|---|
> | one box can contain a note | only yes or no; for counts one needs several bitsets or another tool |
> | comparing two sheets is a single step | one step per 64 boxes: `n/64`, and not constant |
> | sheets of any length | a multiple of 64, fixed when compiling |
> | "how many ways?" can be read off | no: 1 + 1 = 1 in the "or". Only "possible or not" |

### Mistakes and misconceptions

> [!watch] One place too few
> A `bitset<100000>` has the places 0 to 99,999. The sum 100,000 falls off the end without any error, and `can[100000]` reads outside. Sums start at 0, so you need one place more than the largest sum: `100001`.

> [!watch] Large bitsets as local variables
> `bitset<10^8>` takes 12.5 MB and can break the stack. Make it `static` or global.

> [!watch] `can << x` with `x ≥ N`
> For a `bitset<100>`, a shift by 100 gives only zeros, and that is what you want. If you build your own with `unsigned long long`, a shift by 64 is undefined. On many machines nothing is shifted at all, and wrong totals appear. Test `x < 64` before you shift a word.

> [!watch] Counting the ways with a bitset
> For the items 2, 3 and 5 the sum 5 can be formed in two ways, but the bit is only "yes". An OR of two yeses is one yes. For the exact number you need an array of numbers. Only "even or odd number of ways" works, with `^` in place of `|`.

> [!watch] Any number of times
> `can |= can << x` uses the item once. For "as often as you like", repeat with `x, 2x, 4x, …`: that gives all multiples.

> [!watch] Reading single bits in the innermost loop
> You store the marks in a bitset, but the inner loop asks `if (b[j])` for each `j`. Then you do as many steps as before, and each one costs an extra shift and mask. The gain of 64 comes only from operations on whole words, such as `a & b` and `count()`. Rewrite the loop as one of them.

> [!watch] Reading `n²/64` as `n`
> The factor 64 is large, but it is constant. For `n = 10^5` you get 1.6·10^8 word operations, which is fine. For `n = 10^6` it is 1.6·10^10, and that is far too slow. Put the numbers in before you decide.

### Check yourself

**1. Compute by hand.** The items 1, 2, 4. Which sums?

<details class="answer">
<summary>Answer</summary>

All sums from 0 to 7. The items are powers of two, so each sum is a binary number.

</details>

**2. Compute by hand.** How many words has `bitset<1000>`?

<details class="answer">
<summary>Answer</summary>

16, since `1000 / 64` is 15.6, rounded up.

</details>

**3. Predict.** 100 items of the value 50 and a limit of 5000. How many different sums?

<details class="answer">
<summary>Answer</summary>

101. Only the multiples of 50 from 0 to 5000 occur, however many items there are.

</details>

**4. True or false.** `(a & b).count()` changes `a`.

<details class="answer">
<summary>Answer</summary>

False. A new bitset arises. `a &= b` would change it.

</details>

**5. Find the bug.** In a DP with a `char` array, someone writes `for (s = x; s <= S; ++s) can[s] |= can[s − x];`.

<details class="answer">
<summary>Answer</summary>

With rising `s`, `can[s − x]` may contain the same item already, so it is used several times. For "once", `s` must fall.

</details>

**6. What changes if.** there are many equal items, such as 1000 times the value 7?

<details class="answer">
<summary>Answer</summary>

Combine them: groups of 1, 2, 4, …, and the rest. That is about `log2` shifts in place of 1000 ([[DP-10]]).

</details>

**7. Explain it back.** Why is the gain about 64 and yet only 11 in the measurement?

<details class="answer">
<summary>Answer</summary>

The `char` version was already good: no jumps, and everything in the cache, about 5 cells per nanosecond. The bitset must read, shift, combine and store two neighbouring words per step. The number of steps falls by 64, but each one costs more.

</details>

### Change one thing

You want not only "reachable?", but also **which** items were used. Predict how to save memory.

A bitset per item would need `n·S/8` bytes: for 1000 items and 10^5 sums, 12.5 MB, which is fine. For more: note for each sum the **first** item with which it became reachable. The new sums of a step are `(can << x) & ~can`, and each sum becomes new only once. So all notes together cost `O(S)`. Then go back: from `s`, take the noted item `x` and go on with `s − x`.

### Quick recap

- One bit per yes-or-no, 64 per step.
- Knapsack: `can |= can << x`.
- Common neighbours: `(a & b).count()`; reachability by "or".
- `_Find_first` and `_Find_next` jump from one to one.
- Only possible or impossible, no counts; the size is fixed.
