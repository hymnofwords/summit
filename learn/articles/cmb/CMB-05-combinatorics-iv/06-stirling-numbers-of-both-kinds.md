---
id: CMB-05.06
title: "Stirling numbers of both kinds"
level: L6
hard: true
prereqs: [CMB-05.05]
cues: ["Stirling numbers", "partitions into k groups", "permutations with k cycles", "onto functions", "sum of k-th powers", "falling factorial conversion"]
---

> [!story] Tables at the wedding
> Five guests must sit at three identical round tables with no table empty. A planner asks two different questions. First: how many ways are there to **split** the guests into three groups? Second: how many ways if the order **around** each table matters?
>
> For 5 and 3 the answers are 25 and 35. One table of numbers answers the first, another answers the second.

These are the **Stirling numbers**. The second kind, written $S(n,k)$, counts splits of $n$ labelled items into $k$ non-empty unlabelled groups. The first kind, written $c(n,k)$, counts permutations of $n$ items with exactly $k$ cycles.

> [!booknote] Notation in the books
> Concrete Mathematics writes $S(n,k)$ as $n$ over $k$ inside curly braces, read "$n$ subset $k$". It writes $c(n,k)$ inside square brackets, read "$n$ cycle $k$". Some books use **signed** first-kind numbers $(-1)^{n-k} c(n,k)$. Learn uses the unsigned ones.

### The picture: the last guest arrives

> [!picture] Where can the newest guest go?
> Seat the first $n-1$ guests, then let guest $n$ in. Either they start their own table, or they join one that exists.
>
> | At the party | In the recurrence |
> |---|---|
> | guest $n$ alone at a new table | $S(n-1,k-1)$ or $c(n-1,k-1)$ |
> | guest $n$ joins one of $k$ groups | factor $k$ |
> | guest $n$ sits just after one of $n-1$ people | factor $n-1$ |
> | group = who is together | second kind |
> | round table = who sits next to whom | first kind |

The first kind refines this: [[CMB-05.05]] counted permutations by **lengths** of cycles, and here only the **number** of cycles matters.

![For four guests and two tables: guest 4 opens a table after one group, or joins one of two groups from three splits.](img/06.svg)

**Where the picture breaks.** "Join a group" works because a group has no internal order. At a round table the newcomer must choose a specific neighbour, so the factor changes from $k$ to $n-1$. Always ask what makes two seatings different.

### The idea in plain words

The newest item is either alone or not. Count each case from smaller answers. For groups, the newcomer has $k$ choices of group. For cycles, it has $n - 1$ choices of which item to follow. Nothing else differs between the two tables.

### A tiny example by hand

> [!pause] Predict
> What is $S(4,2)$?
>
> <details class="answer">
> <summary>Alone or with others</summary>
>
> Alone: the other three form one group, 1 way. Otherwise split the three into two groups, 3 ways, then 4 joins either, 2 ways. So $1 + 6 = 7$.
>
> </details>

{{trace: CMB-05/06.trace.md}}

Two checks hide in this table. Row $n$ of the cycle table adds to $n!$, because every permutation has some number of cycles. Row $n$ of the group table adds to the **Bell number** of [[CMB-05.07]].

### The precise version

With $S(0,0) = c(0,0) = 1$ and zeros for $n>0, k=0$:

$$S(n,k) = k\, S(n-1,k) + S(n-1,k-1),$$
$$c(n,k) = (n-1)\, c(n-1,k) + c(n-1,k-1).$$

{{code: CMB-05/stirling.hpp region=tables}}

Useful special values:

| Value | $S(n,k)$ | $c(n,k)$ |
|---|---|---|
| $k = 1$ | 1 | $(n-1)!$ |
| $k = 2$ | $2^{n-1}-1$ | $(n-1)!\,H_{n-1}$ |
| $k = n-1$ | $\binom{n}{2}$ | $\binom{n}{2}$ |
| $k = n$ | 1 | 1 |

