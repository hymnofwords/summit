---
id: PRB-03.07
title: "Universal hashing"
level: L6
hard: true
prereqs: [PRB-03.06]
cues: ["universal family of hash functions", "expected chain length", "guaranteed hashing for any keys", "perfect hashing", "((ax+b) mod p) mod m", "pairwise independence"]
---

> [!story] No function is safe
> Pick any hash function you like, say "key mod 1000". An opponent can choose keys that all leave the same remainder. Every lookup then walks one long chain.
>
> Change the function and the opponent changes the keys. No single fixed function is safe, because there are more keys than slots, and some slot must receive many of them.

So do not fix the function. Fix a **family** of functions, and choose one at random after the keys are decided. This lesson shows a family where any two keys collide with probability at most $1/m$, and turns that into a guarantee about every input.

### The picture: a cloakroom with a secret rulebook

> [!picture] The attendant picks a rule each evening
> A cloakroom has $m$ hooks. In the morning, the attendant takes one rule from a big drawer of rules. A guest who wants to make two coats share a hook must do it without knowing today's rule.
>
> | In the cloakroom | In the program |
> |---|---|
> | a coat's label | a key |
> | a hook | a slot |
> | the drawer of rules | the family $H$ |
> | today's rule | the random $h \in H$ |
> | two coats on one hook | a collision |

**Where the picture breaks.** A real attendant can see crowding and move a coat. A hash function has no sight and no memory; the whole guarantee comes from how the rule was drawn.

> [!picture] A die for every key
> A second picture: a deck of dice. For each pair of keys, imagine throwing an $m$-sided die for each key. Matching faces have chance $1/m$. A universal family behaves at least that well for any **pair**, though it cannot imitate independent dice for every key.
>
> | With the dice | With a family |
> |---|---|
> | roll per key | $h(x)$ |
> | chance two faces match, $1/m$ | the universal property |

**Where this picture breaks.** Independent dice need one roll per possible key to be written down, more memory than the table itself. A family needs only its two or three random numbers.

### The idea in plain words

Draw the function at random from a small, cheap set. Require one property: whatever two keys you name, only a $1/m$ fraction of the functions make them collide. Then each chain is short on average, whatever the keys were.

### The family and a tiny example

Pick a prime $p$ larger than every key. For $a$ from $1$ to $p - 1$ and $b$ from $0$ to $p - 1$, define

$$h_{a,b}(x) = \big((ax + b) \bmod p\big) \bmod m.$$

In words: scramble the key modulo the prime, then fold into the table. Take $p = 17$, $m = 6$ and the rule $a = 3$, $b = 4$.

> [!pause] Predict
> Do keys 0 and 2 collide under this rule?
>
> <details class="answer">
> <summary>Yes</summary>
>
> $(3 \cdot 0 + 4) \bmod 17 = 4$ and $(3 \cdot 2 + 4) \bmod 17 = 10$. Both give slot 4.
>
> </details>

{{trace: PRB-03/07.trace.md}}

Keys 0 and 2 meet at slot 4. The last line checks all $17 \cdot 16 = 272$ functions of this family. Every pair of distinct keys collides under exactly 32 of them, below the $272 / 6 \approx 45$ that universality allows.

![Keys pass through one randomly chosen function into six slots.](img/07.svg)

### The precise version

A family $H$ of functions from keys to $\{0, \ldots, m-1\}$ is **universal** when, for every two different keys $x \ne y$,

$$P_{h \in H}\big(h(x) = h(y)\big) \le \frac{1}{m}.$$

The probability is over the choice of $h$ only. The keys are fixed first.

{{code: PRB-03/universal.hpp region=family}}

The product `a * x` stays below $2^{62}$ because both factors are below $2^{31}$. The modulus $2^{31} - 1$ is prime.

### Why the family is universal

> [!why] Distinct keys stay distinct before folding
> The line $ax + b$ takes two different keys to two different residues. Every pair of residues arises exactly once. So collisions come only from folding into $m$ slots.

**Step 1.** Let $r = (ax + b) \bmod p$ and $s = (ay + b) \bmod p$. Then $r - s \equiv a(x - y)$. Both $a$ and $x - y$ are non-zero modulo the prime $p$, so their product is non-zero and $r \ne s$.

**Step 2.** Given any pair $r \ne s$, the equations have exactly one solution: $a = (r - s)(x - y)^{-1}$ and $b = r - ax$. So as $(a, b)$ runs over all $p(p-1)$ choices, $(r, s)$ runs over all $p(p-1)$ ordered pairs of different residues, each once.

