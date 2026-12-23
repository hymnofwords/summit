---
id: NT-02.05
title: "gcd of arrays and of differences"
level: L3
hard: false
prereqs: [NT-01.04, NT-02.02]
cues: ["gcd of an array", "gcd of differences", "largest modulus with equal remainders", "all numbers leave the same remainder", "gcd of consecutive differences", "gcd(a, b) = gcd(a, b - a)", "gcd with zero", "prefix gcd changes at most log times", "subarrays with gcd above 1", "gcd of a range with a sparse table", "equal remainders modulo m", "make all elements equal by adding m", "gcd and absolute value", "std::gcd versus __gcd with negatives", "lcm overflow"]
---

> [!story] The surveyor's tape
> Zainab is a surveyor. A road has four lamp posts, standing at 17, 35, 53 and 89 metres from the start. She has a measuring tape marked every `m` metres, and she wants to lay it down from the first post so that **every post sits exactly on a mark**. A short tape, say one metre long, always works. She asks: "What is the **longest** tape that works?" She does not try tapes one by one. She looks at the gaps between the posts, and finds the longest length that fits into all of them a whole number of times.

The longest tape that hits every post is the greatest common divisor of the gaps. This one idea solves a whole family of problems: when do numbers leave the same remainder, how do you take the gcd of a long array, and how do you count the subarrays whose gcd is above 1? The tools are two facts about gcd and one small trick about how a running gcd can change.

### The picture: lamp posts and a measuring tape

> [!picture] A tape that must hit every post
> The posts are numbers on a line. A tape of length `m` laid from the first post has marks at `a₀`, `a₀ + m`, `a₀ + 2m`, and so on. A post sits on a mark when its distance from the first post is a multiple of `m`. All posts sit on marks exactly when every gap is a multiple of `m`. The longest such `m` divides all the gaps, and the largest number that divides all of them is their gcd.
>
> | On the road | In a program |
> |---|---|
> | the lamp posts | the numbers `a₀, a₁, ...` |
> | the distance from the first post | `a_i - a₀` |
> | a tape of length `m` | a candidate modulus `m` |
> | a post on a mark | `a_i ≡ a₀ (mod m)` |
> | every post on a mark | all numbers leave the same remainder modulo `m` |
> | the longest tape that works | the largest `m`, which is the gcd of the differences |
> | a road with a single post | no gap at all: every `m` works |

![Four lamp posts at 17, 35, 53 and 89 on a number line with tick marks every 18 units starting at 17. Every post sits on a tick. The gaps are 18, 18 and 36, and their gcd is 18.](img/posts.svg)

For the four posts the gaps are 18, 18 and 36, and the gcd is 18. Here is the same computation as a table, with the check that every post leaves the same remainder.

{{trace: NT-02/gcd.trace.md}}

The differences from the first post are 18, 36 and 72, and their gcd is 18. Every post leaves remainder 17 when divided by 18, so all four sit on a mark of the 18-metre tape.

### The idea in plain words

**Two facts about gcd.** They carry the whole article.

1. `gcd(a, b) = gcd(a, b - a)`. A number divides both `a` and `b` exactly when it divides `a` and `b - a`. So the pair `(a, b)` and the pair `(a, b - a)` have the same set of common divisors, and so the same greatest one. This is the step behind Euclid's algorithm.
2. `gcd(0, x) = x`. Every number divides 0, so the common divisors of 0 and `x` are the divisors of `x`, and the greatest is `|x|`. This makes 0 the right starting value for a running gcd.

**The gcd of an array.** Start with `g = 0`, and for each element set `g = gcd(g, a_i)`. The gcd is associative and commutative, so the order does not matter. The running value only ever gets smaller (or stays the same): it divides the previous one.

**The gcd of differences.** Two numbers leave the same remainder modulo `m` exactly when `m` divides their difference. All numbers `a_i` leave the same remainder as `a₀` exactly when `m` divides every `a_i - a₀`, that is, when `m` divides the gcd of those differences. The largest such `m` is the gcd itself.

**The case of all numbers equal.** Then every difference is 0, the gcd of zeros is 0, and **every** `m` works: there is no largest one. A program that must print an answer decides what to do: here we print 0 to mean "no limit".

