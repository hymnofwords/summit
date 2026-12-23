---
id: CMB-05.07
title: "Bell numbers"
level: L6
hard: true
prereqs: [CMB-05.06]
cues: ["Bell numbers", "set partitions", "restricted growth string", "k-th grouping", "count ways to split into any number of groups"]
---

> [!story] Seating without a plan
> Ten people arrive at a hall. They will sit in any number of groups, and groups are unmarked. In how many different ways can the people be split?
>
> The answer is 115,975. It is the sum of the row $S(10,0) + S(10,1) + \cdots + S(10,10)$.

A **set partition** is a split of labelled items into non-empty unlabelled groups. Its total count for $n$ items is the **Bell number** $B_n$. The first values are $1, 1, 2, 5, 15, 52, 203, 877, 4140, 21147, 115975$.

### The picture: the guest of honour chooses a table

> [!picture] Choose who sits with the newest guest
> Add one guest to the party. Pick the friends who share the newest guest's table. Everyone else forms their own groups, with no restriction.
>
> | At the party | In the formula |
> |---|---|
> | $n$ guests already present | the items $1 \ldots n$ |
> | friends joining the newcomer | a subset of size $n-k$ |
> | ways to choose them | $\binom{n}{k}$ |
> | the other $k$ guests | split freely: $B_k$ |

This is the guest of honour of [[CMB-01.06]], now deciding a whole table at once.

**Where the picture breaks.** The groups are unnamed. If tables had numbers, the count would be a multinomial or a power, not a Bell number.

### The idea in plain words

Every split puts the newest item somewhere. Name the set of items that are **not** with it. If that set has $k$ members, they form any split of $k$ items. Add over all sizes and all choices:

$$B_{n+1} = \sum_{k=0}^{n} \binom{n}{k} B_k.$$

### A tiny example by hand

> [!pause] Predict
> $B_3 = 5$ and $B_0 = 1$, $B_1 = 1$, $B_2 = 2$. What is $B_4$?
>
> <details class="answer">
> <summary>Weights 1, 3, 3, 1</summary>
>
> $1\cdot1 + 3\cdot1 + 3\cdot2 + 1\cdot5 = 15$.
>
> </details>

A faster way to compute them by hand is the **Bell triangle**. Each row starts with the last number of the row above. Each next entry adds the number on its left to the number just above that left neighbour.

![The Bell triangle: rows 1; 1 2; 2 3 5; 5 7 10 15; 15 20 27 37 52.](img/07.svg)

The first table below was produced by the code. The second lists all 15 splits of four items as labels.

{{trace: CMB-05/07.trace.md}}

### Splits as strings

Label the items $0 \ldots n-1$. Write down a **group number** for each item. Give the first item 0. Each later item either joins a group already used, or opens the next number. Such a string is a **restricted growth string**. It names each split exactly once.

For example, `0 1 0 2` means items 0 and 2 are together, items 1 and 3 are alone. The string `1 0 1 2` would name the same split, so the rule forbids it. That rule is what stops double counting from unlabelled groups.

### The precise version

$B_n$ is the number of ways to split $n$ different items into non-empty groups, where the groups have no order. For nothing at all there is one way, so $B_0 = 1$.

The program keeps one row of the Bell triangle. The new row starts with the last number of the old row. Each further number is the sum of its left neighbour and the number above that neighbour. The first number of row $n$ is $B_n$.

{{code: CMB-05/bell.hpp region=bell}}

$B_{25}$ is $4{,}638{,}590{,}332{,}229{,}999{,}353$ and fits in a signed 64-bit integer. $B_{26}$ is about $4.96 \cdot 10^{19}$ and does not.

### Example problem E1: the k-th grouping

> List the splits of $n$ items in dictionary order of their label strings. Print the one with 0-based index `index`.

**First attempt.** Generate all strings and stop at the index. For $n = 25$ there are about $4.6 \cdot 10^{18}$, which is impossible.

**Observation.** This is the skip-the-doors method of [[CMB-03.01]]. Fix the first labels. The number of ways to finish depends only on how many items are left and how many groups are used. Call it $D(\text{left}, \text{used})$:

$$D(0, u) = 1, \qquad D(r, u) = u\, D(r-1, u) + D(r-1, u+1).$$

In words: the next item joins one of $u$ groups, or opens one. $D(n-1, 1) = B_n$.

**Walking.** At each position, every old label $g$ owns a block of size $D(\text{left}, \text{used})$. Subtract blocks while the index is large. Whatever remains is either an old label or the new one.

{{code: CMB-05/bell.hpp region=unrank}}

The brute force builds the whole list for $n \le 9$ and agrees. The cost is $O(n^2)$ for the table and $O(n^2)$ for the walk.

### Splits with limits

The same "choose the newest item's group" idea answers restricted versions. With group sizes in an allowed set $A$:

$$b_{n+1} = \sum_{s \in A} \binom{n}{s-1}\, b_{n+1-s}.$$

For example, splits of 4 items with no singletons number 4: one big group and three pairings. Splits with groups of size at most 2 number 10, the same as involutions in [[CMB-05.05]].

