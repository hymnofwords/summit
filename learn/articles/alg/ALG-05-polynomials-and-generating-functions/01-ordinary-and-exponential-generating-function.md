---
id: ALG-05.01
title: "Generating functions as models, and the inverse of a series"
level: L7
hard: true
prereqs: [DP-08]
cues: ["generating function", "ordinary generating function", "exponential generating function", "series inverse", "Newton iteration", "count sequences of blocks", "binomial convolution"]
---

> [!story] A wall of tiles
> A tiler has strips of many lengths. A strip of length 1 comes in 3 colours, length 4 in 2 colours, and so on. In how many ways can a wall of length $n$ be laid, left to right, for **every** $n$ up to 100,000?
>
> The obvious DP is $f_n = \sum_k c_k f_{n-k}$. It costs about $n^2/2 = 5 \cdot 10^9$ steps. On the machine used for this article, the same amount of work for a plain series inverse of length 100,000 took 6.7 seconds. The fast method took 0.1 seconds.

The way out is to stop looking at one $f_n$ at a time. Treat the whole list as **one object**, and do algebra on it.

### The picture: a clothesline

[[CMB-05.08]] hung the counts of a knapsack on a clothesline. Keep that picture and add one more move.

> [!picture] A sequence on a clothesline
> Wilf calls a generating function a clothesline: peg $n$ holds the number $f_n$. The line is one thing you can pick up, add to another, or multiply.
>
> | On the line | In the algebra |
> |---|---|
> | peg $n$ | the power $x^n$ |
> | what hangs on peg $n$ | the coefficient $f_n$ |
> | two lines, lay one after the other | multiply them |
> | "any number of strips in a row" | $1/(1-C(x))$ |
> | only the first 100,000 pegs matter | keep terms below $x^{100000}$ |

**Where the picture breaks.** Real pegs are independent. Multiplying two lines adds every pair of peg numbers, so one new peg collects many old ones. That is a convolution.

### The idea in plain words

Write a sequence as a power series $F(x) = f_0 + f_1 x + f_2 x^2 + \cdots$. The letter $x$ is only a label for the peg number. You never put a value into it. So questions about convergence do not arise. Books call such a series **formal**.

Now the tiling rule becomes one line. A wall is empty, or it is one first strip followed by a wall. So $F = 1 + C F$, where $C(x) = \sum_k c_k x^k$ lists the strips. Solving gives $F = 1/(1 - C)$. The whole problem is now "find the first $n$ terms of the inverse of a known series".

> [!booknote] Formal means formal
> [[book:GFO:36|GFO §2.1 (p. 31)]] shows that the rules of algebra hold for series that converge nowhere, such as $\sum n!\,x^n$. [[book:MCS:759|MCS §16.5 (p. 751)]] builds the ring of series from sequences and convolution.

### Which kind of line: ordinary or exponential

There are two standard ways to hang a sequence.

The **ordinary** generating function (OGF) is $\sum a_n x^n$. Its product counts ways of splitting a size into two ordered parts: $c_n = \sum_k a_k b_{n-k}$. Use it when the two parts sit side by side and have no names. Tiles in a row are like that.

The **exponential** generating function (EGF) is $\sum a_n x^n / n!$. Now the product gives
$$c_n = \sum_k \binom{n}{k} a_k b_{n-k}.$$
In words: choose **which** $k$ of the $n$ labelled items go to the first part, then fill each part. Use it when items carry names, such as people, or positions in a word chosen from several letters.

> [!picture] Name badges at a table
> Picture $n$ guests with name badges being split between two rooms. Each room has its own way of arranging whoever arrives.
>
> | In the hotel | In the series |
> |---|---|
> | $n$ named guests | size $n$ |
> | choosing who goes to room one | the binomial $\binom{n}{k}$ |
> | arrangements inside a room | $a_k$ and $b_{n-k}$ |
> | dividing by $n!$ first | makes the binomial appear on its own |
>
> **Where the picture breaks:** if the guests are identical, there is nothing to choose, and the $\binom{n}{k}$ must go. That is exactly the ordinary case.