**Neighbouring differences are enough.** The differences `a_i - a_{i-1}` generate the same gcd as the differences from the first element, because `a_i - a₀` is a sum of consecutive differences, and a divisor of all consecutive differences divides every such sum. Either form works.

**A running gcd can change only a few times.** Fix a right end `r` and let `l` move left. The value `gcd(a_l, ..., a_r)` divides the value for the previous `l`. Each time it changes, it becomes a proper divisor, so it is at most half of the old value. Starting below `10⁹`, it can change at most about 30 times. This is what makes "count subarrays by gcd" fast.

### A tiny example by hand

Four numbers: 17, 35, 53, 89. Differences from the first: 18, 36, 72. `gcd(18, 36) = 18`, `gcd(18, 72) = 18`. So the answer is 18, and the remainders modulo 18 are all 17.

A harder case with negative numbers: `-1, 5, 11`. The differences from the first are 6 and 12, so the gcd is 6. Remainders modulo 6, with the floor remainder (always from 0 to 5), are `5, 5, 5`. In C++ the plain `%` gives `-1, 5, 5` for the same numbers. The remainders differ in sign but the **differences** do not care about signs, and that is why the gcd of differences is the safe route.

Now the subarray story. For the array `12 18 6 5 10`, list for every right end the distinct gcds and how many left ends give each.

{{trace: NT-02/groups.trace.md}}

At `r = 2` (value 6), the left ends 0, 1 and 2 all give gcd 6, so they merge into one group of three. At `r = 3` (value 5), everything collapses to 1 except the single element 5. The groups are never more than a few, however long the array.

### The precise version

Euclid's algorithm, the safe least common multiple, the gcd of an array and the gcd of differences.

{{code: NT-02/snippets.cpp region=gcd-lcm}}

{{code: NT-02/snippets.cpp region=gcd-array}}

`gcdOf` loops until the second number is 0. The least common multiple divides before it multiplies, `a / gcd * b`, so the intermediate value is the answer itself and not the product `a * b`. In `gcdOfDifferences` the sign of the difference is dropped with `llabs`, and the starting value 0 makes the result 0 when all differences are 0.

Now the problem programs. The first is the gcd of differences, which needs only the fold.

{{code: NT-02/samemod.teach.cpp region=solve}}

The second counts subarrays with gcd above 1. It keeps the groups of the trace above: for each new element it takes the gcd of every group with the new value, merges neighbours that became equal, and adds the new single element.

{{code: NT-02/gcdsub.teach.cpp region=solve}}

Notice the order. The groups are kept with the oldest left end first, and each gcd divides the next one. After taking the gcd with the new value this chain is kept, so equal values are neighbours, and one pass merges them.

### Why it works

**In one breath.** Equal remainders mean the difference is a multiple of `m`; the gcd of the differences is the biggest such `m`; and a running gcd drops by a factor of at least two each time it changes.

**The full argument.** We prove three things.

*Claim 1: all `a_i` leave the same remainder modulo `m` if and only if `m` divides `a_i - a₀` for every `i`.* If `a_i = q_i m + r` and `a₀ = q₀ m + r` with the same `r`, then `a_i - a₀ = (q_i - q₀) m`. In the other direction, if `m` divides `a_i - a₀`, write `a_i - a₀ = k m`. Then `a_i` and `a₀` differ by a multiple of `m`, so they leave the same remainder, whichever convention for negatives is used.

*Claim 2: the set of `m` that divide every difference is the set of divisors of their gcd.* A number divides every `d_i` exactly when it divides their gcd: one way, a common divisor of all `d_i` divides the gcd by the definition of greatest common divisor in the form "every common divisor divides the gcd"; the other way, a divisor of the gcd divides each `d_i` because the gcd does. So the largest `m` is `g = gcd(d₁, d₂, ...)`, as long as `g > 0`. If every `d_i = 0`, every `m` works.

*Claim 3: for a fixed `r`, the value `g(l) = gcd(a_l..a_r)` takes at most `log₂(a_r) + 1` different values as `l` goes from `r` down to 0.* We have `g(l - 1) = gcd(g(l), a_{l-1})`, so `g(l - 1)` divides `g(l)`. If it differs, it is a proper divisor, so it is at most `g(l) / 2`. Starting at most `a_r`, after `k` changes the value is at most `a_r / 2^k`, and it is at least 1, so `k ≤ log₂ a_r`.