Here $H_{n-1} = 1 + \tfrac{1}{2} + \cdots + \tfrac{1}{n-1}$. For $k = n-1$, choose the only pair that shares.

### Surjections and a direct formula

An **onto** function sends $n$ items to $k$ named boxes with no box empty. First split the items into $k$ groups, then name the boxes: $k!\,S(n,k)$. Inclusion–exclusion over empty boxes counts the same thing, so

$$S(n,k) = \frac{1}{k!} \sum_{i=0}^{k} (-1)^i \binom{k}{i} (k-i)^n.$$

In words: all maps, minus those missing a chosen box, plus those missing two, and so on, divided by the $k!$ ways to name groups. For 5 items in 3 boxes this gives 150 onto maps and $S(5,3) = 25$.

{{code: CMB-05/stirling.hpp region=single}}

One value costs $O(k \log n)$ instead of $O(nk)$. It needs $k$ below the modulus so that $k!$ has an inverse.

### Changing between powers and falling powers

The **falling power** $x^{\underline{k}} = x(x-1)\cdots(x-k+1)$ counts ways to hand $k$ different prizes to $x$ people, one each. Take any function from $n$ items to $x$ colours. Group the items by colour: $S(n,k)$ ways to group, then $x^{\underline{k}}$ ways to colour the groups differently. So

$$x^n = \sum_{k} S(n,k)\, x^{\underline{k}}.$$

In words: every ordinary power is a sum of falling powers. Cycle numbers convert the other way:

$$x(x+1)\cdots(x+n-1) = \sum_k c(n,k)\, x^k, \qquad x(x-1)\cdots(x-n+1) = \sum_k (-1)^{n-k} c(n,k)\, x^k.$$

For $x = 5$ and $n = 3$: $125$, $210$ and $60$, checked by the program.

**Why the second formula.** Build a permutation by inserting items one by one, giving each new cycle a mark worth $x$. Item $m$ either opens a new cycle, weight $x$, or follows one of $m-1$ items, weight 1. So the total is $x(x+1)\cdots(x+n-1)$.

### Example problem E1: sums of powers

> Compute $0^m + 1^m + \cdots + n^m$ modulo $10^9+7$, for $n$ up to $10^{18}$ and $m \le 100$.

**First attempt.** Loop over $i$. It is too slow.

**Observation.** Falling powers sum neatly: $\sum_{i=0}^{n} i^{\underline{k}} = \dfrac{(n+1)^{\underline{k+1}}}{k+1}$. This is the discrete version of integrating $x^k$. Convert $i^m$ with the second kind and swap the sums:

$$\sum_{i=0}^{n} i^m = \sum_{k=0}^{m} S(m,k)\, \frac{(n+1)^{\underline{k+1}}}{k+1}.$$

{{code: CMB-05/stirling.hpp region=powersum}}

For $m = 2$, $n = 10$ the program gives 385, matching the direct sum. The work is $O(m^2)$ for the table, regardless of $n$. The falling product uses $n$ modulo the prime, which is correct because it is a polynomial in $n$.

### Why it works

**The recurrences.** Look at item $n$ in a finished split. Removing it leaves either $k-1$ groups (it was alone) or $k$ groups. In the first case the original is unique. In the second, it could have been in any of the $k$ groups. These cases are disjoint and cover everything, so the sum is $S(n,k)$.

For cycles, removing item $n$ from its cycle either removes a whole 1-cycle or splices the cycle shut. In the second case, $n$ followed exactly one of the $n-1$ other items, and that choice is all that is needed to restore it.

**The powers formula.** Both sides count colourings of $n$ items with $x$ colours. The left counts directly. The right first fixes which items share a colour.

**Sum of falling powers.** By induction on $n$: moving from $n$ to $n+1$ adds $(n+1)^{\underline{k}}$, and $\dfrac{(n+2)^{\underline{k+1}} - (n+1)^{\underline{k+1}}}{k+1} = (n+1)^{\underline{k}}$.

