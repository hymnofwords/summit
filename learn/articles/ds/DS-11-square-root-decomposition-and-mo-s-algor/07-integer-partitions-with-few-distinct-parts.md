---
id: DS-11.07
title: "Subset sums when there are few distinct sizes"
level: L5
hard: false
prereqs: [DS-11.06]
cues: ["sum of parts is bounded", "only sqrt distinct sizes", "subset sum with many duplicates", "binary splitting of counts", "component sizes knapsack", "bitset knapsack"]
---

> [!story] The crate loader
> A loader has thousands of crates whose weights add up to at most a hundred tonnes, and wants every total weight that some selection of crates can make.
>
> Trying each crate in turn is slow. But the loader notices that thousands of crates cannot all be different: different weights add up fast. There are only a few hundred distinct weights, each repeated many times.

If positive integers add to `n`, there are fewer than `√(2n)` **distinct** values among them. That small fact turns a slow subset-sum into a fast one.

### The picture: bundles of equal crates

> [!picture] Tie equal crates together
> Five crates of weight 5 can be replaced by a bundle of one, a bundle of two, and a bundle of the remaining two. Picking some bundles can still make any count from zero to five.
>
> | In the warehouse | In the program |
> |---|---|
> | crates | the parts |
> | equal weights | one entry of `howMany` |
> | bundles 1, 2, 4, rest | binary splitting |
> | totals that can be made | a `bitset` |
> | adding a bundle of weight `w` | shift by `w`, then OR into the set |

![Five parts of size five become bundles of five, ten and ten.](img/parts.svg)

### The idea in plain words

**Count the distinct sizes.** `1 + 2 + ... + k` is about `k^2 / 2`. So `k` distinct sizes need a total of at least `k^2 / 2`.

**Compress repeats.** `c` equal parts become about `log c` bundles.

**Total bundles** is `O(√n)` in the worst case, and each costs one shift-and-or on a bitset.

### A tiny example by hand

Parts: two of size 1 and five of size 5.

> [!pause] Before the table: predict
> Can the total 13 be made? Which bundles cover the five 5s?

{{trace: DS-11/parts.trace.md}}

The five 5s become bundles of 1, 2 and 2 copies, weighing 5, 10 and 10. The two 1s become two bundles of 1. After five shifts every reachable total is listed. The total 13 is not there, because the two 1s can only add 0, 1 or 2 to a multiple of 5. The total 16 is there: `15 + 1`.

### The precise version

1. Count how many parts have each size.
2. For each size `s` with count `c`: take bundles of `1, 2, 4, ...` copies while they fit, then one bundle with the remainder.
3. For each bundle of weight `w`: `can |= can << w`, starting from `can[0] = 1`.

{{code: DS-11/parts.teach.cpp region=solve}}

Rules to remember:

1. **Each bundle is used at most once.**
2. **The remainder bundle must not be a full power of two,** or counts beyond `c` appear.
3. **Bitset size is the maximum total plus one.**
4. **Skip bundles heavier than the limit.**

### Why it works

**In one breath.** Bundles `1, 2, 4, ..., rest` can represent exactly the counts `0..c`.

**Proof.** The powers `1, 2, ..., 2^{t-1}` represent every number from 0 to `2^t - 1`. Let `r = c - (2^t - 1)` with `0 ≤ r < 2^t + 1`. Adding the bundle `r` gives also every number from `r` to `c`. Since `r ≤ 2^t`, the two ranges join, so all of `0..c` is covered and nothing above `c`, the sum of all bundles.

**Bound on bundles.** A size `s` with count `c` contributes at most `1 + log2 c` bundles, which is never more than `4 c^{1/4}`. Write `c^{1/4}` as `(sc)^{1/4} / s^{1/4}`. There are `d < √(2n)` distinct sizes and the values `sc` add to `n`. Hölder's inequality then bounds the sum of `c^{1/4}` by `n^{1/4}` times `(sum of s^{-1/3})^{3/4}`. The sum inside is largest for sizes `1..d`, where it is at most `1.5 d^{2/3}`. The bracket is therefore about `d^{1/2}`, near `n^{1/4}`, and the total is `O(√n)`.

**Check on the tiny example.** Counts `0..5` from bundles 1, 2, 2: `0,1,2,3,4,5`. ✓

### What it costs

One `bitset` shift and or costs `n / 64` word operations. With `O(√n)` bundles the total is `O(n √n / 64)`. For `n = 10^5`: at most about 770 bundles times 1,600 words, about `1.2 * 10^6` operations. Without bundling, `10^5` parts give `1.6 * 10^8`.

| method | time for total `n` |
|:---|:---|
| boolean DP over all parts | `O(n x parts)` |
| bitset over all parts | `O(n x parts / 64)` |
| bitset with bundles | `O(n √n / 64)` |

