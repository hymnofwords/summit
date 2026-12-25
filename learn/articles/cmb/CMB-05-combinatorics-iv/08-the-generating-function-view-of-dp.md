---
id: CMB-05.08
title: "The generating-function view of DP"
level: L6
hard: true
prereqs: [CMB-05.07]
cues: ["generating function", "knapsack counting", "remove an item from a knapsack", "coin change count", "exponential formula", "count connected structures", "bounded knapsack"]
---

> [!story] Take one coin type away
> A shop keeps a table: for every total from 0 to 100,000, the number of ways to pay it with the coin types on hand. A coin type runs out. You must update the table. Rebuilding it for every removed type costs about $m \cdot S$ per removal.
>
> With $m = 1000$ types and $S = 10^5$, that is $10^8$ per removal and $10^{11}$ for all of them.

The fix is to see the table as a **polynomial**. Then adding a coin type is a multiplication, and removing it is a division. Each takes $O(S)$.

### The picture: the clothesline

> [!picture] A sequence hung on a clothesline
> Wilf's picture: a generating function is a clothesline that holds a sequence, one item on each peg $x^0, x^1, x^2, \ldots$. Operations on the line are operations on the whole sequence.
>
> | On the line | In the DP |
> |---|---|
> | peg number $s$ | total $s$ |
> | the clothing on the peg | the count of ways |
> | combining two independent choices | multiplying the lines |
> | using a choice once or not | factor $1 + x^w$ |
> | using it any number of times | factor $1/(1-x^w)$ |

> [!booknote] Formal means formal
> We never put a number in for $x$. The letter is a place holder, so convergence does not matter. [[book:MCS:759|MCS §16.5 (p. 751)]] explains why this is safe.

**Where the picture breaks.** A real line holds things that do not interact. Here multiplying two lines mixes every pair of pegs, adding their positions. That is convolution, and its cost grows with the product of lengths.

### The idea in plain words

Each choice contributes a small polynomial: which totals it can add, and in how many ways. Independent choices multiply. The DP table after $k$ choices is the product of the first $k$ polynomials, cut off at the largest total you care about.

### A tiny example by hand

Coins of weight 1 (at most 2), weight 2 (at most 2) and weight 3 (at most 1).

> [!pause] Predict
> How many ways are there to make 4?
>
> <details class="answer">
> <summary>Use the weight-3 coin or not</summary>
>
> Without it: two 2s, or one 2 and two 1s. With it: 3 + 1. That is 3 ways.
>
> </details>

{{trace: CMB-05/08.trace.md}}

The last row removes the weight-2 type again. It equals the table you would get from weights 1 and 3 alone. The DP can run backwards.

### The precise version

**Each kind of loop is one factor.**

| Item rule | Factor | In-place update, `dp[s]` for the new table |
|---|---|---|
| use once or not | $1 + x^w$ | `dp[s] += dp[s-w]`, `s` going **down** |
| use any number of times | $1/(1-x^w)$ | `dp[s] += dp[s-w]`, `s` going **up** |
| use at most $m$ times | $(1 - x^{(m+1)w})/(1-x^w)$ | subtract at distance $(m+1)w$, then add up |
| undo use once | divide by $1 + x^w$ | `dp[s] -= dp[s-w]`, `s` going **up** |

![Multiplying by 1 plus x squared adds each old cell to the cell two places right.](img/08.svg)

The **direction** of the loop is the whole difference. Going down reads old values, which is multiplication. Going up reads new values, which solves an equation: $g = f + x^w g$, so $g = f/(1-x^w)$.

{{code: CMB-05/series.hpp region=factors}}

### Why it works

> [!why] Coefficients multiply by adding exponents
> The coefficient of $x^s$ in a product is $\sum_t a_t b_{s-t}$: one way for each split of $s$ between the two parts.

**What is being proved.** For items processed in order, the DP table equals the coefficients of the product of their factors, up to degree $S$.

**Induction.** Before any item the table is $1, 0, 0, \ldots$, which is the polynomial 1. Assume the table holds $F$. Processing a 0/1 item computes `new[s] = old[s] + old[s-w]`, which are the coefficients of $F(1 + x^w)$. An unlimited item computes `new[s] = old[s] + new[s-w]`, so $G = F + x^w G$, and therefore $G = F/(1-x^w)$. Cutting off at degree $S$ is safe, because higher terms never feed lower ones.

