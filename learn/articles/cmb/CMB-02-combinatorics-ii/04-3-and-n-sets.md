---
id: CMB-02.04
title: "Inclusion–exclusion with n sets"
level: L4
hard: false
prereqs: [CMB-02.03]
cues: ["divisible by none", "n up to 20 conditions", "iterate over subsets", "bitmask inclusion exclusion", "count surjections", "at least one of many", "upper bounds in stars and bars", "coprime count in a range"]
---

> [!story] The fussy ticket machine
> A ticket machine refuses every ticket number divisible by 2, 3, 5 or 7. Out of tickets 1 to 100, how many does it accept? There are four rules, so four circles that no one can draw.
>
> The answer is 22, found from 16 small divisions, one for every way of choosing some of the four rules. With 20 rules there are about a million choices. A computer does that in a blink, while ten billion tickets would take far longer.

Three sets needed seven terms. For `n` sets there are `2^n - 1` terms, one for each non-empty group of sets. The pattern stays the same, and a loop over bitmasks writes it in a few lines.

### The picture: a committee of objections

> [!picture] Every group of objectors gets a vote
> Each rule is an objector. For every group of objectors, ask how many tickets all of them refuse at once. Groups of even size add their number back, groups of odd size take it away, and the empty group starts with all the tickets.
>
> | At the meeting | In the program |
> |---|---|
> | one objector | one condition, one bit |
> | a group of objectors | a bitmask |
> | tickets all in the group refuse | size of the intersection |
> | group size parity | the sign of the term |
> | the empty group | the total `N` |

![The subsets of three conditions arranged by size, with alternating signs.](img/subsets.svg)

### The idea in plain words

**Sum over every subset of conditions.** For each subset, count the objects that break all of the chosen conditions (it does not matter what else they break). Add it with sign `+` for an even number of chosen conditions and `-` for an odd number. The result counts the objects that break none.

The count of "at least one" is the total minus that.

### A tiny example by hand

> [!pause] Before the table: predict
> Which of the 16 subsets gives the biggest single term? Will the running total ever dip below zero?

{{trace: CMB-02/nsets.trace.md}}

The running total goes negative in the middle. That is normal, because partial sums are not counts of anything. Only the final number, 22, has a meaning.

### The precise version

For sets `A1, ..., An` inside a universe `U`:

`|objects in none| = sum over subsets S of (-1)^|S| * |intersection of Ai for i in S|`.

The empty intersection is `U`.

**For divisors.** The intersection of "multiple of `d_i`" over `S` is the multiples of `L = lcm` of the `d_i` in `S`, so its size is `floor(N / L)`.

{{code: CMB-02/nsets.teach.cpp region=solve}}

Rules to remember:

1. **The loop runs** `2^k` **times,** so `k` up to about 20 to 25.
2. **Cap the** `lcm` as soon as it passes `N`; larger values count nothing and may overflow.
3. `popcount` **parity gives the sign.**
4. **Skip duplicate or redundant conditions** if it helps: a multiple of another condition adds nothing.

### Why it works

**In one breath.** An object breaking `m` conditions is counted once for each subset of those `m`, with alternating signs, and these cancel unless `m = 0`.

**Proof.** Take an object lying in exactly `m` of the sets. It appears in the term for `S` exactly when `S` is a subset of those `m`. Its total weight is `sum over j of C(m, j) (-1)^j`, which by the binomial theorem is `(1 - 1)^m`. That is `0` when `m >= 1` and `1` when `m = 0`. So the sum counts exactly the objects in none.

**Check on the tiny example.** Ticket 30 breaks 2, 3 and 5, so `m = 3`, and its weight is `1 - 3 + 3 - 1 = 0`. Ticket 11 breaks nothing and counts once. ✓

### What it costs

The straightforward loop is `O(2^k * k)`. A recursion that carries the current `lcm` down is `O(2^k)`, and it cuts a whole branch once the `lcm` passes `N`, which is a large saving when the divisors are big.

### Example problem E1: the ticket machine

> **Problem.** Count the numbers in `1..N` divisible by none of `d1 ... dk`.
>
> Limits: `0 ≤ N ≤ 10^18`, `1 ≤ k ≤ 20`, `1 ≤ di ≤ 10^9`.
>
> Example: `100`, divisors `2 3 5 7` gives `22`.

**Plan.** Loop over subsets or recurse, capping the `lcm` at `N`.

**Testing.** The program was compared with a direct test of every number, including repeated and large divisors.

