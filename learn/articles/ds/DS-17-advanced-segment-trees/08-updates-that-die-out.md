---
id: DS-17.08
title: "Updates that die out: roots, remainders and other shrinking changes"
level: L6
hard: false
prereqs: [DS-09.02]
cues: ["replace every value in a range by its square root", "take every value modulo m", "range update that cannot be a lazy tag", "each element changes only a few times", "skip a node when nothing changes"]
---

> [!story] The fading photographs
> An archive has 200,000 photographs, each with a brightness. A clumsy cleaning machine runs over a range of the shelf, and each brightness it touches is replaced by its square root, rounded down. Between the runs people ask for the total brightness of a range.
>
> A lazy tag needs a rule for the whole block: "add 5 to each" changes the sum by 5 times the length. But what do square roots do to a sum? `√16 + √9 = 7`, while `√25 = 5`. There is no rule. So the machine must touch each photograph on its own. That sounds hopeless, until you look at one photograph: 1,000,000, then 1,000, then 31, then 5, then 2, then 1, and then nothing ever changes again.

### The picture

> [!picture] Rooms where the light is already out
> A caretaker walks through a large building to switch off lamps. At each door hangs a sign with the brightest lamp behind it. If the sign says "at most 1", the caretaker does not go in.
>
> | In the building | In the program |
> |---|---|
> | a wing, a floor, a room | a node of the segment tree |
> | the sign at the door | `high[v]`, the largest value below |
> | "nothing to do here" | `idle(high[v])` is true |
> | dimming one lamp | `change` at a leaf |
> | each lamp can be dimmed only a few times | the bound on the total work |

![The walk stops at nodes whose largest value is at most 1](img/fading.svg)

### The idea in plain words

Do the update by brute force, one leaf after the other, but **skip each block in which nothing would change**. To decide that, a small summary of the block is enough, usually its maximum. If each value can change only a few times during its life, all the brute force together is cheap.

This is a different way to make range updates fast. A lazy tag is fast since it postpones work. Here the work is really done, but there is only a limited amount of it.

### A tiny example by hand

The values `100 7 50 16 3`. The operations: remainder modulo 20 on everything, then the square root on everything.

| step | values | sum |
|---|---|---:|
| start | 100, 7, 50, 16, 3 | 176 |
| modulo 20 | 0, 7, 10, 16, 3 | 36 |
| square root | 0, 2, 3, 4, 1 | 10 |
| square root | 0, 1, 1, 2, 1 | 5 |
| square root | 0, 1, 1, 1, 1 | 4 |
| square root | no change, the root node is skipped | 4 |

At "modulo 20", only 100 and 50 change. The other values are below 20 and stay. A block with a maximum of 19 would be skipped without a visit to its leaves.

> [!pause] How often can a value up to `10^18` change under square roots?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `10^18`, `10^9`, 31622, 177, 13, 3, 1. Six changes. Each square root halves the number of digits.
>
> </details>

### The precise version

Each node stores the sum and the maximum of its block. An update on `[l, r)`:

1. If the block does not meet the range, or if `idle(high)` says that nothing changes, stop.
2. At a leaf, compute the new value.
3. Otherwise go into both children, then recompute sum and maximum.

{{code: DS-17/fading.main.cpp region=tree}}

The two functions are handed in from outside. So one tree serves several updates:

{{code: DS-17/fading.main.cpp region=uses}}

There are no lazy tags at all. Everything below a node is always up to date.

### Why it works

It is right for a simple reason: a block is skipped only if none of its values would change. The interesting part is the cost.

**Square roots.** A value above 1 drops to at most its square root. A value of up to `10^18` changes at most 6 times until it is 1. Each change costs a walk of `log n` nodes. So `n` values cost at most `6 n log n` in total, no matter how many operations come.

**Remainders.** If `x ≥ m`, then `x mod m` is less than `x / 2`. For `m ≤ x/2` the remainder is below `m`, so below `x/2`. For `m > x/2` it is `x - m`, so below `x/2` as well. So each change halves the value at least, and a value up to `10^9` changes at most 30 times.

**Setting a value.** "`a[i] = x`" can make a value large again. It pays for its own future: one operation gives at most 30 new changes. So `n` values and `q` operations cost `O((n + q) log V log n)` together.