**Removal.** Since $1 + x^w$ has constant term 1, it has an inverse series, and dividing is well defined. That gives `old[s] = new[s] - old[s-w]`, computed upward.

**Order does not matter.** Multiplication is commutative, so items can be added in any order and removed in any order.

> [!pause] Recap
> Downward loop multiplies, upward loop divides by $1 - x^w$. What goes wrong with the upward loop for a 0/1 item of weight 2 up to total 4?
>
> <details class="answer">
> <summary>It takes the item twice</summary>
>
> The downward table is 1, 0, 1, 0, 0. The upward one is 1, 0, 1, 0, 1.
>
> </details>

### Order of the loops and order of the coins

For unlimited coins, coin types on the **outer** loop count unordered selections. The product $\prod 1/(1-x^{c})$ treats each type once. Totals on the outer loop count ordered sequences: the factor is then $1/(1 - x^{c_1} - x^{c_2} - \cdots)$. With coins 1 and 2 and total 4, the first gives 3 and the second 5.

### An identity for free

Partitions of $n$ into **distinct** parts have factor $\prod (1 + x^w)$. Partitions into **odd** parts have $\prod_{w \text{ odd}} 1/(1-x^w)$. Since $1 + x^w = (1 - x^{2w})/(1-x^w)$, the even factors cancel and the two products are equal. A computation confirms both give $1,1,2,2,3,4,5,6$ for $n = 1 \ldots 8$. This result is Euler's, and it is in [[book:GFO:106|GFO §3.16 (p. 101)]].

### Labelled structures: the exponential formula

For labelled objects, divide by $n!$ to form an **exponential** generating function $D(x) = \sum d_n x^n / n!$. If every structure is a set of connected pieces, then

$$H(x) = e^{D(x)}.$$

In words: the function for all structures is the exponential of the function for connected ones. The $n!$ takes care of dealing labels to pieces. Set partitions have $d_n = 1$, so $H = \exp(e^x - 1)$, the Bell numbers. Permutations have $d_n = (n-1)!$. Forests have $d_n$ equal to the number of trees.

As a DP this is the recurrence that splits off the piece holding item 1:

$$h_n = \sum_{k=1}^{n} \binom{n-1}{k-1} d_k\, h_{n-k}.$$

In words: choose the other $k-1$ members of that piece, build it, then build the rest.

Turned around, it gives $d_n$ from $h_n$. All labelled graphs number $h_n = 2^{n(n-1)/2}$, so connected ones are

$$d_n = h_n - \sum_{k=1}^{n-1} \binom{n-1}{k-1} d_k\, h_{n-k}.$$

{{code: CMB-05/series.hpp region=connected}}

This gives $1, 1, 4, 38, 728$ for $n = 1 \ldots 5$, and a brute force over all graphs agrees for $n \le 6$.

**A second use: bipartite graphs.** How many labelled graphs on `n` vertices are bipartite? Count graphs whose vertices are already painted red and green first, with edges only between the colours. Choose the `k` red vertices, then decide each of the `k(n − k)` possible edges:

$$g_n = \sum_{k=0}^{n} \binom{n}{k} 2^{k(n-k)} = 1, 2, 6, 26, 162, \ldots$$

A graph with `c` pieces can be painted in $2^c$ ways, so $g_n$ counts too much. But every **connected** bipartite graph is counted exactly twice. So the function for connected painted graphs is $2D(x)$, and

$$G(x) = e^{2D(x)} = \left(e^{D(x)}\right)^2 = H(x)^2.$$

The wanted function is the square root of $G$. That gives $1, 2, 7, 41, 376$ for $n = 1 \ldots 5$, and a brute force over all graphs agrees. For $n = 3$: of the 8 graphs only the triangle is not bipartite. The argument is in [[book:GFO:92|GFO §3.11, PDF pages 92–94]].