**Contest version,** as a pruned recursion:

{{code: CMB-02/nsets.contest.cpp region=snippet}}

**Why pruning is safe.** If `lcm` passes `N` then every larger subset also passes `N`, and all those terms are zero.

### Other places the same sum appears

**Surjections.** Ways to give `n` different gifts to `k` children so that each gets one: the conditions are "child `j` gets nothing". The count is `sum over j of (-1)^j C(k, j) (k - j)^n`. For `n = 4, k = 3`: `81 - 48 + 3 = 36`. The terms depend only on how many conditions are chosen, so no bitmask is needed.

**Upper limits in stars and bars.** Count solutions of `x1 + ... + xk = n` with `0 <= xi <= u`. The condition "`xi` too big" means `xi >= u + 1`; subtract `u + 1` from each chosen variable. The count is `sum over j of (-1)^j C(k, j) C(n - j(u+1) + k - 1, k - 1)`, stopping when the top drops below zero. For dice: three dice summing to 10, with faces `1..6`, gives `n = 7`, `u = 5`: `C(9, 2) - 3 C(3, 2) = 36 - 9 = 27`.

**Coprime to** `n` **in** `1..m`**.** The conditions are "divisible by `p`" for each prime `p` of `n`. A number below `10^12` has at most 11 distinct primes, so the sum is tiny.

### Worked example: shares with an upper limit

Ten sweets go to three children, and none may get more than 4. Without the limit there are `C(12, 2) = 66` ways. The bad conditions are "child `i` gets at least 5". For one bad child, give it 5 at once and share out the other 5 freely: `C(7, 2) = 21`. For two bad children all ten are gone: 1 way. Three are impossible.

`66 - 3 · 21 + 3 · 1 = 6`. ✓

A second way confirms it. Turn the question round: how much does each child stay **below** 4? Together `12 - 10 = 2`, shared freely among three: `C(4, 2) = 6`. When the limits are nearly used up, this complement is much shorter.

With different limits, loop over all subsets. With equal limits all subsets of the same size give the same number, and one sum with binomials is enough. That turns `2^k` terms into `k`.

### Worked example: couples who need a break

Three couples sit in a row of six chairs. In how many ways can they sit so that no couple sits together? The conditions are "couple `i` sits together". Glue `j` couples: there are then `6 - j` things to arrange, and each glued couple can sit in two orders.

`6! - 3 · 2 · 5! + 3 · 4 · 4! - 8 · 3! = 720 - 720 + 288 - 48 = 240`.

So exactly one third of all seatings. **Gluing** is the standard way to count objects with "these two are neighbours". Notice that the second term alone is as large as the first. If you stop there, you get 0. Inclusion–exclusion sums with alternating signs can swing widely, and only the full sum is right. In `double` this can lose all digits. Use whole numbers or a modulus.

### Where the picture breaks

> [!picture] Where the committee stops helping
> A sum over every group grows quickly.
>
> | The picture says | What to remember |
> |---|---|
> | every group is visited | `2^k` is hopeless for `k = 60`; look for symmetry |
> | intersections are easy | if an intersection is itself hard to count, the method does not help |
> | signs alternate by size | "exactly `t`" conditions needs extra binomial factors |
> | the order of objectors does not matter | if it does, you are counting something else |

### Mistakes and misconceptions

> [!watch] Using product instead of lcm
> With `4` and `6`, the joint multiples are of `12`. The product `24` undercounts overlaps.

> [!watch] Overflow in the lcm
> The product of the first 16 primes is already above 3 · 10^19. In 64 bits it wraps round, perhaps to a small number, and false terms appear. Test `step > N / l` before multiplying. If it is true, no multiple up to `N` exists.

> [!watch] Leaving out the empty choice
> For 2, 3, 5 up to 30 you get -22 instead of 8. Without the empty set the sum is minus the number of those that break some rule. Start with `N`, or begin the loop at mask 0.

> [!watch] Using 1 << k with k = 31
> The shift overflows a signed int. Use `1LL << k`, though such a `k` is too slow anyway.

> [!watch] Stopping the surjection sum early
> All `j` from `0` to `k` are needed; dropping the last ones gives the wrong count when `n` is small.

> [!watch] A negative number on top
> For 5 sweets, 2 children and at most 3 each, the term with two exceeded limits asks for `5 − 8 = −3` sweets. `C(−2, 1)` read from the table lies in front of the array. A negative rest means 0 ways: end the loop.