### Example problem E2: teams that get along

> $n \le 15$ players must be split into any number of teams. Some pairs refuse to share a team. Count the allowed splits.

**First attempt.** Walk all growth strings and test each team. There are $B_{15} \approx 1.4 \cdot 10^9$ of them, which is too slow for a one-second limit.

**Observation.** Borrow the recurrence, but over actual sets of players. Let `good[T]` say that team $T$ has no refusing pair. Let $f(M)$ count the allowed splits of the set $M$. The team holding the smallest player of $M$ is some subset $T$:

```pseudo
f[empty] = 1
for M in increasing order, M not empty:
    low = smallest player in M
    for each subset T of M that contains low:
        if good[T]: f[M] += f[M without T]
```

Fixing the smallest player is the "newest guest" trick: it names one team per split, so no split is counted twice. The subset loop is the one from [[BITS-02.06]], at about $3^{15} \approx 1.4 \cdot 10^7$ steps. With no refusing pairs, the result is $B_n$, which gives you a free test of the code.

### Why it works

> [!why] Split on the newest item's group
> Each split has exactly one group containing the newest item. That group's complement is a free split.

**What is being proved.** $B_{n+1} = \sum_k \binom{n}{k} B_k$.

**Step.** Take a split of $n+1$ items. Let $T$ be the items outside the group of item $n+1$, of size $k$ from 0 to $n$. The split is fixed by the choice of $T$ and a split of $T$. Conversely every such pair gives one split.

**The triangle.** Let $T_{r,j}$ be entry $j$ of row $r$, so $T_{r,j} = T_{r,j-1} + T_{r-1,j-1}$. Claim: $T_{r,j} = \sum_{i=0}^{j} \binom{j}{i} B_{r-j+i}$. In words: each entry is a Pascal-weighted sum of earlier Bell numbers. It holds for $j = 0$, since the row starts with $B_r$. Adding the two parents combines their weights by Pascal's rule, which gives the step. So the last entry of row $r$ is $\sum_i \binom{r}{i} B_i = B_{r+1}$, the correct start of the next row.

> [!pause] Recap
> The recurrence chooses the group of one item. Why is the sum over $k$ from 0, not 1?
>
> <details class="answer">
> <summary>Everyone together</summary>
>
> $k = 0$ means every item shares the newest group. Dropping it loses one split at every size.
>
> </details>

### A second picture: rhyme schemes

> [!picture] Labelling the lines of a poem
> Mark the first line A. Each later line gets an old letter if it rhymes with that group, or the next new letter.
>
> | In the poem | In the split |
> |---|---|
> | a line | an item |
> | lines that rhyme | items in one group |
> | the letters, in order of first use | the growth string |
> | ABAB, AABB, ABBA | three different splits of four items |
>
> **Where the picture breaks:** real poems allow near rhymes. A set partition needs a clear yes or no for every pair.

There are 15 rhyme schemes for four lines. Writing them out by hand is a good way to check the triangle once.

### Walking to index 9 by hand

Take $n = 4$ and index 9. The completion counts needed are $D(2,1) = 5$, $D(1,2) = 3$ and $D(0,u) = 1$.

| Position | Groups used | Block size per old label | Index before | Label chosen | Index after |
|---:|---:|---:|---:|---:|---:|
| 0 | 0 | none | 9 | 0 (new) | 9 |
| 1 | 1 | 5 | 9 | 1 (new) | 4 |
| 2 | 2 | 3 | 4 | 1 | 1 |
| 3 | 2 | 1 | 1 | 1 | 0 |

The result is `0111`, the same as line 9 in the list above. At each position the index first skips the blocks of the smaller labels. Only then does it look deeper.

### Congruences and growth

Bell numbers grow faster than any power $c^n$, but slower than $n!$. A pretty fact for a prime $p$, **Touchard's congruence**:

$$B_{n+p} \equiv B_n + B_{n+1} \pmod p.$$

The program checked it for $p = 2, 3, 5, 7$ and small $n$. It gives a fast period for $B_n$ modulo a tiny prime. There is also Dobinski's infinite-series formula, a lovely identity with no contest use here.

### What it costs

The triangle takes $O(n^2)$ time and $O(n)$ memory with one row. Modulo a prime, $n = 5000$ is comfortable. Splits also appear as DP states: the number of ways to group a set of $n$ items into "compatible" groups by bitmask costs $O(3^n)$, far below $B_n$ once $n$ is large. For $n = 15$, $B_{15}$ is about $1.4 \cdot 10^9$ while $3^{15}$ is about $1.4 \cdot 10^7$.

### Worked example: how many groups on average?

Take a random split of $n$ items, each equally likely. How many groups does it have on average? For $n = 4$ the counts by number of groups are 1, 7, 6, 1. So the total number of groups is $1 + 14 + 18 + 4 = 37$, and the average is $37/15$, about 2.47.

