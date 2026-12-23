---
id: ALG-05.02
title: "Logarithm and exponential of a series"
level: L7
hard: true
prereqs: [ALG-05.01]
cues: ["log of a power series", "exp of a power series", "exponential formula", "count connected structures", "subset sum counting with many items", "sets of pieces"]
---

> [!story] The club that only admits connected maps
> A map club counts road networks between $n$ named towns where every town can be reached from every other. With $n$ towns there are $2^{n(n-1)/2}$ networks in total. How many are connected, for every $n$ up to 100,000?
>
> [[CMB-05.08]] subtracts the bad ones one size at a time, which is $O(n^2)$. At $n = 10^5$ that is about $5 \cdot 10^9$ operations. We want the whole list at once.

The key fact is short. **All networks are sets of connected networks.** In series language that says $H = e^D$, so $D = \log H$. If we can take a logarithm of a series quickly, the problem is finished.

### The picture: a currency desk

> [!picture] Two desks at a money changer
> One desk handles products, the other handles sums. The log desk turns a product into a sum. The exp desk turns a sum back into a product.
>
> | At the desks | With series |
> |---|---|
> | a product of many factors | $\prod_k F_k$ |
> | changing money at the log desk | $\log$ |
> | the same value as a list of additions | $\sum_k \log F_k$ |
> | changing back | $\exp$ |
> | the desk only accepts whole notes | only works when the constant term is 1 (log) or 0 (exp) |
>
> **Where the picture breaks.** Money conversion is instant and exact at any amount. Here both desks are truncated to the first $n$ terms, and each needs a transform.

### A second picture: pieces in a box

> [!picture] A toy box
> Think of connected models in a box. A display is any collection of models, and the order in which you pulled them out does not matter.
>
> | In the toy box | With series |
> |---|---|
> | one connected model on $k$ labelled bricks | $d_k x^k / k!$ |
> | two models in order | $D(x)^2$ |
> | forgetting which came first | divide by $2!$ |
> | a display of any number of models | $1 + D + D^2/2! + \cdots = e^D$ |
>
> **Where the picture breaks:** identical unlabelled models cannot be told apart by dividing by $k!$. Then the formula becomes $\exp(\sum_k D(x^k)/k)$.

### The idea in plain words

The exponential of $D$ is the series $1 + D + D^2/2 + D^3/6 + \cdots$. The logarithm undoes it. For series whose constant term is 0 or 1 respectively, both are well defined, because only finitely many terms reach any one power of $x$.

The calculus rule $(\log A)' = A'/A$ gives an algorithm at once. Differentiate $A$, divide by $A$ with the inverse from [[ALG-05.01]], then integrate.

![Connected pieces on the left and all structures on the right, with exp and log arrows.](img/02.svg)

{{code: ALG-05/series.hpp region=calculus}}

{{code: ALG-05/series.hpp region=log}}

> [!pause] Predict
> Why must $A(0) = 1$ and not merely nonzero?
>
> <details class="answer">
> <summary>What would the constant be?</summary>
>
> $\log$ of a constant other than 1 is not a residue modulo $p$ in general. The derivative trick would silently drop it, so the answer would be the log of $A / A(0)$.
>
> </details>

### A tiny example by hand

Here are all labelled graphs for $n = 0$ to 6, their exponential coefficients, and the logarithm.

{{trace: ALG-05/02.trace.md}}

Read row $n = 4$. There are 64 graphs, so the coefficient is $64/24 = 8/3$. The logarithm has coefficient $19/12$, and $19/12 \cdot 24 = 38$. So 38 graphs on four named towns are connected. The count matches the brute force of [[CMB-05.08]].

### Why a product becomes a sum

It is worth seeing why $\log(FG) = \log F + \log G$ holds for series, because the knapsack example depends on it. Take derivatives. The left side gives $(FG)'/(FG) = (F'G + FG')/(FG)$. That splits into $F'/F + G'/G$, the derivative of the right side. Both sides have constant term 0 when $F(0) = G(0) = 1$. Two series with equal derivatives and equal constant terms are equal. The same argument gives $\log(A^k) = k \log A$, which the next lesson uses.

Note what the argument did not need. No convergence, no real numbers, only the product rule and division by $1, 2, 3, \ldots$, which the field allows.

#### The logarithm you will meet most

Two identities are worth knowing by heart. The first is $\log \frac{1}{1-x} = x + \frac{x^2}{2} + \frac{x^3}{3} + \cdots$. The second is $\log(1+x) = x - \frac{x^2}{2} + \frac{x^3}{3} - \cdots$. Both are the integral of a geometric series. With $x^w$ in place of $x$ they are exactly the factors of the two knapsacks.

### Exp: Newton again

The exponential has no formula like $A'/A$. We solve $\log B = F$ by Newton's method. For $g(B) = \log B - F$ the tangent step is
$$B \leftarrow B\,(1 + F - \log B).$$
In words: see how far $B$'s logarithm is from the target, and multiply by one plus that gap.

{{code: ALG-05/series.hpp region=exp}}