**In one breath.** Each real change halves something, and halving ends soon.

### What it costs

For `n = q = 2 · 10^5` and square roots: at most `6 · 2 · 10^5` leaf changes with 18 nodes each, about 20 million steps, plus `O(log n)` per operation for the borders. For remainders the bound is five times higher, but real data are far below it.

### Example problem E1: three kinds of operations

> **Problem.** `n` values up to `10^9`, `q` operations: take a range modulo `m`, set one value, print the sum of a range.
>
> Limits: `n, q ≤ 10^5`.

**From first reading to a plan.** "Range modulo `m`" has no tag, because the results differ from value to value. Ask how often one value can change: about 30 times. So use the tree with the maximum and skip blocks with a maximum below `m`.

This is a well-known contest problem at about 2300. Many who fail it try to invent a tag. The question that opens it is always the same: **how many times can a single element really change?**

### A list of updates that die out

| Update on a range | A value stops changing when | Changes per value |
|---|---|---:|
| square root, rounded down | at most 1 | about 6 |
| modulo `m` | below `m` | `log V` |
| divide by `d ≥ 2`, rounded down | 0 | `log V` |
| replace by the number of divisors | 1 or 2 | about 6 for `10^6` |
| replace by Euler's `φ` | 1 | `log V` |
| replace by the sum of digits | below 10 | about 3 |
| AND with a mask | all bits outside the mask are gone | number of bits |
| subtract 1 if positive | 0 | `V`, too many! |

The last row is the warning. "Shrinks" is not enough; the value must shrink **fast**. For "subtract 1", use beats or a tag ([[DS-17.01]]).

For divisors the maximum as a sign works too: 1 and 2 are the fixed points, `d(1) = 1` and `d(2) = 2`. If the maximum is at most 2, skip the block. For AND you need another sign: the OR of the block. If `OR & ~mask` is 0, nothing changes.

> [!pause] Which sign would you use for "divide by `d`"?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The maximum. If it is 0, all values are 0 and stay so. And `d = 1` changes nothing, so skip the whole operation. If you forget this case, each such operation costs a full walk for nothing.
>
> </details>

### A second example: when all values in the block move alike

What if there are also range additions? Then values can grow again, for all at once, and the counting above fails. The way out is another potential: the **spread** `max - min` of a block.

Take "add `c` to a range" and "divide a range by `d`, rounded down". A division shrinks the spread by the factor `d`, too. When the spread is 0 or 1, the whole block changes in a simple way: if `max - max/d` equals `min - min/d`, every value in the block falls by the same amount. That is an ordinary range addition with a negative number, and a lazy tag can do it.

So the rule becomes: if all values of the block would change **by the same amount**, set a tag. Otherwise go down. Each addition touches only `O(log n)` blocks whose spread can grow, so the total stays `O((n + q) log n log V)`.

Example: the block `7 8` and a division by 2. `7 - 3 = 4` and `8 - 4 = 4`: both fall by 4. The tag "-4" is right. The block `7 9`: `7 - 3 = 4`, `9 - 4 = 5`. So go down.

The same works for square roots with additions, since `√(x + 1)` and `√x`, rounded down, differ by at most 1.

### Without a tree

If there are only shrinking updates and sums, you can do without the recursive tree. Keep a Fenwick tree for the sums and a DSU that jumps to the next value that can still change ([[DS-06.03]]). For square roots: start at `find(l)`, change the value, add the difference to the Fenwick tree, and if the value is now at most 1, join its position with the next one. Each dead position is skipped for ever. This version is short and very fast. It fails as soon as a value can come back to life.

### How it differs from beats

Segment tree beats ([[DS-17.01]]) also stop early and go deeper when they have to. There the depth is paid by the number of **different** values in a block. Here it is paid by the size of each value. So ask first: does the change bring values together (`min(value, x)`), or does it make each value small (`√`, `mod`)? The first is beats, the second is this section.

### Where the picture breaks

> [!picture] Where the dark rooms mislead
>
> | The picture suggests | What is true |
> |---|---|
> | a lamp that is out stays out | an operation "set" or "add" can light it again; then count new changes per operation |
> | the maximum is always the right sign | for AND it is the OR, with additions it is the spread |
> | each single operation is fast | one operation may cost `n log n`; only the sum over all is small |

