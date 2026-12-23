---
id: CMB-01.03
title: Choosing without order
level: L3
hard: false
prereqs: [CMB-01.02]
cues: ["n choose k", "binomial coefficient", "number of ways to choose k items from n", "order does not matter", "number of subsets of size k", "Pascal's triangle", "bit strings with exactly k ones", "number of grid paths right and up", "compute nCr without overflow", "at least one of each kind"]
---
> [!story] Picking the team
> A coach has 12 players and must pick 5 for the match. How many different teams are possible?
>
> The tools of [[CMB-01.02]] count the ways to pick 5 players **in order**, a first pick, a second pick, and so on: 12 · 11 · 10 · 9 · 8 = 95,040. But a team is a **group**, not a queue: picking Ali then Bea is the same team as picking Bea then Ali. Every team of 5 can be picked in 5! = 120 different orders, and each of them was counted. So there are 95,040 / 120 = 792 teams.
>
> "How many groups of k from n?" is the single most common question in counting. The answer has its own name and symbol, and once you can compute it quickly and safely, a large share of counting problems becomes a matter of adding and multiplying such numbers.

### The picture: a Galton board

> [!picture] Balls falling through a board of pegs
> A Galton board is a slanted board with rows of pegs arranged in a triangle. A ball dropped at the top hits a peg in each row and bounces either left or right, then falls to the next row. After n rows it lands in one of n + 1 slots, numbered 0 to n from the left.
>
> Which slot a ball reaches depends only on **how many** times it bounced right, not **when**. A ball that ends in slot k bounced right in exactly k of the n rows. So the number of different paths to slot k is the number of ways to choose which k rows were the "right" rows: a group of k rows out of n.
>
> Write at every peg the number of paths that reach it. A peg can be reached only from the two pegs above it, so its number is the sum of their numbers. That fills in the triangle row by row.
>
> | On the Galton board | In counting |
> |---|---|
> | One row of pegs | One element of the set: take it or leave it |
> | Bouncing right in that row | Taking that element |
> | A whole path to the bottom | One subset of the n elements |
> | Slot k | The subsets with exactly k elements |
> | Number of paths to slot k | C(n, k), "n choose k" |
> | A peg's number = the sum of the two above | Pascal's rule: C(n, k) = C(n − 1, k − 1) + C(n − 1, k) |
>
> The picture has limits. They are listed under "Where the picture breaks".

![A Galton board of 6 rows: each peg shows its number of paths; the bottom row is 1 6 15 20 15 6 1; one path with 2 right bounces is highlighted](img/galton.svg)

### The idea in plain words

The number of ways to choose k things out of n different things, when the order of choosing does not matter, is written C(n, k), or $\binom{n}{k}$, and read "n choose k". Some books write nCk.

To compute it, count the ordered choices, n(n − 1)…(n − k + 1), then divide by the k! orders in which the same group can be picked. To compute a whole table of them, use Pascal's rule: each number is the sum of the two above it.

### A tiny example by hand

Choose 2 letters out of a, b, c, d. The program listed the ordered pairs and the sets:

{{trace: CMB-01/comb-pairs.trace.md}}

Each set appears twice among the ordered pairs ({a, b} as "ab" and "ba"), so there are 12 / 2! = 6 sets. And C(4, 2) = 4 · 3 / 2 = 6.

Why is 12 too many? For a set it does not matter which letter you took first, so the list of pairs counts every set 2! = 2 times. With three letters in a set, every set would appear 3! = 6 times: abc, acb, bac, bca, cab and cba.

### The precise version

**Definition.** For a whole number n ≥ 0 and any integer k, C(n, k) is the number of k-element subsets of an n-element set. In particular:
- C(n, 0) = 1: the only subset with no elements is the empty set.
- C(n, n) = 1: the only n-element subset is the whole set.
- C(n, k) = 0 when k < 0 or k > n: there are no such subsets. Code that returns 0 in these cases saves many special cases later.

**The formula.** For 0 ≤ k ≤ n,

$$\binom{n}{k} = \frac{n(n-1)\cdots(n-k+1)}{k!} = \frac{n!}{k!\,(n-k)!}.$$

**Symmetry.** C(n, k) = C(n, n − k). Choosing the k people who go on a trip is the same as choosing the n − k who stay at home.

**Pascal's rule.** For 1 ≤ k ≤ n − 1,

$$\binom{n}{k} = \binom{n-1}{k-1} + \binom{n-1}{k}.$$