### Example problem E1: the loader

> **Problem.** Given `k` weights with sum at most `10^5`, print all totals that some subset makes.
>
> Limits: `1 ≤ k ≤ 10^5`.
>
> Example: weights `5 5 5 5 5 1 1`: the totals include `12` and `16`, but not `13`.

**Plan.** Count, bundle, shift.

**Testing.** The program was compared with a set of sums, with many repeated weights.

**Contest version.**

{{code: DS-11/parts.contest.cpp region=snippet}}

### Where the sizes come from

**Connected components.** The sizes of components sum to `n`. "Can some components be chosen with exactly half the vertices?" is this problem. It appears in team-splitting tasks where friends must stay together.

**Cycle lengths** of a permutation sum to `n`.

**String lengths** with total at most `10^6` have at most about 1,400 distinct values. When matching many patterns, grouping by length means only that many different windows.

**Vertex degrees** sum to `2m`, so there are `O(√m)` distinct degrees.

### Worked example: balance two teams

Friend groups have sizes `4, 3, 3, 2, 1, 1`, total 14. Bundles: `4`; `3, 3`; `2`; `1, 1`. Starting from `{0}` the reachable totals grow until they include 7, for instance `4 + 3`. So an even split exists. To list which groups, keep the bitset after each bundle and walk backwards: at each step, if the total minus the bundle weight was reachable before it, take the bundle.

### The distinct-sizes bound, exactly

With distinct positive integers `s_1 < s_2 < ... < s_k`, `s_i ≥ i`, so their sum is at least `k(k+1)/2`. If the sum is at most `n`, then `k(k+1)/2 ≤ n`, giving `k < √(2n)`. For `n = 10^5`, `k ≤ 446`; for `n = 10^6`, `k ≤ 1,413`.

### Counting partitions

To count ways rather than test reachability, bitsets are not enough. Use the bounded-knapsack recurrence per distinct size, adding in steps of `s` with a sliding sum, in `O(n)` per size, so `O(n √n)` overall.

### Recovering a selection

Reachability alone says whether a split exists. To produce it, remember for each total the first bundle that reached it: after the shift for bundle `j`, the newly set bits are `can & ~before`, and each of them records `j`. Walking back from the target, take the recorded bundle and subtract its weight. Because the recorded index strictly decreases along the walk, no bundle is used twice.

This costs one extra pass over the new bits, and each bit is new only once, so the total extra work is `O(n)` plus a word-scan per bundle.

### Another way to bundle: carrying

Go through the sizes from small to large. If a size `s` occurs three times or more, keep one or two copies and turn the others, two at a time, into copies of size `2s`. For five 5s: keep one, and make two 10s. The parts are now 1, 1, 5, 10, 10.

Are the same totals possible? With five 5s one gets 0, 5, 10, 15, 20, 25. With 5, 10, 10 as well. ✓ In general, one or two single copies suffice to fill the gaps between even numbers of them.

After this pass every size occurs at most twice. The sum has not changed. With a sum of `10^5` at most 446 different sizes are possible, because `1 + 2 + … + 447` is already 100,128. So there are at most 892 parts, no matter how the input looked.

Each shift of a bitset with `10^5` bits touches 1,563 machine words. So everything together costs at most 1.4 million word operations. Such a small number is a good sign: here you may well solve several test cases, or repeat the calculation with one part left out.

### Where the picture breaks

> [!picture] Where bundling stops helping
> The saving needs repeats.
>
> | The picture says | What to remember |
> |---|---|
> | few distinct weights | only because the sum is bounded |
> | bundles are free | they preserve reachability, not the number of ways |
> | a bitset is fixed size | the limit must be known at compile time, or use the next power of two |
> | big parts are rare | a part above the limit can be dropped |

### Mistakes and misconceptions

> [!watch] Bundles of powers of two without the remainder
> For five copies, the bundles 1, 2, 4 also allow 7 copies, which you do not have. The bundles 1, 2 alone reach only 3. Take powers of two while they fit, then the rest: 1, 2, 2 gives every number from 0 to 5 and nothing more.

> [!watch] Using one bundle several times
> A bundle of weight 5 allows the totals 0 and 5. An upward loop `if (can[t - 5]) can[t] = true` in the same array also marks 10, 15 and so on. With a bitset, one line `bits |= bits << 5` uses the bundle once. In a plain array, go downwards.

> [!watch] Applying it when the total is huge
> The bitset has one bit per possible total. Three parts of size 10^12 would need 10^12 bits, 125 GB, although there are only three parts. The method lives from a small **sum** (up to about 10^6). For few large parts, try all subsets or meet in the middle.

