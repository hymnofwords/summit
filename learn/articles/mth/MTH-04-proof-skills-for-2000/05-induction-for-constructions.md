---
id: MTH-04.05
title: "Induction for constructions"
level: L6
hard: true
prereqs: [MTH-04.04]
cues: ["print any arrangement", "it can be proven that an answer exists", "no three in arithmetic progression", "solve the smaller problem first", "doubling construction", "strengthen the hypothesis", "insert one more element", "Hamiltonian path in a tournament"]
---

> [!story] The queue with no even spacing
> Arrange the tickets 1 to $n$ in a row so that nobody stands **between** two others in that row while holding the exact average of their numbers. In symbols, no $x$ before $y$ before $z$ with $x + z = 2y$. Your program must handle $n = 10^{18}$, answering "which ticket is in place $k$?"
>
> Trying permutations dies at $n = 12$. You need a way to build a big answer out of small ones.

[[MTH-02.05]] taught induction as a proof. [[ADH-08.02]] read it as a program that grows an answer from $n$ to $n + 1$. [[ADH-10.02]] made the claim stronger so a step would go through. This lesson is about the choice that comes before all that: **which smaller problems** to recurse into, when adding one element will not do it.

### The picture: two wings of a hotel

> [!picture] Odd guests left, even guests right
> A hotel puts all odd-numbered tickets in the left wing and all even ones in the right. Each wing is arranged by the same rule, one size down. Could a left guest and a right guest have their average standing between them? Their numbers add to an odd total, so no whole ticket is their average.
>
> | In the hotel | In the construction |
> |---|---|
> | a wing | a sub-problem of half the size |
> | renumbering a wing's doors | the map $v \to 2v - 1$ or $v \to 2v$ |
> | the two wings side by side | joining the two answers |
> | a guest from each wing | the only new kind of pair |

**Where the picture breaks.** The wings must stay separate. Interleaving them would put right-wing guests between left-wing ones, and the argument about three positions would need new cases.

> [!picture] A line-up after a tournament
> A second picture is one-at-a-time growth. Players stand so that each beat the next. A newcomer walks along the line and steps in just before the first player they beat.
>
> | In the line | In the proof |
> |---|---|
> | the current line | the answer for $n - 1$ players |
> | the newcomer | player $n$ |
> | the first one they beat | the insertion point |

**Where this picture breaks.** It depends on every pair having played. With a missing match, the newcomer may fit nowhere.

### The idea in plain words

Split the elements into groups that cannot interfere. Solve each group as a smaller copy. Transform the answers so they cover the right values. Then check the only new thing: interactions **between** groups.

### A tiny example by hand

> [!pause] Predict
> The rule is: odds first, each half ordered by the same rule. What is the order for $n = 4$?
>
> <details class="answer">
> <summary>Two halves of size 2</summary>
>
> Size 2 gives `1 2`. Odds become `1 3` and evens `2 4`, so the answer is `1 3 2 4`.
>
> </details>

{{trace: MTH-04/05.trace.md}}

![A recursion tree: the order for six tickets is built from the order for three odd places and three even places.](img/05.svg)

Look at $n = 6$: `1 5 3 2 6 4`. The first three are `1 5 3`, the order for size 3 (`1 3 2`) pushed through $2v - 1$. The last three are that same order pushed through $2v$.

### The precise version

Let $P(n)$ be the order for tickets 1 to $n$. $P(1) = [1]$. For $n > 1$,

$$P(n) = \big(2 \cdot P(\lceil n/2 \rceil) - 1\big),\ \big(2 \cdot P(\lfloor n/2 \rfloor)\big).$$

In words: stretch a smaller answer onto the odd numbers, then another onto the even numbers, and put them side by side.

{{code: MTH-04/spread.hpp region=build}}

To read place $k$ only, follow the one half that contains it:

{{code: MTH-04/spread.hpp region=kth}}

### Why it works

> [!why] The bad pattern survives stretching
> If three values satisfy $x + z = 2y$, then so do $2x - 1, 2y - 1, 2z - 1$. So stretching an answer cannot create or destroy the pattern.

**Base.** One ticket has no triple.

**Step.** Assume smaller sizes work. Take positions $x, y, z$ in this order in $P(n)$. There are two cases.

