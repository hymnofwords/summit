---
id: ADH-08.06
title: "Harder greedy proofs"
level: L5
hard: false
prereqs: [ADH-08.05]
cues: ["lexicographically smallest valid arrangement", "can the rest still be finished", "minimum number of moves with a matching lower bound", "no two adjacent equal"]
---

> [!story] A garland with three colours
> You have `x` red, `y` white and `z` blue flags. Hang all of them in a row so that no two neighbours share a colour. Among all such rows, print the one that comes first in dictionary order, writing the colours as a, b, c.
>
> The obvious greedy takes the smallest colour that differs from the last one. With 1 a, 2 b and 4 c it writes `abcbc` and then stands there holding two c flags.

The greedy idea is right: fill positions from the left, and prefer small letters. What is missing is a test: **can the rest still be finished?** The hard part of such proofs is finding that test and showing it is exact.

The exchange proofs of [[ADH-06.03]] compared two finished orders. Here no swap helps. We need a certificate.

### The picture

> [!picture] A hiker who checks the way home
> A hiker always takes the leftmost path at a fork. Before stepping on it, she checks a map that says whether home can still be reached from there. If not, she takes the next path.
>
> | On the hike | In the construction |
> |---|---|
> | a fork | the next position |
> | paths, left to right | letters a, b, c |
> | the map's verdict | the feasibility test |
> | never turning back | no backtracking |
> | arriving home | a complete valid row |
>
> **Where the picture breaks:** a map is given to the hiker. You must **invent** the test and prove it never lies.

### The idea in plain words

A colour fits at most every other place. In `t` places you can put at most half of `t`, rounded up. A colour that you have just used cannot start the rest, so it gets half rounded **down**. If every colour is within its limit, the rest can be finished.

### A tiny example by hand

One a, two b and four c. At each position, try a, b, c and keep the first that passes.

{{trace: ADH-08/06.trace.md}}

At the first position, writing a or b leaves four c for six places. The first of those places follows a or b, so c may use it. But six places hold at most three equal letters without touching. So c must start.

![Seven places. Four equal letters occupy places 1, 3, 5 and 7, so a fifth cannot fit.](img/06.svg)

*The limit is the pigeonhole fact behind the whole test.*

### The precise version

Let the remaining counts be $r_a, r_b, r_c$ with $t = r_a + r_b + r_c$, and let $L$ be the letter just written. **The rest can be written exactly when** every letter $k \ne L$ has $r_k \le \lceil t/2 \rceil$ and $r_L \le \lfloor t/2 \rfloor$.

### Why it works

> [!why] Necessary
> Cut the `t` places into pairs of neighbours, plus one single place if `t` is odd. A letter takes at most one of each pair. That gives the rounded-up half. The letter `L` cannot use the first place, which gives the rounded-down half.

> [!why] Sufficient, by induction on t
> For `t = 0` there is nothing to do. Otherwise choose a letter `k ≠ L` with the largest remaining count. If `L` itself has a larger count, it is at most `⌊t/2⌋`, and the two others add to at least `⌈t/2⌉`, so `k` still exists. Write `k`.
>
> The new total is `t − 1`. The letter `k` had at most `⌈t/2⌉`, so it now has at most `⌊(t − 1)/2⌋`, as required for the last letter. Each other letter `j` needs at most `⌈(t − 1)/2⌉`. A problem arises only if `t` is even and `r_j = t/2`. Then either `j = L`, whose limit was exactly that, or `k` was chosen with `r_k ≥ r_j = t/2`, so `j` and `k` fill all `t` places and `j` has `t/2 ≤ ⌈(t − 1)/2⌉`. Either way the test still holds.

Once the test is exact, the greedy needs no argument of its own. It takes the smallest letter that keeps a completion alive, which is the definition of dictionary order.

A small surprise: if the state already passes, then after writing any other letter `k`, its own lower limit holds automatically. It matters when `L` is **given**, for example by a flag already hanging.

### What it costs

Each position tries 3 letters and each test is 3 comparisons: $O(t)$ in total. Build the string with `+=`.

### The code

{{code: ADH-08/letters.hpp region=fits}}

{{code: ADH-08/letters.hpp region=solve}}

### Example problem E1: levelling piles of coins

> **Problem.** `n` piles of coins stand in a row, with `n × share` coins in all. One move carries one coin to a neighbouring pile. What is the fewest moves that makes every pile equal?

**Lower bound.** Look at the gap after pile `i`. The piles to its left hold some total and should hold `i × share`. The difference must cross this gap, one coin per move. A move crosses only one gap. So the moves are at least the sum of those differences over all gaps.

**Achieving it.** Move coins only in the needed direction across each gap. The one worry is an empty pile asked to give. Suppose some gap still needs coins to move right. Go left along the chain of gaps feeding it: each pile there is empty and needs coins from its left. The chain cannot continue beyond the first pile. So some pile on it has coins and can move now. The same holds leftwards.

{{code: ADH-08/piles.hpp region=count}}

This is one pass, $O(n)$. The answer can reach the number of coins times `n`, so use `long long`.

For `0 0 6` the differences across the gaps are 2 and 4, so six moves. For `10 0 0 0 0` they are 8, 6, 4, 2, so twenty.

### The two shapes of proof

1. **Exact test plus greedy.** Prove the test necessary and sufficient. Then choose greedily.
2. **Lower bound plus construction.** Prove nothing can be better. Then show one method that meets the bound.

A greedy that passes random tests but has neither proof is a guess. Test it with brute force first, then look for the certificate.