**A third use: only cycles.** How many labelled graphs have exactly two edges at every vertex? Each piece is a cycle with $k \ge 3$ vertices, and there are $(k-1)!/2$ of them. So $D(x) = \sum_{k \ge 3} x^k/(2k)$, and the recurrence gives $1, 3, 12, 70$ for $n = 3 \ldots 6$. Check for 6: one cycle through all, $5!/2 = 60$, or two triangles, $\binom{6}{3}/2 = 10$.

### Example problem E1: a removed coin, all at once

> Given $m$ kinds with weights and copy limits, and a total $S$, print for each kind the number of ways to make $S$ **without** that kind.

**First attempt.** For each kind, rebuild from scratch: $O(m^2 S)$.

**Observation.** Build once with all kinds. To skip one, copy the table and divide by its factor. That is $O(S)$ each, $O(mS)$ in total. A kind with at most $c$ copies has factor $(1 - x^{(c+1)w})/(1 - x^w)$. Its inverse is multiply by $(1-x^w)$, then divide by $(1 - x^{(c+1)w})$.

The program does this in `remove_kind` above, and a brute force over all copy choices agrees. Counts are modulo a prime, and division still works because these factors have constant term 1.

**Removal and min or max.** This trick needs subtraction. It fails for "can it be made?" or "maximum value", because `or` and `max` cannot be undone. Then use prefix and suffix tables, or a divide-and-conquer over items.

### Partial fractions, in one breath

When the factors are few, the product is a fraction of polynomials. Splitting it into simple parts gives closed forms: Fibonacci's $x/(1-x-x^2)$ splits into two geometric series. [[book:MCS:751|MCS §16.3 (p. 743)]] does this in detail. To jump far along such a recurrence, use matrix powers as in [[ALG-01]].

### A second picture: two dice

> [!picture] A table of sums
> Roll two dice and write every sum in a 6 by 6 grid. Each square is one choice from the first die and one from the second.
>
> | At the table | With series |
> |---|---|
> | one die | the polynomial $x + x^2 + \cdots + x^6$ |
> | the grid of squares | every term of the product |
> | the squares on one diagonal | one coefficient |
> | how many squares show 7 | the coefficient of $x^7$, which is 6 |
>
> **Where the picture breaks:** a grid shows two factors. With a hundred factors you cannot draw it, and the DP array does the bookkeeping instead.

### The connected-graph recurrence by hand

All graphs number $h = 1, 2, 8, 64$ for 1 to 4 vertices. Start with $d_1 = 1$. Then $d_2 = 2 - 1 \cdot 1 \cdot h_1 = 1$. For three vertices subtract the graphs where vertex 1 lies in a piece of size 1 or 2:

$$d_3 = 8 - \binom{2}{0} d_1 h_2 - \binom{2}{1} d_2 h_1 = 8 - 2 - 2 = 4.$$

In words: from all 8 graphs, remove 2 where vertex 1 is alone and 2 where it has one partner. Four remain: three paths and one triangle. The same step gives $d_4 = 38$.

Read the subtraction as a partition of the **bad** graphs. Each disconnected graph has one piece holding vertex 1, so it is removed exactly once. Using an arbitrary piece would remove some graphs twice.

### What it costs

One factor is $O(S)$, so $m$ factors are $O(mS)$. The connected-graph DP is $O(n^2)$. Multiplying two general series of length $S$ costs $O(S^2)$ directly, or $O(S \log S)$ with the NTT. That faster method, and series inverses and logarithms, belong to the FFT and NTT articles.

### Worked example: how fast do the coefficients grow?

The function tells you the size of its coefficients, even without a formula for them. Look for the **smallest** number $r$ at which the function breaks down, for instance because a denominator becomes 0. Then the coefficients grow about like $(1/r)^n$.

- $1/(1 - x - x^2)$ breaks down at $x = 0.618\ldots$, so the Fibonacci numbers grow like $1.618^n$.
- For the Catalan numbers the function contains $\sqrt{1 - 4x}$. It breaks down at $x = 1/4$, so they grow like $4^n$. The square root brings a further factor $n^{-3/2}$. For $n = 20$ the estimate $4^n / (n^{3/2}\sqrt{\pi})$ gives $6.94 \cdot 10^9$; the true value is $6.56 \cdot 10^9$.
- For the partitions the first point is $x = 1$, but with infinitely many factors. The numbers grow like $e^{\pi\sqrt{2n/3}} / (4n\sqrt{3})$. For $n = 100$ this gives about 199 million, and the true value is 190,569,292.