For teaching, here is the $O(n^2)$ version, which the brute force uses. From $B = e^F$ we get $B' = F' B$. Matching the coefficient of $x^{i-1}$ on each side gives $i\,b_i = \sum_{k=1}^{i} k f_k b_{i-k}$. The same line solved for $f_i$ is the slow logarithm.

{{code: ALG-05/slow.hpp region=slow-logexp}}

#### Watching exp grow

Take $F = x$, whose exponential is $1 + x + x^2/2 + x^3/6 + \cdots$. Start with $B = 1$.

In pass one, $\log B = 0$, so the gap is $x$. Then $B = 1 \cdot (1 + x) = 1 + x$, right up to $x^1$.

In pass two, $\log(1+x) = x - x^2/2 + x^3/3$. The gap $F - \log B$ is $x^2/2 - x^3/3$. Multiplying $(1+x)(1 + x^2/2 - x^3/3)$ and cutting after $x^3$ gives $1 + x + x^2/2 + x^3/6$. All four terms are now right.

Notice the pattern from the inverse. The gap started at $x^2$, exactly where the old answer stopped being right.

### Why it works

> [!why] One sentence
> Each pass squares the gap between $\log B$ and $F$.

**Claim.** If $B = e^F \pmod{x^\ell}$ then the new $B$ equals $e^F \pmod{x^{2\ell}}$.

**Step.** Write $B = e^F e^{-G}$, where $G = F - \log B$ starts at $x^\ell$. The update multiplies by $1 + G$. So the new $B$ is $e^F e^{-G}(1 + G)$.

**Why that is close.** $e^{-G}(1+G) = (1 - G + G^2/2 - \cdots)(1 + G) = 1 - G^2/2 + \cdots$. Every term after the 1 has at least two copies of $G$, so it starts at $x^{2\ell}$.

**Base case.** $B = 1$ is right modulo $x^1$, since $F(0) = 0$.

**About log.** $\log A$ is right because $(\log A)' = A'/A$ holds for formal series, and the constant term of $\log A$ is 0 for $A(0)=1$.

> [!pause] Recap
> What does one pass need? A logarithm, which needs an inverse, which needs Newton passes. How much does that cost in total?
>
> <details class="answer">
> <summary>Geometric sum</summary>
>
> Still $O(n \log n)$, because sizes halve each step back.
>
> </details>

### What it costs

Both are $O(n \log n)$. The constants differ: at $n = 100{,}000$ this machine took 0.127 seconds for log and 0.260 seconds for exp. Memory is a few arrays of length $2n$.

The integral divides by $1, 2, \ldots, n$. That is fine modulo 998244353 while $n$ is below the modulus.

### Worked example: connected networks

Put $h_n = 2^{n(n-1)/2} \bmod p$. Set $H = \sum h_n x^n / n!$. Then $D = \log H$, and $d_n = n!\,[x^n] D$. The exponent $n(n-1)/2$ is huge, and Fermat lets us compute the power directly, since the modulus is prime.

The trace above did exactly this. The whole program is: build $H$, call `series_log`, multiply each coefficient by $n!$.

### Example problem E1: subsets that reach each total

> **Problem.** You have $m \le 100{,}000$ weights, repeats allowed. For every total $s$ from 0 to $S \le 100{,}000$, count the subsets (by position) summing to $s$.

**First attempt.** A 0/1 knapsack: $O(mS) = 10^{10}$.

**Observation.** The answer is $\prod_i (1 + x^{w_i})$. A product of many factors is a case for the log desk:
$$\log(1 + x^w) = x^w - \frac{x^{2w}}{2} + \frac{x^{3w}}{3} - \cdots$$
Group equal weights. If weight $w$ occurs $c_w$ times, add $c_w (-1)^{k+1}/k$ to the coefficient of $x^{wk}$ for each multiple. The inner loop runs $S/w$ times, so all weights together cost about $S \ln S$. Then call `series_exp`.

**Check on a small input.** Two weights of 2 and $S = 6$. The method gives 1, 0, 2, 0, 1, 0, 0, which is right. Dropping the alternating sign gives 1, 0, 2, 0, 3, 0, 4, the counts for unlimited repeats.

So the two signs are the two knapsacks. With $+$ everywhere you get $1/(1 - x^w)$ per item, with alternating signs $1 + x^w$.

#### A short variation: multisets

"Choose any number of copies of each kind" has factor $1/(1-x^w)$, whose log is $\sum_k x^{wk}/k$. Same code, no sign. Unlabelled trees and partitions use this form.

### Example problem E2: seating cycles

> **Problem.** Count the permutations of $n$ labelled people, as a set of circular tables, where every table holds an odd number of people. Answer for all $n$ up to $10^5$.

**Model.** A permutation is a set of cycles. A labelled cycle on $k$ people can be arranged in $(k-1)!$ ways. So the piece series is $\sum_{k \text{ odd}} (k-1)! \, x^k / k! = \sum_{k \text{ odd}} x^k / k$.

**Solve.** Apply `series_exp` to that series, then multiply coefficient $n$ by $n!$. The piece coefficients are inverses of odd numbers, and zero at even places.