With the edges C(n, 0) = C(n, n) = 1, it fills the whole table, Pascal's triangle. The program printed rows 0 to 10:

{{trace: CMB-01/comb-pascal.trace.md}}

The rows read the same from both ends (symmetry), and every row adds up to a power of two. Both facts are proved in [[CMB-01.06]].

**Three things that C(n, k) counts.**
- **Subsets** of size k of an n-set.
- **Bit strings** of length n with exactly k ones: choose the k positions of the ones.
- **Grid paths** from (0, 0) to (a, b) that take one step right or one step up at a time. Every such path has a + b steps, a of them right, so it is a string of a R's and b U's, and the path is decided by which a of the a + b steps are R's: C(a + b, a).

**Order matters or not?** Choosing 3 people from 10 for a committee: C(10, 3) = 120. Choosing a chair, a secretary and a treasurer from 10: P(10, 3) = 720. The first chooses a group, the second gives each chosen person a different job. Read the statement for the word that decides it: "group", "set", "team" usually mean C; "first, second", "ranked", "different roles" usually mean P.

> [!booknote] Several books, the same two formulas
> Laaksonen gives both standard formulas, Pascal's rule from "the element x is in the subset or it is not" and the factorial formula from "take the first k elements of a permutation and divide out the orders" [[book:CPH:218|(p. 208 printed)]], [[book:GCP:175|(p. 164 printed)]]. Lehman, Leighton and Meyer call the factorial formula the Subset Rule and prove it with the division rule of [[CMB-01.02]] · [[book:MCS:674|(p. 666 printed)]]. Graham, Knuth and Patashnik print Pascal's triangle up to row 10 and advise memorising the first few rows, so that 1 4 6 4 1 in a problem rings a bell [[book:CM:168|(p. 155 printed)]].

### Why it works

**The formula, by the division rule.** Let A be the ordered choices of k different elements from n, and B the k-element subsets. Send each ordered choice to the set of its elements. Every k-element subset is the image of exactly k! ordered choices, one for each order of its k elements. So the map is k!-to-1, and |B| = |A| / k! = P(n, k) / k!. Multiplying the top and bottom by (n − k)! gives n!/(k!(n − k)!).

**Pascal's rule, by splitting into cases.** Fix one element x of the n-set. Every k-subset either contains x or does not, never both (sum rule).
- **Subsets with x:** the other k − 1 elements come from the n − 1 elements other than x: C(n − 1, k − 1).
- **Subsets without x:** all k elements come from the other n − 1: C(n − 1, k).

**Check on a small example.** C(4, 2) = 6 from the tiny example. Pascal: C(3, 1) + C(3, 2) = 3 + 3 = 6. With x = a: the sets with a are {a, b}, {a, c}, {a, d}, three of them; the sets without a are {b, c}, {b, d}, {c, d}, also three.

### Computing C(n, k) exactly

There are three common ways, and each has its own limit. The program found the limits:

{{trace: CMB-01/comb-sizes.trace.md}}

1. **Factorials.** n!/(k!(n − k)!) with `long long` factorials works only up to n = 20, because 21! overflows, even though C(21, 10) = 352,716 is tiny. Avoid it for exact values.
2. **The multiplicative loop.** Start with 1 and, for i = 1 to k, multiply by n − k + i and then divide by i. After step i the value is C(n − k + i, i), a whole number, so every division is exact. Use k = min(k, n − k) first: it gives the same answer with fewer steps. The product just before the division by i is i times the new value, so it overflows a little earlier than the result does: in a `long long` the loop is safe for n ≤ 61.
3. **Pascal's triangle.** Fill the table row by row with additions only. Additions never create a value bigger than the final ones, so every C(n, k) with n ≤ 66 is exact in a `long long`. C(67, 33) ≈ 1.4·10^19 no longer fits. The table costs O(n²) time and memory, which is nothing for 67 rows.

When only one exact value is needed, a wider intermediate such as `__int128` can avoid overflow before division, provided the final result fits. Another option is to cancel common factors using gcd before multiplying. Halim’s discussion of dividing intermediate factors [[book:CP4-2:35|(p. 299 printed)]] requires exact cancellation, not blindly performing integer division early. For genuinely larger exact answers, use big-number arithmetic. When the statement requests a remainder, see [[CMB-01.04]].