### Mistakes and misconceptions

> [!watch] Stopping only when the maximum is exactly 1
> The square root leaves 1 and 0 unchanged. If a block contains only zeros, its maximum is 0, not 1, and the test `high == 1` sends you down to every leaf each time. With 10^5 zeros that is slow again. Use `high <= 1`.

> [!watch] `sqrt` with `double` for large values
> For values around `10^18`, `sqrt` may be off by one. Correct it with two small loops, as in the code.

> [!watch] Skipping by the sum
> "If the sum equals the length, everything is 1" fails with zeros: `0 2` has the sum 2 and the length 2. Use the maximum.

> [!watch] Forgetting to recompute the maximum after an update
> Then the sign at the door is out of date. The program stays right but becomes slow, because it keeps entering dark rooms.

> [!watch] Building a tag for the remainder
> "First modulo 7, then modulo 5" is not "modulo 5": `12 mod 7 mod 5 = 0`, but `12 mod 5 = 2`. Tags like this cannot be combined.

> [!watch] Assuming the bound with range additions
> `+1` on everything, then a square root, and so on: with a maximum as the sign, each round can touch all leaves. Use the spread.

> [!watch] Testing only random data
> You forgot to renew the maximum after a "set". In a random test, all values are 0 or 1 after a few operations, and nobody notices. Now set one value to 100 and take roots of the whole range: the old maximum 1 says "nothing to do", and 100 stays. Test with many large "set" operations.

### Check yourself

**1. Compute by hand.** How often does 200 change under "number of divisors" until it is stable?

<details class="answer">
<summary>Answer</summary>

`200 = 2³·5²` has 12 divisors, 12 has 6, 6 has 4, 4 has 3, 3 has 2, and 2 stays. Five changes.

</details>

**2. Predict.** Every operation is "modulo `10^9 + 1`" on the full range, all values are at most `10^9`. What does each one cost?

<details class="answer">
<summary>Answer</summary>

One step. The maximum at the root is below `m`, so the root is skipped.

</details>

**3. True or false.** `x mod m < x / 2` holds for each `m ≤ x`.

<details class="answer">
<summary>Answer</summary>

True. For `m ≤ x/2` the remainder is below `m`. For larger `m`, it is `x - m < x/2`.

</details>

**4. Find the bug.** The program for "divide by `d`" is far too slow for one test in which every `d` is 1.

<details class="answer">
<summary>Answer</summary>

Nothing changes, but the maximum is above 0, so the walk visits every leaf each time. Skip the operation for `d = 1`.

</details>

**5. Explain it back.** Why does "set one value" not spoil the bound?

<details class="answer">
<summary>Answer</summary>

It affects one value, and that value can then change at most `log V` more times. So each operation brings only a small amount of new work.

</details>

**6. What changes if.** you need the maximum of a range and not the sum?

<details class="answer">
<summary>Answer</summary>

Nothing in the update. The maximum of each block is stored already, so the question can read it.

</details>

**7. Estimate.** `n = 10^5` values up to `10^12` under square roots. How many leaf changes are there at most?

<details class="answer">
<summary>Answer</summary>

`10^12, 10^6, 1000, 31, 5, 2, 1`: six changes per value, so 600,000 in total.

</details>

### Change one thing

The machine now replaces each brightness `x` by `x² mod p` for a fixed small prime `p`. Predict whether the values die out.

They do not reach a fixed value, but they end in a **cycle**: squaring modulo `p` is a function on finitely many numbers ([[GR-07.05]]). If all cycle lengths divide a small number `L`, then each node stores the sums for the next `L` steps, and an update rotates them. Before that phase, each value takes only a few steps until it reaches its cycle, and these are done by brute force. It is the same plan: brute force for the short beginning, a tag for the regular rest.

### Quick recap

- Ask first how often one element can really change.
- If it is only a few times, update leaf by leaf and skip blocks where nothing changes.
- The sign at the node: maximum for roots, remainders and divisions, OR for AND, spread with additions.
- Total cost `O((n + q) log V log n)`, although a single operation may be expensive.
- "Shrinks slowly" is not enough. For that you need tags or beats.
