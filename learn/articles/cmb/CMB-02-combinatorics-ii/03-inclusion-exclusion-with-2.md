---
id: CMB-02.03
title: "Inclusion–exclusion with 2 and 3 sets"
level: L4
hard: false
prereqs: [CMB-01]
cues: ["inclusion-exclusion", "at least one of", "divisible by a or b or c", "count the union", "overlapping sets", "either or both", "Venn diagram counting"]
---

> [!story] The lift that skips floors
> A building has 30 floors. A maintenance robot visits every floor that is a multiple of 2, of 3 or of 5. How many floors does it visit? Adding `15 + 10 + 6 = 31` gives more floors than the building has.
>
> Floor 30 was counted three times, floor 6 twice. Fixing the double counting, and then fixing the fix, gives exactly `22`. That give-and-take is inclusion–exclusion.

The sum rule of [[CMB-01]] adds sizes of groups that do not overlap. When they do overlap, each shared member is counted once for every group it belongs to. Inclusion–exclusion repairs the count by subtracting the overlaps and adding back the overlaps of overlaps.

### The picture: guests who like tea or coffee

> [!picture] Two queues with friends in both
> At a party you count tea drinkers and coffee drinkers. Those who drink both were counted in each group. Subtract them once and each person is counted once.
>
> | At the party | In the maths |
> |---|---|
> | tea drinkers | set `A` |
> | coffee drinkers | set `B` |
> | those who drink both | `A ∩ B` |
> | guests who drink something | `A ∪ B` |
> | the double count removed | subtract the size of `A ∩ B` |

![Three circles for multiples of 2, 3 and 5 among 1 to 30, with the size of each region written inside.](img/venn.svg)

### The idea in plain words

**Count, correct, count back.** Add the sizes of the single sets. That counts members of two sets twice, so subtract each pairwise overlap. Members of all three were added three times and then removed three times, so they are now counted zero times. Add the triple overlap once.

### A tiny example by hand

> [!pause] Before the table: predict
> How many of the numbers 1..30 are divisible by 2, 3 or 5? How many times does the number 6 appear in the plain sum?

{{trace: CMB-02/sets.trace.md}}

Each region ends with the value `1` in the last column, which means every number in the union is counted exactly once. The total is `22`. The pieces are `15 + 10 + 6 = 31`, minus `5 + 3 + 2 = 10`, plus `1`.

### The precise version

For two sets: `|A ∪ B| = |A| + |B| - |A ∩ B|`.

For three: `|A ∪ B ∪ C| = |A| + |B| + |C| - |A ∩ B| - |A ∩ C| - |B ∩ C| + |A ∩ B ∩ C|`.

**Counting multiples.** Among `1..N` there are `floor(N / d)` multiples of `d`. The multiples of both `a` and `b` are the multiples of `lcm(a, b)`.

{{code: CMB-02/sets.teach.cpp region=solve}}

Rules to remember:

1. **The intersection of "multiple of a" and "multiple of b" uses** `lcm`**,** not the product.
2. **Signs alternate with the number of sets:** odd sizes add, even sizes subtract.
3. **"None of them" is** `total - union`**.** That is often the question really asked.
4. `lcm` **can overflow.** If it passes `N`, its term is zero.

### Why it works

**In one breath.** A member of exactly `m` of the sets is counted `m - C(m, 2) + C(m, 3)` times, which is `1` for `m = 1, 2, 3`.

**Proof for three sets.** Take an element in exactly `m` sets. The single terms count it `m` times. The pair terms subtract it `C(m, 2)` times. The triple term adds it `C(m, 3)` times. For `m = 1`: `1`. For `m = 2`: `2 - 1 = 1`. For `m = 3`: `3 - 3 + 1 = 1`. For `m = 0` all terms vanish. So the total counts each element of the union once and each other element not at all.

**Two sets** is the same argument with `m = 1, 2`.

**Check on the tiny example.** The number 6 is in the sets for 2 and 3, `m = 2`. It is added twice and subtracted once. The number 30 has `m = 3`, added three times, removed three times, added once. ✓

### What it costs

Seven terms for three sets, each a division and possibly an `lcm`: constant time, even for `N = 10^18`. A loop over `1..N` would take `10^18` steps.

### Example problem E1: the maintenance robot