**How big are the numbers?** For fixed n, C(n, k) is largest at the middle, with two equal middle entries when n is odd. For 1 ≤ k ≤ n, it lies between (n/k)^k and (e · n/k)^k. For k = 0 the answer is 1, so the bounds involving division by k are unnecessary. The program checked the bounds on a few values:

{{trace: CMB-01/comb-bounds.trace.md}}

The bounds are rough for big k, but they answer quick questions such as "can I try all C(n, 3) triples for n = 2000?". C(2000, 3) ≤ (e · 2000/3)^3 ≈ 6·10^9, which is too many; the exact value is 1,331,334,000, still too many for a second of work.

### Example problem E1: Committee with a rule

> **Problem.** A club has s seniors and j juniors. It must choose a committee of exactly k members, with at least one senior and at least one junior. For each of t queries, print the number of possible committees.
>
> Limits: s, j ≥ 0, s + j ≤ 60, 1 ≤ k ≤ 60, t ≤ 10^5.

**Plan.**
1. All committees of k from the s + j members: C(s + j, k).
2. "At least one of each" is easiest by complement. The bad committees are those with no junior (all seniors: C(s, k)) and those with no senior (all juniors: C(j, k)).
3. Can a committee be in both bad groups? Only if it has no members at all, but k ≥ 1. So the two bad groups do not overlap, and the answer is C(s + j, k) − C(s, k) − C(j, k).
4. When k > s, C(s, k) = 0 on its own, so no special case is needed, as long as `binom` returns 0 for k > n.

{{code: CMB-01/committee.teach.cpp region=binom}}

{{code: CMB-01/committee.teach.cpp region=committee}}

**Does it fit?** s + j ≤ 60 is within the safe range n ≤ 61 of the loop. The largest answer, for s = j = 30 and k = 30, is 118,264,581,564,861,422.

**Contest version.** With n ≤ 60, a Pascal table is just as easy and avoids divisions completely:

{{code: CMB-01/committee.contest.cpp region=snippet}}

Both versions were checked against a program that tries every subset of the club as a bitmask and counts those of size k with at least one senior and one junior, on 1,000 random clubs of up to 16 members and on 5 hand-made inputs: a club with no seniors (answer 0), k = 1 (one person cannot be both, so 0), k = s + j (the whole club, which is fine if it has both kinds), k > s + j (0), and an empty club.

### Where the picture breaks

- **The Galton board only shows k from 0 to n.** C(n, k) = 0 for k outside that range has no slot on the board; in code it must be handled on purpose.
- **Real balls do not land evenly.** On a real board every bounce is random, so a ball is more likely to end in a middle slot. That probability is C(n, k) / 2^n, a topic for the probability article (PRB-01). Here we count paths, not balls.
- **The elements of the set must all be different.** Choosing 2 fruits from 3 apples and 2 pears, where apples cannot be told apart, is not C(5, 2) = 10 but 3 kinds of bowl: 2 apples, 2 pears, or one of each. Counting choices of identical things is the "stars and bars" method of CMB-02.
- **A board cannot show choices with repeats.** Picking k scoops from n flavours where a flavour may be taken twice is again stars and bars (CMB-02), not C(n, k).

### Mistakes and misconceptions

> [!watch] Factorials in the formula overflow long before the answer does
> n!/(k!(n − k)!) with `long long` is wrong for every n ≥ 21, because 21! does not fit. Smallest breaking case: C(21, 1) = 21, but 21! already exceeded the signed type’s range. Use the multiplicative loop or a Pascal table.

> [!watch] Dividing before multiplying
> In the loop, `result * (n - k + i) / i` is exact, but `result / i * (n - k + i)` throws away remainders. The program compared the two orders:
>
> {{trace: CMB-01/comb-order.trace.md}}
>
> Smallest breaking case: C(4, 2), where "divide first" gives 4 instead of 6.

> [!watch] Using P where C is needed, or the other way round
> A committee of 3 from 10 is C(10, 3) = 120; three different officers from 10 is P(10, 3) = 720. Smallest breaking case: 2 people from 2. As a group: 1 way. As "first and second": 2 ways.

> [!watch] Choosing the same thing twice by accident
> Arranging the letters of BOOBOO (2 B's, 4 O's): once you have chosen the 2 places of the B's, the O's must go in the other 4 places. The answer is C(6, 2) = 15, not C(6, 2) · C(6, 4) = 225. After each choice, ask what is still free and what is already forced.