**Step 3.** So $(r, s)$ is a uniform pair of distinct residues. They collide when $r \equiv s \pmod m$. For a given $r$, the residues congruent to $r$ modulo $m$, other than $r$ itself, number at most $\lceil p/m \rceil - 1 \le (p-1)/m$. There are $p - 1$ choices for $s$. So the chance is at most $\frac{(p-1)/m}{p-1} = \frac{1}{m}$.

**Check.** With $p = 17$, $m = 6$, the residues split into slots of sizes 3, 3, 3, 3, 3, 2. Each $r$ in a slot of size 3 has 2 partners, and there are 15 such residues, plus 1 partner for each of the other 2. That is $15 \cdot 2 + 2 \cdot 1 = 32$ ordered pairs $(r, s)$, matching the count the program found.

This is Theorem 11.4 in [[book:CLRS:385|CLRS §11.3]] and also appears as Example 8.38 in [[book:SHP:274|SHP §8.7 (p. 256)]].

### From pairs to chains

Fix a set $S$ of $n$ keys and a key $x$. Let $X$ count the keys of $S$ other than $x$ that share its slot. Each contributes an indicator with expectation at most $1/m$, so by linearity $E[X] \le n/m$. With $m \ge n$, a lookup examines a constant number of keys **in expectation, for every input**.

{{code: PRB-03/universal.hpp region=table}}

The guarantee is about the average over your random choice of $h$. It does not promise that every chain is short. The longest chain can be much longer; [[PRB-03.09]] bounds it for fully random functions.

> [!pause] Recap
> Universality is about a pair. Linearity turns pair chances into a chain length. Why does linearity not need independence between keys?
>
> <details class="answer">
> <summary>Linearity always holds</summary>
>
> The expectation of a sum is the sum of expectations, however the terms are linked.
>
> </details>

### Example problem E1: a table with no collisions at all

> The set of keys is fixed once. After that, a million lookups must each take constant time, even in the worst case.

**Idea.** Two levels. A first function spreads $n$ keys into $n$ buckets. Each bucket of size $c$ gets its own table with $c^2$ slots, using its own function, redrawn until it has **no** collision.

**Why $c^2$ slots work.** A bucket has $\binom{c}{2}$ pairs, each colliding with chance at most $1/c^2$. So the expected number of collisions is below $1/2$, and by Markov's inequality a draw is collision free with chance above $1/2$. You expect fewer than two draws.

**Why the total space stays linear.** The number of ordered pairs sharing a bucket is $\sum c^2$, and its expectation is at most $n + n(n-1)/m < 2n$ when $m = n$. So by Markov, at least half of the first-level draws give $\sum c^2 \le 4n$. Redraw until that holds.

{{code: PRB-03/universal.hpp region=perfect}}

A lookup computes two hashes and reads one cell. Construction takes expected $O(n)$ time. This is **perfect hashing**, described in [[book:ADM:199|ADM §6.5 (p. 184)]].

### Example problem E2: a fingerprint for strings

> Compare many substrings of a text that an opponent wrote.

Treat a string of length $L$ as a polynomial and evaluate it at a random base $x$ modulo a prime $p$, as [[STR-02.01]] does. Draw $x$ at run time. Two **different** strings of length $L$ agree only when $x$ is a root of their difference. That difference is a non-zero polynomial of degree below $L$, so it has at most $L - 1$ roots. The chance of a collision is at most $(L - 1)/p$.

This is the same pattern as universality: the strings are fixed first, the function is drawn afterwards, and the bound holds for every pair. It is weaker than $1/p$, since it grows with the length. With $L = 10^5$ and $p = 2^{61} - 1$ it is about $4 \cdot 10^{-14}$ per comparison. With $p$ near $10^9$ it is $10^{-4}$, too large for many comparisons. A base fixed in the source gives no bound at all, because an opponent can search for two strings that collide under it.

### Other useful families

- **Vectors.** For keys that are tuples $(x_1, \ldots, x_r)$ with each $x_i < p$, use $h_a(x) = \sum a_i x_i \bmod p$ with random $a_i$. Two different tuples differ in some place $j$; fixing all other $a_i$, exactly one $a_j$ gives a collision. So the chance is $1/p$ ([[book:KT:764|KT §13.6 (p. 738)]]).
- **Multiply-shift.** `(a * x) >> (64 - bits)` with a random odd `a` is very fast. Its collision chance is at most $2/m$, twice the ideal, which is good enough.
- **Pairwise independence** is stronger: $(h(x), h(y))$ is uniform over all pairs of slots. Every pairwise independent family is universal. The reverse fails.

### Worked example: counting all functions of a small family