For a contest this answers one question: is a list of all objects possible or not?

### Where the picture breaks

The method assumes the choices are **independent** and the totals add. A rule such as "coin 5 only if coin 2 was used" is not a product. It needs a wider DP state: in series terms, a sum of two products.

### Mistakes and misconceptions

> [!watch] Upward loop for a 0/1 item
> For weight 2 up to total 4 it gives 1, 0, 1, 0, 1 instead of 1, 0, 1, 0, 0.

> [!watch] Downward loop when removing
> From subsets of 1, 2, 3, removing weight 1 downward gives $-1$ in one cell. Upward gives 1, 0, 1, 1, 0, 1.

> [!watch] Swapping the two loops
> For the coins 1 and 2 and the sum 4 there are 3 selections: `1111`, `112`, `22`. If the loop over the sums is outside, you get 5, because `112`, `121` and `211` count separately. Coins outside for selections, sums outside for sequences.

> [!watch] Binomial with the wrong argument
> Using $\binom{m}{k}$ for the connected DP gives $1, 0, -1, 4$. A negative count is the warning.

> [!watch] Forgetting the modulus after subtracting
> When you take a coin out again, `ways[s] - ways[s - w]` can be negative, although the true number is positive. All later entries are built on it. Write `(x - y + MOD) % MOD`.

> [!watch] Taking an item out of a maximum
> Sums can be undone by subtracting. A maximum forgets: if 7 beats 5, nothing tells you later that the 5 was there. A knapsack with `max` cannot be "divided". Compute it without the item, from the left and from the right.

> [!watch] Ordinary products for labelled things
> How many words of length 2 use the letters a and b? Four. If you multiply `1 + x + x²` with itself, the coefficient of `x²` is 3, because it counts only **how many** of each. For labelled places the binomial must go into the product.

### Check yourself

**1. Compute.** Coefficient of $x^3$ in $(1+x)(1+x^2)(1+x^3)$?

<details class="answer">
<summary>Two ways to make 3</summary>

2: the weight 3 alone, or 1 and 2.

</details>

**2. Predict.** How many ways to make 5 with coins 2 and 4, unlimited?

<details class="answer">
<summary>Parity</summary>

0. Both coins are even, so every sum is even.

</details>

**3. Explain.** Why is it safe to cut all polynomials at degree $S$?

<details class="answer">
<summary>Exponents only rise</summary>

A term above $S$ can only produce terms above $S$.

</details>

**4. Find the bug.** A bounded knapsack loops `s` downward with `dp[s] -= dp[s - w]`.

<details class="answer">
<summary>Which values</summary>

That multiplies by $1 - x^w$ instead of dividing by it. The divide step must go upward with `+=`.

</details>

**5. What changes if** pieces must have odd size?

<details class="answer">
<summary>Zero the even ones</summary>

Set `d_k = 0` for even `k` in the exponential recurrence. `d_k` counts the pieces of size `k`; a size that is not allowed has none.

</details>

**6. Which technique?** "Count labelled graphs with no isolated vertex."

<details class="answer">
<summary>Pieces of size at least 2</summary>

The exponential formula with `d_1 = 0`: an isolated vertex is a connected piece of size 1. Inclusion–exclusion over the isolated vertices gives the same numbers.

</details>

**7. Explain it back.** Why can coin types be processed in any order?

<details class="answer">
<summary>Commutative product</summary>

Each coin type is one factor, and the table is the product of all factors. The order of factors does not change a product, so it does not change the table.

</details>

**Change one thing.** Make the coins unlimited: types 1, 2, 3 to make 8. The answer is 10. With the limits above it was 1.

### Book shelf for this lesson

[[book:GFO:78|GFO ch. 3 (pp. 73–102)]] is the exponential formula in full, with trees, permutations and money changing. [[book:MCS:743|MCS ch. 16 (p. 735)]] starts from the beginning with donuts and fruit. Lagrange inversion and Schur's theorem on large totals go to the reference shelf.