- All three in one half. They come from three positions of a smaller answer through $v \to 2v - 1$ or $v \to 2v$. An equation $x + z = 2y$ holds after the map exactly when it held before. By induction it did not.
- They straddle the two halves. Then $x$ is in the odd half and $z$ is in the even half, since the odd half comes first. So $x + z$ is odd and cannot equal $2y$.

Both cases are clear of the pattern, which proves it for $n$.

**Check on $n = 4$.** In `1 3 2 4`, the triple 1, 3, 4 straddles: $1 + 4 = 5$ is odd. The triple 1, 3, 2 has $x = 1$ odd and $z = 2$ even, again odd.

> [!pause] Recap
> Which property of the maps $2v-1$ and $2v$ did the proof need?
>
> <details class="answer">
> <summary>They keep averages</summary>
>
> A linear map $v \to cv + e$ with $c \ne 0$ turns averages into averages and nothing else into averages.
>
> </details>

### What it costs

Building the whole order takes $O(n \log n)$ here, because of the appends on each level. One query walks one branch: $O(\log n)$, about 60 steps at $n = 10^{18}$. Values stay at most $n$, so 64 bits are enough. The full list for $n = 10^{18}$ could never be stored, which is why the query form matters.

### Example problem E1: the winning line

> In a tournament every pair of players met once. List all players so that each beat the next one.

**Base.** One player is a line. **Step.** Keep a line for the first $v$ players. Find the first player in it whom the newcomer beat, and insert the newcomer just before them. Everyone earlier was **not** beaten by the newcomer, so they beat the newcomer, including the one right before. Both new links are correct. If the newcomer beat nobody, they go at the end.

{{code: MTH-04/path.hpp region=insert}}

This is $O(n^2)$. The first player beaten is an extreme choice from [[MTH-04.02]]: **first** is what makes the predecessor a winner.

### Example problem E2: strengthen to succeed

> Color the vertices of a graph whose degeneracy is $d$ with $d+1$ colours.

"Colour it" is hard to induct on. Make the claim: **any** graph in which every part has a member with at most $d$ neighbours can be coloured with $d + 1$. Remove such a member, colour the rest, put it back. It sees at most $d$ colours. The claim had to include all sub-graphs, or the smaller graph would not satisfy the assumption. That is the usual shape of a strengthening.

### Choosing the step

| Step | Use when | Example |
|---|---|---|
| $n - 1 \to n$ | one element can be added without disturbing others | the winning line |
| $n - 2 \to n$ | parity matters, or elements come in pairs | pairing schedules |
| two halves $\to n$ | the groups cannot interfere | the queue above |
| four quarters | a grid of side $2^k$ | [[ADH-10.02]] |
| strengthen the claim | the smaller case needs extra information | colouring by degeneracy |

When a step fails, write down exactly what you wished you knew about the smaller answer. Add it to the claim. Then you must deliver that extra property too.

### Worked example: a skip-by-two step

> Show that $\{1, \ldots, 2k\}$ can be split into pairs whose sums are $k$ consecutive numbers, for odd $k$.

Going from $k$ to $k + 1$ changes parity, so step by two or write the pattern from small cases. For $k = 3$: pairs (1,5), (3,4), (2,6) give sums 6, 7, 8. For $k = 5$: (1,8), (3,7), (5,6), (2,10), (4,9) give 9, 10, 11, 12, 13. The odd numbers $1, 3, \ldots, k$ pair with the middle values, the even ones with the top values. The lesson: print the small answers side by side, and the rule often shows itself.

### Worked example: a round-robin by doubling

> Schedule $n = 2^k$ teams so that each pair meets once, in $n - 1$ rounds, and nobody plays twice in a round.

**Base.** Two teams, one round. **Step.** Split the teams into halves A and B of equal size. First, run the schedule for each half **at the same time**. That takes $n/2 - 1$ rounds and covers every pair inside a half. Then add $n/2$ rounds across: in round $r$, team $i$ of A meets team $(i + r) \bmod (n/2)$ of B.

Each cross pair appears in exactly one round, because $r$ is fixed by the two numbers. The total is $(n/2 - 1) + n/2 = n - 1$.

The claim carried two promises: all pairs meet **and** the number of rounds is $n-1$. Without the second promise the two halves could not be run side by side. That is strengthening again. When $n$ is not a power of two, this split produces odd halves, and you need another construction.

### Worked example: neighbours that differ in one bit

List all words of $n$ bits so that neighbours differ in exactly one bit.

**Base.** For $n = 1$: `0, 1`.