**Check by hand.** For $n = 1$ there is one table of one. For $n = 2$ there are two tables of one, so 1. For $n = 3$ there are three tables of one (1 way) or one table of three (2 ways), so 3. The exponential gives $1, 1, 3$ in those places.

The same shape answers "no table of size 1" (start the sum at 2) and "all tables even". Restricting pieces is free: drop coefficients before the exp.

#### When to prefer the DP

For $n$ up to about 5,000, the $O(n^2)$ recurrence "split off the piece holding item 1" is shorter and needs no transforms. The series method earns its keep above that. The two should agree on small inputs, which is a good test to write first.

### What it cannot do

It needs a full list of terms in advance, like the inverse. It works over a field where $1, \ldots, n$ have inverses, so a composite modulus or a modulus smaller than $n$ breaks it. Use the three-prime trick of ALG-04 for the products. The division by $k$ itself still needs care.

### Worked example: arrangements that undo themselves

In how many ways can $n$ people be left alone or put into pairs? The connected pieces are a single person or a pair, so $D = x + x^2/2$. The exponential gives, after multiplying by $n!$, the numbers 1, 1, 2, 4, 10, 26, 76.

Check without series: person $n$ stays alone, or chooses one of $n-1$ partners. So $a_n = a_{n-1} + (n-1)\,a_{n-2}$. For $n = 4$: $4 + 3 \cdot 2 = 10$. ✓ The derivative rule $B' = D'B$ is exactly this recurrence, since $D' = 1 + x$.

### Mistakes and misconceptions

> [!watch] Calling log on a constant term that is not 1
> $\log(2+2x)$ prints the log of $1+x$: 0, 1, 499122176, 332748118. No error appears.

> [!watch] Calling exp on a nonzero constant term
> The loop doubles a constant each pass. $\exp(1)$ to four terms prints 4, 0, 0, 0.

> [!watch] Forgetting the "1 +" in the update
> Using $B(F - \log B)$ gives 0, 0, 0, 1, 0 for $e^x$, where 1, 1, 1/2, 1/6, 1/24 is right.

> [!watch] Trusting log B only up to the old length
> If `series_log(b, len)` is used in the pass, the gap above $\ell$ is invented. For $e^x$ with six terms, the last two come out as 665496235 and 0.

> [!watch] An off-by-one in the integral
> Dividing by $i$ where $i + 1$ is needed gives $\log(1+x)$ as 0, 1, 998244352, 499122177. The right line is 0, 1, 499122176, 332748118.

> [!watch] Plus signs everywhere in the knapsack
> For one item of weight 1 that may be used once, the series is $1 + x$, and its logarithm is $x - x^2/2 + x^3/3 - \cdots$. With only plus signs you get the logarithm of $1/(1-x)$, which allows the item any number of times. Read "once" or "unlimited" first.

> [!watch] Forgetting to multiply by $n!$
> The log gives $d_n / n!$. The connected count for four towns is $19/12$ times 24, not $19/12$.

### Check yourself

**1. Compute.** The first three terms of $\exp(x^2)$.

<details class="answer">
<summary>Substitute</summary>

1, 0, 1. The series is $1 + x^2 + \cdots$, without any odd power.

</details>

**2. Predict.** Log of $1/(1-x)$, first four terms.

<details class="answer">
<summary>Integrate 1/(1-x)</summary>

0, 1, 1/2, 1/3. The derivative of the log is $1/(1-x) = 1 + x + x^2 + \cdots$, and integrating gives $x + x^2/2 + x^3/3$.

</details>

**3. True or false.** $\exp(\log A) = A$ for every series with $A(0) = 1$.

<details class="answer">
<summary>Formal inverses</summary>

True, up to the number of terms you keep. The two undo each other.

</details>

**4. What changes if** pieces must have even size?

<details class="answer">
<summary>Zero them out</summary>

Set the odd coefficients of $D$ to zero, and then call `series_exp` as before.

</details>

**5. Which technique?** "Count forests of labelled rooted trees."

<details class="answer">
<summary>Sets of trees</summary>

The exponential formula: a forest is a set of trees, so take $\exp$ of the series for trees.

</details>

**6. Find the bug.** A solver computes $\log A$ by dividing $A'$ by $A$ truncated to one term.

<details class="answer">
<summary>How much is needed</summary>

The quotient needs the same number of terms as the result.

</details>

**7. Explain it back.** Why does the factor $1/k!$ appear in $e^D$?

<details class="answer">
<summary>Order of pieces</summary>

In $D^k$ the $k$ pieces have an order. A set has none, and it appears once for each of its $k!$ orders.

</details>

**Change one thing.** Count permutations made of cycles of length at most 2. Set $D = x + x^2/2$. The exponential is 1, 1, 1, 2/3, $\ldots$, so there are $1, 1, 2, 4, 10$ such permutations for $n = 0 \ldots 4$.

### Book shelf for this lesson

[[book:GFO:78|GFO ch. 3 (pp. 73–102)]] is the exponential formula in full, with cycle types and trees. [[book:CM:364|CM §7.3 (p. 351)]] solves recurrences this way. [[book:ARN:642|ARN §32.3 (p. 630)]] gives the logarithm and exponential of a power series with a different iteration.