*The group merging is right.* The groups at step `r` are the distinct values of `g(l)` over `l ≤ r`, and the number of left ends for each. Going from `r - 1` to `r`, every old left end `l` gets the new value `gcd(old, a_r)`, and a new left end `l = r` gets `a_r`. Equal values are neighbours, because the values form a divisibility chain, so one sweep merges them.

**Check on the tiny example.** For `12 18 6 5 10`: at `r = 3` the old groups were `6 × 3`. With the new value 5, `gcd(6, 5) = 1` for all three left ends, and the new element makes the group `5 × 1`. The groups are `1 × 3, 5 × 1`. Only the single element 5 has gcd above 1, so one subarray ends at `r = 3`, as in the table.

### What it costs

The gcd of a number pair takes `O(log min(a, b))` steps. The fold over `n` numbers takes `O(n + log max)` steps in total, not `O(n log max)`, because every step that changes the running gcd shrinks it: the total of all the Euclid steps telescopes.

The group method for `gcdsub` takes `O(n log V)` group operations (each right end touches at most about 30 groups), each with one gcd of cost about `log V`, so `O(n log² V)` in the worst case, and much less in practice. For `n = 2 · 10⁵` and `V = 10⁹` that is a few tens of millions of operations.

### Example problem E1: the longest tape

> **Problem.** You are given `n` integers `a_i` (possibly negative). Print the largest integer `m ≥ 1` such that all the numbers leave the same remainder when divided by `m`, or `0` if the numbers are all equal (then every `m` works).
>
> Limits: `1 <= n <= 2 · 10^5`, `-10^9 <= a_i <= 10^9`.
>
> Sample input: `4` and `17 35 53 89`. Sample output: `18`.

**Plan.**
1. **Fold.** Start with `g = 0`. For each later element take `gcd(g, a_i - a_0)`.
2. **Types.** The difference can be as large as `2 · 10⁹`, which is only a little below the `int` limit of about `2.147 · 10⁹`. Read and store everything as `long long` so that no limit change can bite.
3. **Sign.** `std::gcd` works on absolute values, so negative differences are fine. If you write your own gcd, take absolute values first.
4. **Output.** The fold result is the answer. It is 0 exactly when all numbers are equal.

{{code: NT-02/samemod.teach.cpp region=solve}}

The program was compared with a brute-force program that takes the first non-zero difference `d`, lists every divisor of `d`, and tests each one against all the numbers using a floor remainder. The 1,000 random inputs have 1 to 7 numbers. In a quarter of them the numbers are `base + m · k` for a hidden `m` up to 12, in another quarter they are random between -20 and 20, in a quarter they are all equal, and in the last quarter they are near `10⁹` with a gap that is a multiple of `m`. The hand-made inputs include a single number (answer 0), two equal numbers (0), the pair 3 and 10 (7), the triple `-1 5 11` (6), the sample `17 35 53 89` (18), the extremes `-10⁹, 10⁹, 0` (10⁹), the pair 0 and 1 (1) and the triple `6 -6 18` (12).

**Cost.** `O(n + log max)`.

**Contest version.** Fold the gcd of **neighbouring** differences. It gives the same value, as argued above, and it reads the array in one pass with no stored first element.

{{code: NT-02/samemod.contest.cpp region=snippet}}

### Example problem E2: subarrays whose gcd is above 1

> **Problem.** You are given `n` integers `a_i` with `1 <= a_i <= 10^9`. Count the contiguous subarrays whose gcd is greater than 1.
>
> Limits: `1 <= n <= 2 · 10^5`.
>
> Sample input: `5` and `12 18 6 5 10`. Sample output: `9`.

The nine subarrays are the five single elements (each is above 1, even the lone 5) and the four stretches `[12, 18]`, `[18, 6]`, `[12, 18, 6]` and `[5, 10]`. That is `5 + 4 = 9`.

**Plan.**
1. **Groups.** A list of pairs `(gcd, count of left ends)` for the current right end.
2. **Update.** Replace each gcd by its gcd with the new element, merge equal neighbours, append the new single element.
3. **Add.** Add up the counts of the groups whose gcd is above 1.