There is a formula: $B_{n+1}/B_n - 1$. Here $52/15 - 1 = 37/15$. ✓ The reason is short. Every split of $n + 1$ items arises from one of $n$ items: the newest item joins one of its $k$ groups or opens a new one. That is $k + 1$ ways. So $B_{n+1}$ is the sum of $k + 1$ over all splits.

And how likely are two given people in the same group? Glue them together. Then $n - 1$ items remain. So $B_{n-1}/B_n$: for $n = 4$ that is $5/15$, one third.

### Worked example: no neighbours together

The items stand in a row, and no two neighbours may share a group. For $n = 4$ there are 5 such splits, for $n = 5$ there are 15. These are again Bell numbers, one place earlier: $B_{n-1}$.

Why? Call the number of good splits $A_n$. Take **any** split of $n$ items and glue every item to its neighbour if both share a group. If this happens at $j$ of the $n - 1$ joints, a good split of $n - j$ items remains. The joints can be chosen freely. So $B_n = \sum_j \binom{n-1}{j} A_{n-j}$.

The usual recurrence is $B_n = \sum_j \binom{n-1}{j} B_{n-1-j}$. Both sums have the same left side and the same factors for every $n$. So, one $n$ after the other, $A_{n-j}$ must equal $B_{n-1-j}$, and $A_n = B_{n-1}$. Check with $n = 4$: $5 + 3 \cdot 2 + 3 \cdot 1 + 1 = 15$. ✓

You will often find such a result the other way round: compute $1, 1, 2, 5, 15$ with the brute force over label strings, recognise the sequence, and look for the reason afterwards.

### Where the picture breaks

Bell numbers count splits of **labelled** items. Identical items give integer partitions. Groups with an order inside, such as queues, give other sequences. A statement that says "divide the class into teams, team names do not matter" asks for Bell. "Into named buses" asks for $k^n$.

### Mistakes and misconceptions

> [!watch] Starting the sum at `k = 1`
> For `B_4` the terms are 1, 3, 6 and 5. Without the first one you get 14 instead of 15. The term `k = 0` stands for "all are with the newest item", and that is one split.

> [!watch] Guessing a power of two
> $2^{n-1}$ counts splits into **consecutive** blocks: $1,2,4,8,16$, not $1,2,5,15,52$.

> [!watch] Guessing Catalan
> Catalan counts splits whose groups never cross: $1,2,5,14,42$. They differ first at $n = 4$.

> [!watch] Giving out the labels freely
> If each of 4 items takes any of 4 labels, you count 256 strings. `0 0 1 1` and `2 2 0 0` describe the same split. A new group must take the next unused label. Then 15 strings are left.

> [!watch] Overflow at 26
> `B_25` is about 4.6 · 10^18 and just fits into a signed 64-bit number. `B_26` is about ten times as large. If the task wants larger `n`, it gives a modulus: reduce in every step of the triangle.

> [!watch] Unranking with 1-based indices
> Index 0 is the string of all zeros. Subtract 1 from a 1-based request.

> [!watch] Forgetting the branch "new group"
> To find the text with a given number, you subtract the block for each label already used. If the number is still not used up, the item belongs to a **new** group. Without this last branch the item gets no label, and the output is too short.

### Check yourself

**1. Compute.** $B_5$?

<details class="answer">
<summary>Read the triangle</summary>

52. In the triangle, the row that starts with 15 ends with it.

</details>

**2. Predict.** How many label strings of length 3 are valid?

<details class="answer">
<summary>Same as B3</summary>

5: `000, 001, 010, 011, 012`.

</details>

**3. Find.** The string at index 9 for $n = 4$.

<details class="answer">
<summary>Read the list</summary>

`0111`: item 0 alone and the other three together.

</details>

**4. Explain.** Why does `0201` never appear?

<details class="answer">
<summary>Growth rule</summary>

The second item can only take 0 or 1, because no group 1 has been opened.

</details>

**5. What changes if** groups must have at least two items?

<details class="answer">
<summary>Skip s = 1</summary>

Use the recurrence over the size `s` of the group that contains the first item, and let `s` begin at 2. For three items only one way is left: all together.

</details>

**6. Which technique?** "Split 14 guests into tables so no two enemies share one."

<details class="answer">
<summary>Bitmask, not enumeration</summary>

Mark the subsets with no enemy pair and run the $3^n$ DP. There are far more splits than DP steps.

</details>

**7. Explain it back.** Why does the dictionary walk need only two numbers of state?

<details class="answer">
<summary>Futures look alike</summary>

The completions depend only on how many items remain and how many groups exist.

</details>

**Change one thing.** Forbid two consecutive item numbers from sharing a group. The counts for $n = 1 \ldots 6$ become $1, 1, 2, 5, 15, 52$, which is $B_{n-1}$. The program confirms it by listing.

### Book shelf for this lesson

[[book:ARN:366|Arndt ch. 17 (pp. 354–369)]] generates set partitions recursively, in Gray order and as restricted growth strings. Generation methods return in the combinatorial generation article. [[book:GFO:88|GFO §3.6 (p. 83)]] gets $\exp(e^x - 1)$ for the Bell numbers, which [[CMB-05.08]] explains.