Why does dividing by $n!$ work? Multiply the two exponential series. The term $x^n$ collects $a_k b_{n-k} / (k!\,(n-k)!)$. Multiply by $n!$ to read off the count, and the fraction becomes $\binom{n}{k}$. [[book:CM:377|CM §7.6 (p. 364)]] calls this the binomial convolution, and [[book:GFO:44|GFO §2.3 (p. 39)]] gives the rules.

#### A second example: words with letter limits

How many words of length $n$ use the letters A and B, with at most one A? Each letter has its own exponential series: A gives $1 + x$, B gives $e^x = 1 + x + x^2/2 + \cdots$. A word interleaves positions, so the parts are labelled by position. Multiply: $(1+x)e^x$. The coefficient of $x^n/n!$ is $n + 1$: one word with no A, and $n$ words with the A in one of $n$ places. An ordinary product would give 2 instead, because it would not choose positions.

> [!pause] Predict
> What is the exponential series for a letter that must appear an even number of times?
>
> <details class="answer">
> <summary>Keep every other term</summary>
>
> $1 + x^2/2! + x^4/4! + \cdots$, which is $(e^x + e^{-x})/2$.
>
> </details>

### The hard part: inverting a series

Slow down here. Given $A$ with $A(0) \ne 0$, we want $B$ with $A B = 1$. Term by term, $b_i$ comes from the earlier ones:

{{code: ALG-05/slow.hpp region=slow-inverse}}

That is $O(n^2)$. **Newton's method** does better by doubling the number of correct terms each pass.

> [!picture] Developing a photograph
> Each bath makes the picture sharper over twice as much of the paper. The first bath reveals one strip, the next two, then four.
>
> | In the darkroom | In the pass |
> |---|---|
> | the sharp strip | the first $\ell$ terms of $B$ that are right |
> | one more bath | one Newton step |
> | the sharp strip doubles | the first $2\ell$ terms are right |
> | the whole sheet | all $n$ terms |
>
> **Where the picture breaks:** a photograph can be left in too long. Here extra passes cost time but never damage earlier terms.

The step is $B \leftarrow B\,(2 - A B)$, cut after $2\ell$ terms.

![Four rows of eight cells. The correct cells double from one to eight.](img/01.svg)

#### A tiny example by hand

Take $A = 1 - x - x^2$. Its inverse is the Fibonacci series. The program started with $b = 1$, which is right modulo $x$.

{{trace: ALG-05/01.trace.md}}

Read pass 3. The product $A B$ has zeros in places 1 to 3, because $B$ was right there. All the error sits from place 4 onwards. Correcting it costs one more multiplication.

### Why it works

> [!why] One sentence
> Each step squares the error, so an error that starts at $x^\ell$ moves to $x^{2\ell}$.

**What is being proved.** If $A B = 1 \pmod{x^\ell}$ and $B' = B(2 - AB)$, then $A B' = 1 \pmod{x^{2\ell}}$.

**Base case.** $B = 1/a_0$ is right modulo $x^1$.

**Step.** Write $AB = 1 + x^\ell E$ for some series $E$. Then
$$A B' = AB (2 - AB) = (1 + x^\ell E)(1 - x^\ell E) = 1 - x^{2\ell} E^2.$$
The last term starts at $x^{2\ell}$. So $B'$ is right modulo $x^{2\ell}$.

**End.** The length doubles until it reaches $n$, then we cut to $n$ terms. Terms below $x^n$ never depend on the terms we cut away, because exponents only add.

**Check on the example.** In pass 2 the old $B = 1 + x$ gives $AB = 1 + 0x - 2x^2 - x^3$, so $E = -2 - x$ and $\ell = 2$. The new product has error $-x^4 E^2$, which starts at $x^4$, as pass 3 shows.

It is Newton's method in the usual sense: solve $g(B) = 1/B - A = 0$. The tangent step $B - g(B)/g'(B)$ simplifies to $B(2 - AB)$.

> [!pause] Recap
> Right modulo $x^\ell$, one step, right modulo $x^{2\ell}$. Where does the new error start if $\ell = 8$?
>
> <details class="answer">
> <summary>Double it</summary>
>
> At $x^{16}$, since the error is $x^{16} E^2$.
>
> </details>