Take $p = 7$ and $m = 3$ slots. There are $6 \cdot 7 = 42$ functions $h(x) = ((ax + b) \bmod 7) \bmod 3$. How many of them put the keys 1 and 4 into the same slot?

The pair $(a + b, 4a + b)$ modulo 7 runs through all ordered pairs of **different** residues, each exactly once. So count pairs of different residues that agree modulo 3. The residues 0 to 6 fall into the slots $\{0, 3, 6\}$, $\{1, 4\}$ and $\{2, 5\}$. That gives $3 \cdot 2 + 2 \cdot 1 + 2 \cdot 1 = 10$ pairs.

So the chance is $10/42 = 0.238$, below the promised $1/3$. And the keys 2 and 3 also give exactly 10. The keys themselves play no role, and this is the point. An opponent who chooses the keys cannot make any pair worse than any other.

If $a = 0$ were allowed, seven more functions would send everything into one slot. The chance would rise to $17/49 = 0.347$, above $1/3$.

This is why the lower limit for $a$ is 1.

### Where the picture breaks

The guarantee assumes the keys do not depend on the random choice. If a program **reveals** slots, for instance by timing each lookup, an attacker may learn the function and then choose colliding keys. Also, universality speaks about pairs: it gives expected chain length, not a bound on the longest chain.

### Mistakes and misconceptions

> [!watch] Allowing `a = 0`
> Then `h(x) = b mod m` for every key, and all keys fall into one slot. With `p` near 10^9 this is rare, with a small `p` it is not: for `p = 17` it happens in one of 17 cases. Draw `a` from 1 to `p - 1`.

> [!watch] A prime that is smaller than some keys
> With `p = 17` the keys 1 and 18 have the same remainder. They collide for **every** choice of `a` and `b`, and the promise "at most 1/m" is broken. Take a prime above the largest possible key.

> [!watch] Dropping the offset and expecting uniform slots
> Without $b$, key 0 always goes to slot 0. The pair proof above no longer applies either.

> [!watch] Overflow in `a · x`
> With both near 10^18 the product has 36 digits. The wrapped value is no longer `ax + b` modulo `p`, and the promise is lost. Up to about 2^31 the product fits into 64 bits. Beyond that use `__int128`.

> [!watch] Fixing `a` and `b` in the source code
> Somebody reads your program and computes 100,000 keys that all land in slot 0. The proof says: first the keys, then the draw. Draw `a` and `b` when the program starts, with the clock as the start value.

> [!watch] Promising short chains everywhere
> With 1,000 keys in 1,000 slots a chain has one key **on average**. The longest one usually has 5 or 6. So a single look-up is not guaranteed to take one step. Only the sum over many look-ups is small.

> [!watch] Perfect hashing for a set that changes
> Each second table was chosen so that **these** keys do not collide. One new key can hit an occupied slot, and the table must be built again. Use it for fixed sets, such as the keywords of a language.

### Check yourself

**1. Compute.** $p = 17$, $m = 6$, $a = 3$, $b = 4$. Where does key 8 go?

<details class="answer">
<summary>Compute in order</summary>

$(24 + 4) \bmod 17 = 11$, then $11 \bmod 6 = 5$.

</details>

**2. True or false.** "Key mod m" is universal.

<details class="answer">
<summary>One function</summary>

False. For the keys `x` and `x + m` the collision is certain, whatever happens. A universal family needs a **random choice**, and here nothing is drawn.

</details>

**3. Explain.** Why does universality give a bound for every input?

<details class="answer">
<summary>Randomness is in the function</summary>

The keys are fixed first, and the average is over your own draw.

</details>

**4. Compute.** With $n = m = 1000$, what is the bound on the expected number of others in a key's slot?

<details class="answer">
<summary>n over m</summary>

At most $999/1000 < 1$.

</details>

**5. Predict.** How many second-level slots does a bucket of 5 keys get?

<details class="answer">
<summary>Square it</summary>

25, the square of 5: with that much room, a random function has no collision at least half of the time.

</details>

**6. What changes if** you use $m = n/10$ slots?

<details class="answer">
<summary>Longer chains</summary>

Expected chain length becomes about 10, still a constant, with less memory.

</details>

**7. Find the bug.** A solution draws `a` and `b` once per insert.

<details class="answer">
<summary>Lookups lose the key</summary>

A lookup must recompute the same slot. Draw once per table.

</details>

### Change one thing

Raise the requirement to **3-independence**: any three keys must look like three independent rolls. A degree-2 polynomial $(a x^2 + b x + c) \bmod p$ achieves it for keys below $p$. Each extra level of independence costs one more random number and one more multiplication.