> [!pause] Recap
> Which number counts seatings at $k$ round tables, and which counts teams?
>
> <details class="answer">
> <summary>Cycles care about neighbours</summary>
>
> $c(n,k)$ for round tables, $S(n,k)$ for teams.
>
> </details>

### One row as a product

The rising-power identity is also an algorithm. Start with the polynomial 1. Multiply by $x$, then by $x+1$, then by $x+2$, and so on. After $n$ factors the coefficients are the row $c(n, \cdot)$.

For $n = 5$ the row is $0, 24, 50, 35, 10, 1$. Multiplying by $x + m$ means `new[k] = old[k-1] + m * old[k]`, which is the recurrence again. So the triangle and the product are one computation seen twice. The product view helps when you need one large row. Split the factors into two halves, build each half and multiply the two polynomials with a fast transform. [[CMB-05.08]] explains the dictionary between loops and products.

The group numbers have their own product, but it is a division: $\sum_n S(n,k)\, x^n = x^k / \prod_{j=1}^{k} (1 - jx)$. In words: after opening the $k$-th group, each later item has that many places to go. Each factor $1/(1-jx)$ stands for the run of items that join while $j$ groups exist.

### Variations on the recurrence

The same "newest item" argument gives many cousins.

**Groups of size at least two.** Guest $n$ either joins an existing group of size two or more, or takes one partner from the $n-1$ to form a new pair. So $T(n,k) = k\,T(n-1,k) + (n-1)\,T(n-2,k-1)$. For four guests into two pairs-or-more groups this is 3, and for six it is 25.

**At most $r$ items in a group.** Choose the size $j \le r$ of the block holding item $n$: $\binom{n-1}{j-1}$ times the smaller count.

**Eulerian numbers** also count permutations by one statistic, the number of rises, with their own recurrence. [[book:CM:280|Concrete Mathematics §6.2 (p. 267)]] covers them. Contest use is rare, so Learn lists them in the reference shelf.

### A second picture: cards and string

> [!picture] Piles versus necklaces
> Take $n$ numbered cards. For the second kind, sort them into $k$ piles and ignore the order inside a pile. For the first kind, thread them onto $k$ loops of string, where the order round a loop matters but not where you start.
>
> | With the cards | In the numbers |
> |---|---|
> | $k$ piles | $S(n,k)$ |
> | $k$ loops of string | $c(n,k)$ |
> | a loop of one card | a fixed point |
> | shuffling a pile | changes nothing for $S$ |
>
> **Where the picture breaks:** a real string loop can be picked up and turned over, which would reverse the order. A cycle cannot be turned over.

Deal three cards. One pile of three is one way. One loop of three is two ways, 1→2→3 and 1→3→2. That is why $c(3,1) = 2$ while $S(3,1) = 1$.

### Example problem E2: every worker gets a task

> Ten different tasks go to three named workers. Each worker must get at least one. How many allocations are there?

**First attempt.** $3^{10} = 59049$ counts every allocation, including those that leave a worker idle. Picking one task per worker first and then spreading the rest counts many allocations several times.

**Observation.** Workers are named and each gets a non-empty group. So split the tasks into three groups, then hand the groups to the workers: $3! \cdot S(10,3) = 55980$.

**Cross-check.** Inclusion–exclusion gives $3^{10} - 3 \cdot 2^{10} + 3 = 59049 - 3072 + 3 = 55980$. Two independent routes agreeing is the check to run before trusting a table.

### The two triangles undo each other

Converting powers to falling powers uses $S$. Converting back uses signed cycle numbers. Doing one and then the other must return what you started with, so

$$\sum_{k} S(n,k)\, (-1)^{k-m} c(k,m) = [n = m].$$

In words: the two triangles, with signs, are inverse matrices. The bracket is 1 when $n = m$ and 0 otherwise. The program confirmed it for every $n, m < 8$. It means a relation "$g_n = \sum_k S(n,k) f_k$" can be solved for $f$ with the signed cycle numbers, without any elimination.

### What it costs