> [!watch] Not returning 0 for impossible choices
> Take away the first line of `binom` above. For n = 2 and k = 3, the next line sets k = min(3, 2 − 3) = −1, the loop does not run, and the function returns 1 instead of 0. A test program printed exactly that. Smallest breaking case: the committee problem with s = 2 seniors and k = 3 needs C(2, 3) = 0, and would get a wrong answer. Check `k < 0 || k > n` first.

> [!watch] Not using min(k, n − k)
> C(10^9, 10^9 − 1) = 10^9, but a loop up to k does 10^9 steps. With k = min(k, n − k) = 1, it does one.

> [!watch] Thinking "at least one" committees can be counted by first forcing one
> "Pick 1 senior, then any k − 1 others" counts a committee with 2 seniors twice, once for each of them as the forced one. Smallest breaking case: 2 seniors, 0 juniors, k = 2, "at least one senior": the forced method gives 2 · C(1, 1) = 2, but there is only 1 committee. Use the complement.

### Check yourself

**1. Predict the output.**
How many 10-bit strings contain exactly three 1s?

<details class="answer">
<summary>Answer</summary>

C(10, 3) = 10 · 9 · 8 / 6 = 120: choose the 3 positions of the ones.

</details>

**2. True or false, with a reason.**
C(30, 27) = C(30, 3).

<details class="answer">
<summary>Answer</summary>

True, by symmetry: choosing 27 of 30 is the same as choosing the 3 left out. C(30, 3) = 30 · 29 · 28 / 6 = 4060.

</details>

**3. Predict the output.**
How many shortest grid paths go from the corner (0, 0) to (4, 3), stepping right or up?

<details class="answer">
<summary>Answer</summary>

Every path has 4 R's and 3 U's in some order: C(7, 4) = C(7, 3) = 35.

</details>

**4. Find the bug.**
```text
long long binom(int n, int k) {
    long long r = 1;
    for (int i = 1; i <= k; i++) r = r * (n - i + 1) / i;
    return r;
}
```
Is this loop exact? What is missing?

<details class="answer">
<summary>Answer</summary>

It multiplies by n, n − 1, … from the top instead of n − k + 1, … from the bottom. That is still exact: after step i the value is n(n − 1)…(n − i + 1)/i! = C(n, i), a whole number. For k > n it even returns 0, because the factor n − (n + 1) + 1 = 0 appears at step i = n + 1. What is missing: for k < 0 it incorrectly returns 1, and for k > n it can waste work or overflow before encountering the zero factor. Without k = min(k, n − k), work and intermediate values can also be much larger than necessary. Check the index range first, then use symmetry and a type wide enough for the intermediate product.

</details>

**5. Explain to a friend.**
Why does each number in Pascal's triangle equal the sum of the two above it?

<details class="answer">
<summary>Answer</summary>

Pick one fixed person x out of n. Every group of k either includes x, and then the other k − 1 come from the remaining n − 1 people, or it does not, and then all k come from the remaining n − 1. These two cases are separate and cover everything, so C(n, k) = C(n − 1, k − 1) + C(n − 1, k), the two numbers above.

</details>

**6. What changes if …**
… the committee problem asks for at least **two** seniors instead of at least one (and still at least one junior)?

<details class="answer">
<summary>Answer</summary>

Subtract one more bad group: committees with exactly one senior, C(s, 1) · C(j, k − 1). For k ≥ 2, the bad groups (no senior, exactly one senior, no junior) are pairwise disjoint. If k = 2, every committee fails at least one condition, so the formula returns zero. So the answer is C(s + j, k) − C(j, k) − s · C(j, k − 1) − C(s, k). (For k = 1 the answer is 0.)

</details>

### Variants and next steps

- **Big n, answers modulo a prime.** C(10^6, 5·10^5) has about 300,000 digits. Contest problems ask for it modulo 10^9 + 7: [[CMB-01.04]].
- **Identities.** Symmetry and Pascal's rule are the first of a family of facts about these numbers, all provable by "count one thing in two ways": [[CMB-01.06]].
- **Choices with repeats, and identical things.** Stars and bars (CMB-02).
- **Groups of different sizes at once.** Splitting n people into labelled groups of sizes k₁, k₂, …: multinomial coefficients (CMB-02).
- **Grid paths with forbidden cells.** Dynamic programming over the grid, or inclusion–exclusion over the forbidden cells (CMB-02).
- **Listing all k-subsets, or finding the k-th one.** Generating combinations in order (CMB-03).