### How to find the test

You rarely guess it first time. Work like this.

1. **Write brute force** that says whether a state can be completed.
2. **List the failing states** for tiny sizes, smallest first.
3. **Name what they share.** Here: one colour has too many copies for the space.
4. **Guess a formula**, and compare it with brute force on every state up to size 8.
5. **Then prove it.** A guess that survives thousands of states is worth the effort.

Step 4 catches wrong guesses at once. "No colour more than half of the rest, rounded down" fails on the state 0, 1, 1, which has the obvious completion `bc`.

### Example problem E2: two letters, no three in a row

> **Problem.** Build the first word with `A` letters a and `B` letters b that never has three equal letters together.

**The pressure point.** Each b can separate runs of a. With `B` letters b there are `B + 1` gaps, each holding at most two a. So `A ≤ 2 (B + 1)`, and likewise for `B`.

**Include the past.** If the word so far ends in a run of `j` letters a, the first gap already holds `j`. So the limit for a drops to `2 (B + 1) − j`.

**Is it exact?** A brute force over all `A, B ≤ 8` and every possible ending agrees with this two-line test. The greedy then writes `a` whenever the test still passes, else `b`. For 2 a and 5 b it prints `babbabb`. For 1 a and 5 b it prints nothing, because 5 exceeds `2 × 2`.

The shape is the same as the flags: a counting bound, adjusted for the last letter, then greedy. What changed is only the size of each gap.

### A swap proof still has its place

When there is no short test, compare your greedy with an arbitrary best answer at the **first** position where they differ. Change the best answer to agree there without making it worse. Repeat. This is the exchange method of [[GRD-02.02]], applied position by position. The hard step is the change itself: it may touch several later positions, and every one of them must stay legal.

### Worked example: a lower bound you can point at

Talks run from 1 to 4, from 2 to 5 and from 4 to 6. How few rooms suffice, if one talk may begin when another ends?

**Lower bound.** At time 3 two talks run at once. So at least 2 rooms.

**Greedy.** Go through the talks by starting time, and open a new room only if all others are occupied. The third talk finds the first room free. So 2 rooms.

**Why always equal?** Look at the moment when the greedy opens its last room, number `k`. At that moment `k − 1` talks are running, and the new one makes `k`. So this moment itself is the proof that nobody can manage with fewer. The best greedy proofs work this way. The algorithm leaves its own certificate behind.

### Where the picture breaks

The test here is three comparisons because there are only the counts and one neighbour rule. Add "no three equal within any five" and no such short test is known to work. Then you need search or dynamic programming.

### Mistakes and misconceptions

> [!watch] Always taking the smallest letter that is allowed now
> For 1 a, 2 b and 4 c this gives `abcbc`, and then two c are left that would touch. The first word that works begins with c. Before you take a letter, test whether the **rest** can still be hung.

> [!watch] Using the rounded-down half for every letter
> For 0 a, 1 b, 1 c it finds nothing, although `bc` is valid.

> [!watch] Testing only after choosing
> For 0, 0, 2 a code with no initial test writes `c` and stops. Check the start too.

> [!watch] Counting coins above the average
> For `0 0 6` only 4 coins are surplus, but 6 moves are needed. Distance counts.

> [!watch] Taking from an empty pile
> Processing `0 0 6` left to right in one sweep asks pile 2 to give before it has anything.

> [!watch] Trusting an example
> For the coins 1, 3 and 4, "take the largest" is right for the amounts 1 to 5. For 6 it gives `4 + 1 + 1`, three coins, but `3 + 3` needs only two. Three passed samples would not have shown it. Look for a proof, or compare with brute force on all small inputs.

> [!watch] Proving only one half
> "At least 6 moves are needed" is one half. If 6 cannot be reached, the answer is larger, and printing 6 is wrong. Give a way that uses exactly 6 as well. When the two halves meet, the proof is complete.

### Check yourself

**1. Can** 4 a, 1 b, 1 c be hung?

<details class="answer">
<summary>Compare with half of six</summary>

No. In six places at most three equal letters can hang without touching, and there are four a.

</details>

**2. What is** the first word for 2, 2, 0?

<details class="answer">
<summary>Only two colours</summary>

`abab`: at each place the smallest letter still leaves a rest that can be finished.

</details>

**3. Why** is there never a need to backtrack?

<details class="answer">
<summary>What does the test promise?</summary>

A letter is kept only if a completion exists, so the next position always has a passing letter.

</details>

**4. Compute** the moves for piles `3 0 0`.

<details class="answer">
<summary>Cut after each pile</summary>

The share is 1. The differences are 2 and 1: three moves.

</details>

**5. Explain** why one move cannot help two gaps.

<details class="answer">
<summary>Neighbours only</summary>

A coin that moves to a neighbour crosses exactly one gap, so only one gap gets smaller.

</details>

**6. What if** the first flag is already hung and it is red?

<details class="answer">
<summary>Set L</summary>

Start with `L = a`. The next flag may not be red, so the lower limit for `a` matters from the first step.

</details>

### Change one thing

Give the colours a cyclic rule: neighbours may not be equal, and first and last also differ. Which limit changes? Think about a ring of `t` places.

**Book shelf.** [[book:ENG:53|Engel, chapter 3]] pairs extremal choices with proofs. [[book:PAPS:289|Sannemo]] contrasts greedy choice with repair. [[GRD-03.02]] covers greedy with regret.

> [!pause] Before moving on
> Find the exact test, or find the matching bound. Next, a grid puzzle where one colouring is not enough.