### The precise version

```pseudo
B ← [1 / a_0]
len ← 1
while len < n:
    T ← (first 2·len terms of A) · B, cut to 2·len terms
    B ← B · (2 − T), cut to 2·len terms
    len ← 2·len
return first n terms of B
```

The multiplications use the number theoretic transform modulo 998244353, from [[ALG-04.05]]. The code here carries its own small copy, so this article does not depend on the other one.

{{code: ALG-05/series.hpp region=field}}

{{code: ALG-05/series.hpp region=inverse}}

### What it costs

A step at length $2\ell$ costs a constant number of transforms of size about $4\ell$. So the whole run costs $T(n) = T(n/2) + O(n \log n)$, which is $O(n \log n)$. The geometric sum of the sizes means the last pass dominates.

All values stay below MOD, so a 64-bit product is enough inside each multiplication. The transform size must not exceed $2^{23}$. For $n$ near $10^6$ that is still safe.

Two numbers from this machine, at $n = 100{,}000$: the doubling inverse took 0.105 seconds and the term-by-term inverse 6.709 seconds. Both printed the same last coefficient.

### Example problem E1: the tiled wall

> **Problem.** There are $m$ strip types. Type $i$ has length $\ell_i$ and $c_i$ colours. For each $n$ from 1 to $N$, count the walls of length $n$ laid left to right, modulo 998244353. Here $N, m \le 100{,}000$.

**First attempt.** The DP over the last strip: $O(N m)$, up to $10^{10}$.

**Observation.** The DP is the statement $F = 1 + C F$. So $F = (1 - C)^{-1}$.

**Code.** Build $1 - C$ as a polynomial: coefficient 0 is 1, coefficient $\ell$ is minus the colours of length $\ell$, summed if two types share a length. Invert to $N+1$ terms and drop the first.

**Check by hand.** With one colour of length 1 and one of length 2, $C = x + x^2$. Then $1/(1 - x - x^2)$ gives 1, 1, 2, 3, 5: the Fibonacci walls. The assignment's first task asks you to write it.

#### The same inverse in other places

Any rule of the form "a thing is empty, or a first piece followed by a thing" gives $1/(1-C)$. Ordered trips made of hops, ways to order coins, and compositions of an integer all fit. A recurrence $f_n = \sum_k c_k f_{n-k}$ with constant coefficients also fits, with a numerator for the start values: $F = P / (1 - C)$. This is the bridge to [[ALG-01]] and to the last two lessons.

### Example: picking out every third term

"How many ways are there to choose a number of things that is divisible by 3?" In the language of this section you want the sum of every third coefficient of a series `F(x)`. For the sum of **all** coefficients you insert `x = 1`. For the even ones there is a well-known trick: `(F(1) + F(-1)) / 2`, because `(-1)^k` is `+1` for even `k` and `-1` for odd `k`.

For 3 you need a number `w` with `w³ = 1` and `w ≠ 1`. Then `1 + w^k + w^{2k}` equals 3 if 3 divides `k`, and 0 otherwise. So

$$\sum_{3 \mid k} f_k = \frac{F(1) + F(w) + F(w^2)}{3}.$$

This is called the **roots of unity filter**. For subsets of 20 things, `F(x) = (1 + x)^{20}`. Since `1 + w = -w²`, the three values are `2^{20}`, `w^{40} = w` and `w^{20} = w²`. As `w + w² = -1`, the result is `(1048576 - 1)/3 = 349525` ✓.

In a program, `w` can be a number modulo a prime `p`, if 3 divides `p - 1`: take `w = g^{(p-1)/3}` with a primitive root `g` ([[NT-07.03]]). For another remainder `r`, multiply the term for `w^j` by `w^{-jr}`. Use the filter when `F` can be evaluated quickly, as a power or a product, but has far too many coefficients to list. For a small modulus `m` and a large exponent you can also multiply polynomials with wrap-around, `x^m = 1`, and binary exponentiation.

### What it cannot do