> [!watch] Looking for the chosen parts in the final bitset
> The last bitset says that 16 is possible, not how. Several combinations may lead there. For each total, record the bundle that made it reachable first; then walk back from 16, subtracting the recorded weights.

> [!watch] Forgetting that the total 0 is possible
> If all bits start at 0, every shift moves zeros, and no total is ever reachable. Choosing nothing gives the total 0: set bit 0 before the first bundle.

> [!watch] A large bitset as a local variable
> `bitset<10000000>` takes 1.25 MB. A main thread on Windows often has a stack of 1 MB, and the program crashes before its first output. Make it global or `static`, all the more in a recursive function.

> [!watch] Reading the bitset as a number of ways
> For the parts 2 and 2 the bit for total 2 is 1, although you can choose either part. "Or" remembers only yes or no. If the question is "in how many ways?", you need an array of counts and an addition for each part.

### Check yourself

**1. Predict.** At most how many distinct positive sizes can sum to 55?

<details class="answer">
<summary>Triangular</summary>

`10`, because `1 + 2 + … + 10 = 55` already uses the whole sum with the smallest possible sizes.

</details>

**2. True or false.** Bundling changes which totals are reachable.

<details class="answer">
<summary>Same</summary>

False. With the bundles 1, 2, 2 you can form every number of copies from 0 to 5 and no other number. So the same totals are reachable.

</details>

**3. Find the bug.** For `c = 6`, bundles `1, 2, 4`.

<details class="answer">
<summary>Too many</summary>

They allow 7. The bundles should be `1, 2, 3`.

</details>

**4. What changes if...** each size may be used without limit?

<details class="answer">
<summary>Unbounded</summary>

Then no bundles are needed. Shift by `s`, then by `2s`, `4s` and so on up to the limit: after the step with `2^j · s` all numbers of copies up to `2^(j+1) − 1` are covered.

</details>

**5. Compute by hand.** Bundles for `c = 10`.

<details class="answer">
<summary>Rest</summary>

`1, 2, 4, 3`. The powers add up to 7, and the remaining 3 copies form the last bundle.

</details>

**6. Explain it back.** Why does a sum bound limit variety?

<details class="answer">
<summary>Costs add</summary>

`k` different sizes have a sum of at least `1 + 2 + … + k`, about `k²/2`. If the sum is at most `n`, then `k` is at most about `√(2n)`.

</details>

### Following the shifts

Take parts `5, 5, 5, 5, 5, 1, 1`. The set starts as `{0}`. Each shift copies the set, moves the copy up by the bundle weight, and merges the two.

After the bundles `1` and `1` the set is `{0, 1, 2}`. The bundle 5 adds `{5, 6, 7}`. The first 10 adds `{10, 11, 12, 15, 16, 17}`. The second 10 adds `{20, 21, 22, 25, 26, 27}`, and repeats some totals already present, which costs nothing.

The gaps tell you something. Totals 3 and 4 are impossible, since two ones reach only 2 and the next part is 5.

### A second use: orientations

Each connected component of a graph is bipartite, with sides of sizes `x` and `y`. You must choose, for every component, which side gets colour one, and you want a total of exactly `t`. Start with the sum of the smaller sides. Each component then offers an optional extra `|x - y|`. That is a subset sum over the differences, and the differences add to at most the number of vertices, so bundling applies unchanged.

This reduction, take the forced part first and keep only the optional difference, is worth remembering. It turns many "choose one of two per group" tasks into plain subset sum.

### When not to bundle

If there are only a few dozen parts, shift once per part; bundling adds code for no gain. If the parts are huge but few, a bitset the size of their sum will not fit, and meet in the middle, splitting the parts into two halves, is the tool instead. Check the sum first, then the count, and choose.

### Change one thing

The question is the minimum number of parts needed to reach each total. Predict. Bitsets no longer suffice; use bounded-knapsack with a sliding-window minimum per size, `O(n)` each, `O(n √n)` in total.

### Variants and extensions

- **Counting.** Count ways modulo a prime instead of yes or no. A size that occurs `c` times is handled with a sliding sum per remainder.
- **Fewest parts.** Store the smallest number of parts per total. A sliding-window minimum handles the copies ([[DS-12.05]]).
- **A bitset of the right size.** `bitset<N>` needs a constant `N`. A function template can call itself with doubled `N` until it is large enough.
- **Pairing.** If a size occurs three times or more, replace two copies by one of double size. At most two copies of each size remain.

### What to practise next

- Code the two-teams reconstruction.
- Time with and without bundling.
- Continue with Hilbert order.

### Quick recap

- Sum `n` means under `√(2n)` distinct sizes.
- Bundle repeats in binary.
- Shift and or on a bitset.
- `O(n √n / 64)`.