> **Problem.** Count the floors among `1..N` that are multiples of at least one of `a`, `b`, `c`.
>
> Limits: `0 ≤ N ≤ 10^12`, `1 ≤ a, b, c ≤ 10^4`.
>
> Example: `30 2 3 5` gives `22`. `100 2 2 2` gives `50`.

**Plan.** Apply the three-set formula with `lcm`.

**Testing.** The program was compared with a loop over every floor, with repeated and coprime divisors in the random inputs.

**Contest version,** which loops over the seven non-empty subsets:

{{code: CMB-02/sets.contest.cpp region=snippet}}

**How it reads.** The subset is a 3-bit number. Its size decides the sign, and its `lcm` decides the term.

### Worked example: when only totals are known

In a class of 40 pupils, 30 like football and 25 like swimming. How many like both? You cannot know it exactly, but there are limits.

- **At most** 25: all swimmers may also like football.
- **At least** `30 + 25 - 40 = 15`: more than 40 pupils do not exist, so the overlap must swallow the surplus.

If you also learn that 4 like neither, then 36 like something, and the overlap is exactly `30 + 25 - 36 = 19`.

For `k` groups the lower limit for "in all of them" is `(sum of sizes) - (k - 1) · total`, if that is positive. Quick questions of the kind "at least how many must have everything?" use exactly this.

### Worked example: filling in the regions

Three clubs with 20, 18 and 15 members. Pairs overlap in 7, 6 and 5, and 3 people are in all three. How many are in exactly one club?

Work from the inside outwards. The centre has 3. The regions "exactly these two" have `7 - 3 = 4`, `6 - 3 = 3` and `5 - 3 = 2`. Club A has 20 members. If its overlaps are 7 with B and 6 with C, then `20 - 4 - 3 - 3 = 10` are only in A. Club B: `18 - 4 - 2 - 3 = 9`. Club C: `15 - 3 - 2 - 3 = 7`.

Exactly one club: `10 + 9 + 7 = 26`. In total `26 + 4 + 3 + 2 + 3 = 38`, and by the formula `20 + 18 + 15 - 7 - 6 - 5 + 3 = 38`. ✓

If a region comes out negative, the numbers of the statement contradict each other. That too can be the task.

### Where the picture breaks

> [!picture] Where two queues stop helping
> A Venn picture grows unreadable and hides structure.
>
> | The picture says | What to remember |
> |---|---|
> | you can draw the sets | four or more circles cannot show every region; use the formula by subsets |
> | overlaps are easy to count | the method is useful only when intersections have a simple size |
> | "at least one" | "exactly one" needs `singles - 2 * pairs + 3 * triples` |
> | sets are fixed | if the order of choosing matters, you may be counting sequences, not sets |

**Exactly one.** For three sets, the count of members in exactly one set is `(|A|+|B|+|C|) - 2(pairs) + 3(triple)`. In the robot's building that is `31 - 20 + 3 = 14`, the sum `8 + 4 + 2` of the single regions.

**Complement thinking.** "Strings with at least one `a` and at least one `b`" is total minus "no `a`" minus "no `b`" plus "neither". With letters `a, b, c` and length `4`: `81 - 16 - 16 + 1 = 50`.

### Mistakes and misconceptions

> [!watch] Adding without subtracting
> Up to 30 there are 15 multiples of 2, 10 of 3 and 6 of 5. Together that is 31, more numbers than there are. The number 6 was counted under 2 and under 3. Subtract the overlaps.

> [!watch] Using a*b instead of lcm
> For `a = 4, b = 6`, the multiples of both are multiples of `12`, not of `24`. Up to 24 there are two, not one.

> [!watch] Stopping after the pairs
> `31 - 5 - 3 - 2 = 21`, but 22 numbers are divisible by 2, 3 or 5. The number 30 was added three times and removed three times, so it is missing. Add the common multiples of all three again.

> [!watch] Overflow in lcm
> Three numbers near `10^9` have `lcm` near `10^27`. Cap it above `N`, or check before multiplying.

> [!watch] Confusing "at least one" with "none"
> "Divisible by none" is `N` minus the union. For 30 it is `8`, not `22`.

> [!watch] Forgetting equal divisors
> With `a = b = c = 2`, all overlaps are the same set. The formula still works and gives `N / 2`.

> [!watch] Subtracting those in exactly two sets
> The formula subtracts everybody in **at least** two sets: 5, 3 and 2 numbers. If you first take 30 out of each, because it is "in all three", you subtract 4, 2 and 1 and then add 1: 25 instead of 22. Pair overlaps contain the triple overlap.