**Step.** Take a good list for $n - 1$. Write it once with a leading 0. Then write it once more **backwards**, with a leading 1.

For $n = 2$: `00, 01, 11, 10`. For $n = 3$: `000, 001, 011, 010, 110, 111, 101, 100`.

**Why it works.** Inside each half the claim holds by assumption, and the leading bit does not change. At the seam the last word of the first half meets its own copy, and only the leading bit differs. That is why the second half must run backwards. Without reversing, `01` would be followed by `10`, and two bits change.

In addition, the first and the last word differ in one bit, so the list closes to a ring. That was not demanded, but it comes for free. The $k$-th word can even be given directly: `k XOR (k >> 1)`. For $k = 5$: `101 XOR 010 = 111`, the word at place 5 counted from 0. ✓

When you construct by doubling, ask first: **what happens at the seam?** Then choose a mirrored, shifted or renamed copy so that it fits.

### Where the picture breaks

The two-wing idea needs groups with **no** harmful interaction. If a constraint connects neighbours across the seam, you must control the elements at the ends of each sub-answer. Then the claim has to say what the first and last elements are.

### Mistakes and misconceptions

> [!watch] Splitting by parity only once
> `1 3 5 2 4 6` still holds 1, 3, 5 in progression. The halves must be arranged recursively.

> [!watch] Splitting by size instead of parity
> Small half then large half allows $x$ small and $z$ large to average to a value in between.

> [!watch] Giving the wrong half the extra element
> There are $\lceil n/2 \rceil$ odd numbers. Using $n/2$ for them produces values above $n$ or misses one.

> [!watch] Forgetting a base case
> $P(1)$ must be returned at once, or the recursion on the even half reaches size 0.

> [!watch] Building the whole list for one place
> For `n = 10^18` the list does not fit into any memory. But for one place you need only one half in each round: is the place among the odds or the evens? After about 60 rounds the answer is known. Follow only this branch.

> [!watch] Looking only at the two ends
> The newcomer lost to the first and beat the last. If you test only "in front" or "at the end", neither fits, and you think the claim is false. Go along the line to the first player whom the newcomer beats, and put them just before.

> [!watch] Using a stronger claim without carrying it on
> You assume that the smaller solution also ends with its largest number, and use it. But your new solution does not end like that, so the next step has nothing to stand on. Prove the **whole** stronger claim in the step.

### Check yourself

**1. Compute.** The order for $n = 3$?

<details class="answer">
<summary>Odds of size 2, evens of size 1</summary>

`1 3 2`: the odds 1 and 3 first, then the even 2.

</details>

**2. Predict.** Place 1 of $P(n)$, for any $n$?

<details class="answer">
<summary>Always the leftmost odd branch</summary>

It is 1. The odds always come first, and the odd half again starts with its first element.

</details>

**3. True or false.** Reversing a good order keeps it good.

<details class="answer">
<summary>The condition is symmetric</summary>

True, since $x + z = 2y$ does not change when $x$ and $z$ swap.

</details>

**4. Explain.** Why is one triple argument enough for both halves?

<details class="answer">
<summary>Same map shape</summary>

Both halves are obtained by `x` to `2x - 1` and `x` to `2x`. These maps keep averages, so a bad triple in a half would come from a bad triple in the smaller order.

</details>

**5. Find the bug.** `spread_at(n / 2, k)` used for the odd half.

<details class="answer">
<summary>Odd count rounds up</summary>

For odd $n$ the odd half has $(n+1)/2$ members.

</details>

**6. Depth.** How many calls for one query at $n = 1024$?

<details class="answer">
<summary>Halve to one</summary>

11, sizes 1024 down to 1.

</details>

**7. What changes if** the forbidden pattern is $x + z = y$?

<details class="answer">
<summary>Stretching no longer preserves it</summary>

From $x + z = y$ you get $(2x-1) + (2z-1) = 2y - 2$, which is not $2y - 1$. The step "a bad triple stays bad" fails, so you need a new argument.

</details>

### Change one thing

Ask instead for an order where no three **positions** in progression hold increasing values. The halving idea no longer separates the cases, and you would need a different split. Testing small $n$ by brute force first tells you whether such orders exist at all.

A subset version of the doubling step, the Gray code, is in [[CMB-03.04]]. Engel treats induction with many constructions from [[book:ENG:219|ENG p. 205]]. When the claim is a bound and not an object, you need [[MTH-04.06]].