The tables cost $O(n^2)$ time and memory, fine for $n = 5000$. For one row of $S$, the explicit formula is $O(k \log n)$ per value. A whole row at once needs polynomial convolution, which belongs to the FFT and NTT articles.

A small table settles most doubts within a minute.

### Where the picture breaks

Stirling numbers assume labelled items and unlabelled groups. If the items are identical, you are counting integer partitions, a different sequence. If the groups are labelled, multiply by $k!$. Read the statement for both facts.

### Mistakes and misconceptions

> [!watch] Swapping the multiplier
> $k\,S(n-1,k-1) + S(n-1,k)$ gives 6 for $S(4,2)$ instead of 7.

> [!watch] Forgetting the $k!$
> The alternating sum counts onto maps. For 3 items in 2 boxes it gives 6, while $S(3,2) = 3$.

> [!watch] Multiplying by `k` for cycles
> In a cycle the newcomer may stand behind any of the `n - 1` others. With `k` instead you get `c(3, 1) = 1`, but `(1 2 3)` and `(1 3 2)` are two different cycles. For groups, where order does not matter, `k` is right.

> [!watch] A wrong base case
> Every value goes back to `S(0, 0)`. If it is 0, the whole table is 0. There is exactly one way to split nothing into no groups. For `n > 0`, `S(n, 0)` is 0.

> [!watch] Using $\binom{n}{k+1}$ in the power sum
> It must be $(n+1)$, not $n$. With $m=2$, $n=10$ this gives 285 instead of 385.

> [!watch] Numbers with and without sign
> Some books give the numbers of the first kind alternating signs, for changing between powers and products. If you add that row for `n = 4`, you get `-6 + 11 - 6 + 1 = 0`, not 24. For counting permutations take the values without sign.

> [!watch] Forgetting that `0^0` is 1 here
> For `m = 0` every term of `0^0 + 1^0 + … + n^0` is 1, so the sum is `n + 1`. A power function that returns 0 for the base 0 gives `n`. Handle `m = 0` separately.

### Check yourself

**1. Compute.** $S(4,3)$?

<details class="answer">
<summary>One pair only</summary>

6. One group is a pair, the rest stand alone: `C(4, 2)`.

</details>

**2. Compute.** $c(4,1)$?

<details class="answer">
<summary>Circular arrangements</summary>

6, `3!`: fix one item, and order the other three behind it.

</details>

**3. Explain.** Why does each row of $c$ add to $n!$?

<details class="answer">
<summary>Every permutation has a cycle count</summary>

The rows split all $n!$ permutations by number of cycles.

</details>

**4. Find the bug.** A power-sum routine loops `k` from 1 and omits `k = 0`.

<details class="answer">
<summary>Where zeroth powers live</summary>

It is harmless when $m \ge 1$, since $S(m,0)=0$. It returns 0 for $m = 0$.

</details>

**5. What changes if** the boxes are labelled?

<details class="answer">
<summary>Multiply</summary>

Multiply by `k!`, because the labels can be given to the groups in that many ways.

</details>

**6. Which number?** "How many permutations of 10 have exactly 3 cycles?"

<details class="answer">
<summary>Count cycles</summary>

`c(10, 3)`, the unsigned number of the first kind: it counts cycles, not groups.

</details>

**7. Explain it back.** Why is $x^n = \sum S(n,k)x^{\underline{k}}$?

<details class="answer">
<summary>Group by colour</summary>

Colourings are sorted by which items share a colour; then the groups get different colours.

</details>

**Change one thing.** Require every group to have at least two members. What is the count for 6 items in 2 groups? It is 25, using the three-term recurrence.

### Book shelf for this lesson

[[book:CM:270|Concrete Mathematics §6.1 (pp. 257–267)]] has both triangles, inversion formulas and many identities. [[book:GFO:88|GFO §3.6 (p. 83)]] derives the second kind from generating functions, and [[book:ARN:370|Arndt ch. 17 (p. 358)]] tables them next to Bell numbers.