{{code: NT-02/gcdsub.teach.cpp region=solve}}

The answer can reach `n(n + 1)/2`, about `2 · 10¹⁰`, so the total is a `long long`.

The program was compared with a brute-force program that extends every left end and takes the gcd step by step. The 1,000 random inputs have 1 to 12 numbers. A third have values from 1 to 12, a third are mostly even numbers with a few 1s, and a third are random up to `10⁹` with many copies of `2²⁹`. The hand-made inputs include one element equal to 1, one element equal to 2, three ones, three sixes, the sample, `2 3 4 9`, the row `10⁹ 10⁹ 1 10⁹` and `7 14 21 28 35 1`.

**Cost.** `O(n log² V)` in the worst case.

**Contest version.** Build a sparse table of gcds. For each left end, the gcd of `a[l..r]` only decreases as `r` grows, so a binary search finds the first `r` where it becomes 1. All shorter right ends keep the gcd above 1, and the count for that left end is `r - l`.

{{code: NT-02/gcdsub.contest.cpp region=snippet}}

The query `gcdOf(l, r)` uses two overlapping blocks of length `2^k`. That is correct for gcd, as it is for the minimum, because gcd of a number with itself is the number: overlap does no harm.

### Where the picture breaks

- **Tapes have positive lengths.** The picture asks for the longest tape and assumes the posts are spread out. If all posts stand at the same place, any tape works, and "the longest" has no meaning. The program must return something special, such as 0.
- **Posts do not have signs.** A lamp post is at a position on a road, with distances in one direction. In a program the numbers can be negative, and the differences can be negative. The gcd uses absolute values, but the remainder convention matters if you test the answer.
- **A tape is tried on the whole road at once.** The subarray problem asks the same question for every stretch of posts. The picture does not show how the answer changes as the stretch grows: it can only shrink to a divisor.
- **The picture shows one pair of marks.** The gcd of many numbers needs the whole list, and the running value after each step is one more thing to keep track of.

### Mistakes and misconceptions

> [!watch] Starting the running gcd at 1
> With `g = 1` the result is always 1. Start at 0: `gcd(0, x) = x`, so the first element becomes the running value.

> [!watch] Subtracting in `int`
> The difference `a_i - a₀` can be `2 · 10⁹`, only a little under the 32-bit limit, and a slightly larger bound overflows it. Signed overflow is undefined behaviour. Read the numbers as `long long` and keep the differences in that type.

> [!watch] Negative gcd from `__gcd`
> The old GCC function `__gcd` can return a negative number when an argument is negative. `std::gcd` from `<numeric>` returns the absolute value. When in doubt, take `llabs` of the differences first, as in the contest code.

> [!watch] Forgetting the all-equal case
> If all numbers are equal, every difference is 0 and the fold returns 0. A program that prints 0 here is right; a program that then divides by `g` or uses it as a modulus crashes. Handle the zero before using the result.

> [!watch] Plain `%` on negative numbers when checking
> To verify the answer you compute `a_i % m`. In C++ the result of a negative `a_i` is negative, so `-1 % 6 = -1` while `5 % 6 = 5`. The two numbers are in the same class, but the plain remainders differ. Compare `(a_i - a₀) % m == 0` instead, or add `m` and take the remainder again.

> [!watch] Letting the lcm overflow
> `a * b / gcd` can overflow before the division, even when the final value fits. Divide first: `a / gcd * b`. For an array lcm, keep the running value and stop (or cap) when it passes the bound.

> [!watch] Rebuilding the whole gcd for every window
> Taking the gcd of `a[l..r]` by a loop costs `O(r - l)` per window, so a count over all subarrays is `O(n³)`. The groups, or the sparse table with binary search, are what bring it to `O(n log² V)`.

### Check yourself

**1. Predict.**
What is `gcd(0, 12)`, and what is `gcd(0, 0)`?

<details class="answer">
<summary>Show answer</summary>

`gcd(0, 12) = 12`, since every number divides 0 and the greatest divisor of 12 is 12. `gcd(0, 0) = 0` by convention: there is no greatest common divisor in the usual sense, and 0 is the value that keeps the fold working.

</details>