It needs $A(0) \ne 0$. Modulo a prime that means the constant term is not a multiple of the modulus. If $A(0) = 0$ there is no inverse, because every product $A B$ has constant term 0. If you meet $x^s$ times a good series, factor the $x^s$ out and handle the shift yourself.

It also needs every coefficient at once. If $c_k$ is only revealed while you compute, you need an **online** convolution, a divide-and-conquer trick beyond this lesson.

### Mistakes and misconceptions

> [!watch] Cutting at the old length
> Cutting the new $B$ to $\ell$ instead of $2\ell$ freezes the progress. For Fibonacci with 6 terms the output is 1 1 2 3 0 0.

> [!watch] Forgetting the "2 minus"
> Using $B(AB)$ gives 998244352, 7, 998244335 and so on, where 1, 1, 2 is right.

> [!watch] Inverting a series with constant term 0
> The function inverts 0 to 0 and prints all zeros. It does not fail. Test the constant term first.

> [!watch] Transform too short
> With two length-40 polynomials of ones, the true coefficients 0, 39 and 70 are 1, 40 and 9. A transform half as long prints 16, 40 and 0: the top wraps round onto the bottom.

> [!watch] Using an ordinary product for labelled parts
> Words over A and B with at most one A: of length 2 there are 3, namely BB, AB and BA. The ordinary product of $1+x$ and $1+x+x^2+\cdots$ gives 2, because it never chooses a position. Divide by factorials first.

> [!watch] Writing -1 into the array
> A coefficient of $-1$ must be stored as 998244352. If you leave -1, the products in the transform stay negative, and C++ gives negative remainders for them. Some coefficients come out as "right minus the modulus", others are wrong. Add the modulus when you build the array.

> [!watch] Cutting $A$ too early
> The step needs the first $2\ell$ terms of $A$. Feeding only $\ell$ leaves the error where it was.

### Check yourself

**1. Compute.** Give the first four terms of $1/(1 - 2x)$.

<details class="answer">
<summary>Geometric series</summary>

1, 2, 4, 8: each term is twice the one before.

</details>

**2. Predict.** How many passes to reach 1,000 terms from 1?

<details class="answer">
<summary>Count the doublings</summary>

Ten. Each pass doubles the number of correct terms, and $2^{10} = 1024$.

</details>

**3. True or false.** A series with constant term 0 has an inverse.

<details class="answer">
<summary>Look at the constant term</summary>

False. The constant term of $AB$ is $a_0 b_0$. With $a_0 = 0$ it is 0, but it would have to be 1.

</details>

**4. What changes if** the strips may be swapped so order does not matter?

<details class="answer">
<summary>Multisets, not sequences</summary>

The factor is then $\prod_k (1 - x^{\ell_k})^{-c_k}$, one factor per kind. It is computed with log and exp in the next lesson.

</details>

**5. Which kind?** "Seat $n$ named children on benches, each bench an ordered row."

<details class="answer">
<summary>Names matter</summary>

Exponential. The children have names, so splitting them between benches needs the binomial.

</details>

**6. Find the bug.** A solver computes $B \leftarrow 2B - AB^2$ but cuts $AB^2$ to $\ell$ terms.

<details class="answer">
<summary>Where the news lives</summary>

The step should find the terms $\ell$ to $2\ell - 1$, and these are cut away. Nothing new is learned. Cut to $2\ell$ terms.

</details>

**7. Explain it back.** Why is the total cost not $\log n$ times $n \log n$?

<details class="answer">
<summary>A shrinking sum</summary>

The sizes halve as you go back, so their costs add up to at most about twice the last one.

</details>

**Change one thing.** Require the first strip to have length at least 2. Let $C_2$ list only those strips. The answer is $H = 1 + C_2 F$, where $F$ is the series for all walls. One extra multiplication does it.

### Book shelf for this lesson

[[book:GFO:36|GFO ch. 2 (pp. 31–72)]] for both kinds of series and their rules. [[book:CM:343|CM §7.2 (p. 330)]] for the basic moves. [[book:SHP:483|SHP ch. 17 (p. 465)]] for polynomial arithmetic over a field, where the doubling inverse is an exercise. [[book:MCS:743|MCS ch. 16 (p. 735)]] starts gently.