### Check yourself

**1. Predict.** How many of `1..100` are divisible by 2 or 5?

<details class="answer">
<summary>Two sets</summary>

`50 + 20 - 10 = 60`.

</details>

**2. True or false.** `|A ∪ B| <= |A| + |B|`.

<details class="answer">
<summary>What is subtracted?</summary>

True. The right side counts the common elements twice, the left side once.

</details>

**3. Find the bug.** A program adds the triple with a minus sign.

<details class="answer">
<summary>Count element 30</summary>

It is added three times, removed three times, removed once: `-1`. The sign must be plus.

</details>

**4. What changes if...** you want numbers divisible by exactly two of the three?

<details class="answer">
<summary>Count each element in pairs</summary>

`pairs - 3 * triple`: `10 - 3 = 7`, the regions `4 + 2 + 1`.

</details>

**5. Compute by hand.** Numbers in `1..60` not divisible by 2, 3 or 5.

<details class="answer">
<summary>Complement</summary>

`60 - (30 + 20 + 12 - 10 - 6 - 4 + 2) = 60 - 44 = 16`.

</details>

**6. Explain it back.** Why add the triple overlap back?

<details class="answer">
<summary>Follow one element</summary>

It was counted three times then removed three times, so it needs one more addition.

</details>

### Worked example: a range instead of a prefix

How many floors from `L` to `R` does the robot visit? Count up to `R` and subtract the count up to `L - 1`. For `L = 10, R = 30` with `2, 3, 5`: the count to `30` is `22`, to `9` it is `7` (the floors `2, 3, 4, 5, 6, 8, 9`), so the answer is `15`. This difference trick works for any counting function of the form "how many up to `x`".

### Worked example: the k-th visited floor

Which floor is the 1000th one visited? The count up to `x` never decreases, so binary search on `x`. The smallest `x` with `atLeastOne(x) >= 1000` is the answer. The number visited per block of 30 is `22`. So 45 blocks give `990` floors up to `1350`, and the next ten visited offsets are `2, 3, 4, 5, 6, 8, 9, 10, 12, 14`. The 1000th floor is `1364`.

The block idea is called **periodicity**: divisibility by `2, 3, 5` repeats every `lcm = 30`. When the range is huge and the period is small, count one period and multiply.

### Worked example: the totient again

For `n = 30`, the numbers up to `30` that share no factor with `30` are those divisible by none of `2, 3, 5`: `30 - 22 = 8`. That is `phi(30) = 30 x (1/2) x (2/3) x (4/5) = 8`. Multiplying out the product of `(1 - 1/p)` gives exactly the alternating sum of this section. Number theory's product formula is inclusion–exclusion in a compact form.

### Three conditions on strings

Strings of length `5` over `a, b, c` that use all three letters. Bad events: a letter is missing. One letter missing leaves `2^5 = 32` strings, for each of `3` letters. Two missing leaves `1` string, for each of `3` pairs. All missing leaves none. So bad strings number `96 - 3 = 93`, and the answer is `243 - 93 = 150`.

Notice the shape: the bad events are easy to intersect, because "no `a` and no `b`" is a smaller alphabet. Look for conditions whose intersections shrink the problem.

### When two sets are enough

A quick test tells you whether the method applies. Ask: can I count "has property A", "has property B", and "has both"? If each is a simple formula, combine them. If "both" is as hard as the original question, choose different properties, often the negations.

### Change one thing

Replace "divisible by 5" with "divisible by 6". Predict the size of the union up to 30. Now the set for 6 sits inside both others, so nothing changes: `15 + 10 - 5 = 20`. The formula still agrees, since the extra terms cancel.

### Variants and extensions

- **Any number of sets** is in the next section.
- **Surjections** onto a set count by excluding missed targets.
- **No item in its own place.** Let set `i` be "item `i` stays". Counting outside all sets gives the derangements ([[CMB-02.05]]).
- **Upper limits** in stars and bars are excluded the same way.

### What to practise next

- Verify the three-set formula for `2, 3, 7` up to 42 by hand.
- Prove the two-set rule from the sum rule.
- Continue with the general case.

### Quick recap

- Add singles, subtract pairs, add triples.
- Intersections of multiples use `lcm`.
- "None" is total minus union.
- Each element is counted once.