**2. Find the bug.**
A program computes the answer for E1 by taking `gcd(a_i, a_j)` over all pairs of elements. What does it print for `17 35 53 89`?

<details class="answer">
<summary>Show answer</summary>

It prints 1. The gcd of 17 and 35 is 1, and every other pair gives 1 as well, because 17 is prime. But the answer is 18. The problem is about the gcd of the **differences**, not of the numbers.

</details>

**3. Another bug.**
A program folds `__gcd(g, a[i] - a[0])` from the old GCC library, with negative differences. What can go wrong, and what is the fix?

<details class="answer">
<summary>Show answer</summary>

Some versions of `__gcd` return a negative value when an argument is negative, so the program can print a negative modulus, for example `-6` for the numbers `-1 5 11`. The fix is to take the absolute value of each difference first (`llabs`) or to use `std::gcd` from `<numeric>`, which always returns a non-negative result.

</details>

**4. Count by hand.**
How many subarrays of `4 6 9` have a gcd above 1?

<details class="answer">
<summary>Show answer</summary>

The single elements 4, 6 and 9 all count (3). `[4, 6]` has gcd 2 (counts), `[6, 9]` has gcd 3 (counts), and `[4, 6, 9]` has gcd 1 (does not). The total is 5.

</details>

**5. Groups.**
For the array `8 12 6`, what are the groups at `r = 2`?

<details class="answer">
<summary>Show answer</summary>

At `r = 0` there is `(8, 1)`. At `r = 1` the gcds are `gcd(8, 12) = 4` and the new `12`, so `(4, 1), (12, 1)`. At `r = 2`, `gcd(4, 6) = 2` and `gcd(12, 6) = 6`, and the new `6`. The groups are `(2, 1), (6, 2)`, because the last two left ends both give 6. All three subarrays ending at `r = 2` have gcd above 1.

</details>

**6. How many groups?**
Why can there be at most about 30 groups when the numbers are below `10⁹`?

<details class="answer">
<summary>Show answer</summary>

The gcds for the left ends form a chain in which each value divides the one before it. Every step down the chain at least halves the value, and the values stay at least 1. Starting from at most `10⁹ < 2³⁰`, there are at most 30 halvings, so at most 31 distinct values.

</details>

### Variants and extensions

- **Counting subarrays with a given gcd.** Use the same groups and add the counts of the group whose value equals the target.
- **The gcd of a range query.** A sparse table answers `gcd(l, r)` in `O(1)` after `O(n log n)` building, and a segment tree allows updates ([[DS-12]] covers the stack and deque side; range trees come later).
- **Make all numbers equal.** To make every number equal by adding or subtracting the same step `m` several times to each, `m` must divide all differences: the answer is built from the same gcd.
- **The lcm of an array.** On positive inputs, every new lcm is a multiple of the previous one. Stop before the product would pass the limit. If zeros are allowed, look for one first. A later zero makes the final lcm zero even if an earlier prefix would exceed the limit.
- **Binary gcd.** For a big batch of pairs, the binary method with shifts and `__builtin_ctz` can be faster than the division loop.
- **gcd of two huge numbers.** If the numbers do not fit in 64 bits, Euclid's algorithm still works with a big-integer type; the loop is the same.

### What to practise next

- **Drill 1:** write the array gcd and test it on 200 random arrays against a pairwise brute force.
- **Drill 2:** for the groups method, print the largest number of groups seen over 10,000 random arrays of values up to `10⁹`.
- **Drill 3:** change E2 to count the subarrays whose gcd is exactly 1, and check that the two counts add up to `n(n + 1)/2`.

### Quick recap

- `gcd(a, b) = gcd(a, b - a)` and `gcd(0, x) = x`; start a running gcd at 0.
- All numbers leave the same remainder modulo `m` exactly when `m` divides every difference; the largest such `m` is the gcd of the differences.
- All differences zero means every `m` works: report it as a special case.
- Use `long long` for differences, `std::gcd` or `llabs` for sign, and `a / gcd * b` for lcm.
- There are few **distinct** running gcds. Once positive, each strict drop at least halves the value because the new gcd is a proper divisor of the old one. A group itself can be arbitrarily long. A million copies of 6 produce one group.
- Counting subarrays by gcd: keep `(gcd, count)` groups, or use a sparse table with binary search.