> [!watch] Walking through all subsets of forty rules
> `2^40` subsets are 10^12, too many. But most of them have an lcm above `N` and contribute 0. Go through them with a recursive search that stops as soon as the lcm is too large. For `N = 10^9` and different primes few subsets survive.

### Check yourself

**1. Predict.** How many terms for five rules?

<details class="answer">
<summary>Subsets of five</summary>

`2^5 = 32` including the empty one.

</details>

**2. True or false.** The partial sums of inclusion–exclusion are never negative.

<details class="answer">
<summary>Look at the table</summary>

False. In the ticket example it reached `-17`.

</details>

**3. Find the bug.** `sign = popcount(S) % 2 ? +1 : -1`.

<details class="answer">
<summary>The empty set</summary>

The signs are inverted: the empty set should be positive and a single condition negative.

</details>

**4. What changes if...** all `k` intersections of the same size are equal?

<details class="answer">
<summary>Group by size</summary>

The sum becomes `sum over j of (-1)^j C(k, j) f(j)`, only `k + 1` terms.

</details>

**5. Compute by hand.** Onto maps from 4 items to 2 boxes.

<details class="answer">
<summary>Surjections</summary>

`16 - 2 = 14`.

</details>

**6. Explain it back.** Why does an object in two sets get weight zero?

<details class="answer">
<summary>List its terms</summary>

Empty `+1`, two singles `-2`, the pair `+1`: total `0`.

</details>

### Worked example: exactly t conditions

From the singles, pairs and larger overlaps you can also count objects with exactly `t` of the properties. Let `S_j` be the sum of the sizes of all `j`-fold intersections. Then

`exactly t = sum over j >= t of (-1)^(j - t) C(j, t) S_j`.

For the ticket rules up to `100`: `S_0 = 100`, `S_1 = 50 + 33 + 20 + 14 = 117`, `S_2 = 16 + 10 + 6 + 7 + 4 + 2 = 45`, `S_3 = 3 + 2 + 1 + 0 = 6`, `S_4 = 0`. Then:

| t | formula | result |
|:---:|:---|:---:|
| 0 | 100 - 117 + 45 - 6 | 22 |
| 1 | 117 - 2 x 45 + 3 x 6 | 45 |
| 2 | 45 - 3 x 6 | 27 |
| 3 | 6 | 6 |

Check: `22 + 45 + 27 + 6 = 100`. Every ticket is counted in exactly one row.

The factor `C(j, t)` appears because an object with `j` properties is counted `C(j, t)` times inside `S_t`. The alternating sum removes those extra copies, level by level.

### How large can k be?

| `k` | subsets | feel |
|:---:|:---:|:---|
| 10 | about a thousand | instant |
| 20 | about a million | fine |
| 25 | about thirty-three million | fine if each step is cheap |
| 40 | about a trillion | too slow; split the set or find symmetry |

Above the limit, look for a way to group subsets with the same value, as in the surjection and dice formulas, where only the size of the subset matters. That reduces `2^k` terms to `k + 1`.

### Gray code order

When each term is expensive to build from scratch, visit subsets in Gray code order, so that each step adds or removes one condition. This helps when intersections can be updated cheaply, for example a running product, but not an `lcm`, which cannot be "divided out" safely. For divisors, the recursion that carries the `lcm` downwards is the better tool.

### Change one thing

Ask for numbers divisible by exactly one of the four rules. Predict the formula. Each size-`j` group contributes with weight `(-1)^(j-1) * j`: singles `+1`, pairs `-2`, triples `+3`, the quadruple `-4`.

### Variants and extensions

- **Divisors.** If the conditions are "divisible by `p`", the sign of each term is the Möbius function `μ(d)` ([[NT-05.04]]).
- **Sum over subsets DP** handles many queries over the same conditions.
- **Forbidden places.** Derangements come next ([[CMB-02.05]]). For general forbidden squares, count ways to place `k` rooks on them.
- **Exactly `t` conditions.** The sums over all `k`-subsets also give this number, with binomials as extra factors ([[CMB-04.07]]).

### What to practise next

- Code the recursion and compare with the bitmask loop.
- Derive the surjection formula for `k = 3`.
- Continue with derangements.

### Quick recap

- `2^k` subsets; sign by parity.
- Intersection of divisibility rules uses `lcm`, capped.
- Symmetry collapses the sum to `k + 1` terms.
- Objects breaking `m >= 1` rules cancel.
