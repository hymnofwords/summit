---
id: ALG-05.04
title: "Lagrange interpolation and Berlekamp–Massey"
level: L7
hard: true
prereqs: [ALG-05.03]
cues: ["Lagrange interpolation", "Berlekamp–Massey", "find a linear recurrence", "polynomial through points", "sum of powers", "guess the recurrence"]
---

> [!story] Two different detectives
> A museum logs the number of visitors to a puzzle room. The first detective knows the daily count follows a **polynomial** of low degree, and has the first few days. The second knows it follows some **linear recurrence**, but not which. Both want day $10^{18}$.
>
> Each needs to rebuild a hidden rule from a handful of numbers. The first rule is rebuilt by Lagrange. The second is found by Berlekamp and Massey.

### Part one: a polynomial through points

Given $n$ points with different $x$ values, exactly one polynomial of degree below $n$ passes through them. To get its value at a new $x$, give each point its own **stencil**.

> [!picture] A choir of soloists
> Each singer has one note to hit at their own time and must stay silent at the others' times. The song is the sum of all the singers, each as loud as the value they stand for.
>
> | In the choir | In the formula |
> |---|---|
> | singer $i$ | basis polynomial $L_i$ |
> | silent at time $x_j$ | factor $(x - x_j)$ |
> | loud at exactly 1 at own time | division by $\prod_{j \ne i}(x_i - x_j)$ |
> | the loudness chosen for this singer | $y_i$ |
> | the whole song | $\sum_i y_i L_i(x)$ |
>
> **Where the picture breaks:** real singers cannot be louder than 1 between their times. A basis polynomial can swing far above 1 or below 0 between the points.

$$f(x) = \sum_i y_i \prod_{j \ne i} \frac{x - x_j}{x_i - x_j}.$$
In words: build one polynomial that is 1 at point $i$ and 0 at all other points, scale it by $y_i$, and add them.

![Three curves. Each equals 1 at one point and 0 at the other two.](img/04.svg)

{{code: ALG-05/interp.hpp region=any-points}}

#### The special case that makes it fast

When the points are $0, 1, \ldots, n-1$, the products become factorials. The bottom for point $i$ is $i!\,(n-1-i)!\,(-1)^{n-1-i}$. The top is the product of $(x-j)$ for $j < i$ times that for $j > i$. Keep a running product from the left and an array from the right. No division by $x - j$ is needed, so $x$ may equal a sample point.

{{code: ALG-05/interp.hpp region=consecutive}}

This is $O(n)$ plus one inverse per term. One million points took 0.127 seconds on this machine, with a value of $x$ near $10^{18}$.

#### The consecutive formula, derived

Take $n = 3$ and point $i = 0$. The bottom is $(0-1)(0-2) = 2$. In general the bottom for point $i$ is the product of $i - j$ over all $j \ne i$. The values $j < i$ give $i (i-1) \cdots 1 = i!$. The values $j > i$ give $(-1)(-2) \cdots (-(n-1-i))$. That is $(n-1-i)!$ with $n-1-i$ minus signs.

The top is the product of $x - j$ over all $j \ne i$. Split it into the part below $i$ and the part above $i$. Both are running products, so each is found once. In the code, `before` grows as $i$ rises, and `after` was filled from the end.

For a sum of $k$-th powers, the samples themselves come from a short loop: add $i^k$ for $i = 0, \ldots, k+1$, each power by fast exponentiation. The total cost is $O(k \log k)$.

#### Why the polynomial is the only one

> [!why] Uniqueness
> A polynomial of degree below $n$ with $n$ roots is zero.

**Existence.** Each $L_i$ is 1 at $x_i$ and 0 at every other $x_j$. So the sum takes the right value at each point. **Uniqueness.** The difference of two such polynomials has $n$ roots and degree below $n$. Over a field it must be 0. Modulo a prime this still holds, as long as the $x_i$ differ modulo $p$.

#### Worked example: values of squares

Take $f(0..2) = 0, 1, 4$. At $x = 3$ the three stencils give $1$, $-3$ and $3$. The sum is $0 - 3 + 12 = 9$. The broken version that forgets the sign $(-1)^{n-1-i}$ prints 15.

The number of points matters. With only $0, 1$ the degree-1 line predicts 3 at $x = 3$, not 9. You need one more point than the degree.

> [!pause] Predict
> $S(N) = 1^k + 2^k + \cdots + N^k$ is a polynomial in $N$. What degree, and how many sample values?
>
> <details class="answer">
> <summary>One higher than k</summary>
>
> Degree $k+1$, so $k+2$ samples: $S(0)$ to $S(k+1)$. Each is found by direct summation.
>
> </details>

### Example problem E1: a counter too big to run

> **Problem.** Print $S(N) = 1^4 + 2^4 + \cdots + N^4$ modulo 998244353, for $N$ up to $10^{18}$.

**Reading it.** The summand has degree 4. So $S$ has degree 5. Compute $S(0..5)$ directly: 0, 1, 17, 98, 354, 979. Feed those six numbers to `lagrange_consecutive`.

The same plan works for any polynomial summand of low degree. Check on a number you can verify: the function with these samples returns $S(6) = 2275$, and $979 + 1296 = 2275$.

### Part two: finding the rule of a sequence

A **linear recurrence** of order $L$ says
$$s_i = c_1 s_{i-1} + \cdots + c_L s_{i-L}$$
for every $i \ge L$. Berlekamp–Massey finds the shortest such rule from the terms.

> [!picture] A forecaster with a notebook
> A forecaster uses the current rule every morning. When it fails, they fix it using the last rule that failed, scaled so the two mistakes cancel.
>
> | At the desk | In the algorithm |
> |---|---|
> | today's prediction error | the miss $d$ |
> | the old rule that once failed | the saved polynomial |
> | how many days ago | the gap $m$ |
> | scale to cancel | $d / d_{\text{old}}$ |
> | adding more memory to the rule | raising the order $L$ |
>
> **Where the picture breaks:** a forecaster learns from noise. This algorithm believes every term exactly. One wrong reading forces a much longer rule.

Keep a **connection polynomial** $C = 1 - c_1 x - \cdots$. It predicts that the combination $\sum_j C_j s_{i-j}$ is zero.

{{code: ALG-05/bm.hpp region=berlekamp-massey}}

Three things happen at each term.

1. Compute the miss. If it is 0, only the gap grows.
2. Otherwise subtract $(d / d_{\text{old}})\, x^m C_{\text{old}}$. This cancels the miss at $i$ and keeps the older terms satisfied.
3. If $2L \le i$, the order must grow to $i + 1 - L$. Then the old rule becomes the one we just had.

#### A tiny example by hand

The Jacobsthal sequence follows $s_i = s_{i-1} + 2 s_{i-2}$.

{{trace: ALG-05/04.trace.md}}

After term 2 the rule is already $(1, 2)$. Every later miss is zero. That is why we stop trusting a rule only after it survives extra terms.

#### The first steps by hand

For 1, 1, 3, 5, start with an empty rule, so $C = 1$.

At term 0 the miss is the term itself, 1. No earlier failure exists, so the saved polynomial is 1 and its miss is 1. The order jumps to 1 and $C = 1 - x$. That says "each term equals the previous one".

At term 1 the rule predicts 1, and the term is 1. Miss 0. Only the gap grows.

At term 2 it predicts 1 but sees 3. The miss is 2. Since $2L = 2 \le i = 2$, the rule must grow. The saved failure is the polynomial 1, from two places back, with miss 1. So subtract $2 x^2$: $C = 1 - x - 2x^2$. That is exactly the Jacobsthal rule.

At term 3 the new rule predicts $3 + 2 \cdot 1 = 5$, which is right.

### Why it works

> [!why] One sentence
> The correction cancels the current miss and does not disturb the earlier terms.

**Cancel.** At position $i$ the old rule $C_{\text{old}}$ missed by $d_{\text{old}}$ at position $i - m$. Shifting it by $m$ makes it miss by $d_{\text{old}}$ at position $i$. Scaling by $d / d_{\text{old}}$ gives exactly $d$, and subtracting removes it.

**Do not disturb.** For positions before $i$ the shifted old rule produces zeros, because it satisfied every term up to $i - m - 1$.

**Shortest.** Massey's lemma says that if a rule of order $L$ works up to term $i-1$ but fails at $i$, any rule working through $i$ has order at least $i + 1 - L$. The code takes exactly that value when it grows. The lemma's proof compares two rules on the same term and is not repeated here. The brute force that tries every order agrees on every test.

**How many terms are needed.** A true order-$L$ sequence is fixed by $2L$ terms. [[book:SHP:506|SHP §18.2 (p. 491)]] proves this through a different algorithm, using Euclid's method on polynomials.

> [!pause] Recap
> You suspect order 10. How many terms should you compute before trusting a rule?
>
> <details class="answer">
> <summary>More than twice</summary>
>
> At least 20, and a few more to check the rule.
>
> </details>

#### Worked example: five terms are not enough

The sequence 0, 1, 1, 0, 1 gets the rule $(1, -1, 2)$ of order 3. Add the sixth term 1. The rule becomes $(0, 0, 1)$: period three. The first rule had $2L - 1 = 5$ terms behind it and was wrong.

### Example problem E2: the machine with hidden rules

> **Problem.** A machine prints a number each second. You are told it has a small hidden linear state, at most 50 numbers. Given its first 200 outputs modulo 998244353, print output $10^{18}$.

**Reading it.** A state of 50 numbers updated linearly gives a recurrence of order at most 50. We have $200 \ge 2 \cdot 50$ terms.

**Plan.** Run BM on the 200 terms. It returns at most 50 coefficients. Feed them, with the first terms, to Kitamasa from [[ALG-05.05]].

**Why the bound matters.** Without it, you could not know whether 200 terms were enough. The guarantee comes from the machine's description: a $50 \times 50$ update matrix has a minimal polynomial of degree at most 50.

**Check.** Compare against direct simulation for the first few thousand outputs. If BM's rule fails on any, the bound was wrong.

#### Where the recurrence hides

Counting walks of length $n$ in a small graph, tilings of a fixed-width strip, and automaton strings all have this form. Compute a few dozen terms by DP, run BM, then jump. This often replaces writing the matrix by hand.

### What it costs

Berlekamp–Massey is $O(n L)$. Two thousand terms of an order-1000 sequence took 0.003 seconds. Lagrange on general points is $O(n^2)$ per query.

Both need a prime modulus. A composite modulus breaks division.

### What it cannot do

Lagrange needs a guaranteed degree bound. BM needs a sequence that truly is linear. A sequence like $n!$ is not, and the algorithm invents a rule of order about half the number of terms. The next lessons show how to use the rule once you have it, and how to test a guess.

### Mistakes and misconceptions

> [!watch] Too few points for the degree
> A quadratic needs three points. From $x^2$ at 0 and 1 alone, the method finds the line through both, and at $x = 3$ it says 3 instead of 9. It never complains. Take the degree plus 1, and one point more as a check.

> [!watch] Leaving out the sign for consecutive points
> The denominators change their sign from point to point. Without $(-1)^{n-1-i}$ all terms are added, and the answer above becomes 15. If all your results are too large, look here. Test with a function you know, such as $x^2$.

> [!watch] Growing the rule on every miss
> Removing the $2L \le i$ test gives order 2 with coefficients 2, −1 on 0, 1, 1, 0, 0, 0. Its third term would be 2, not 1.

> [!watch] Forgetting to reset the gap
> On 0, 0, 1, 0, 0, 0 the rule becomes $(0, 0, 1)$ and fails at term 5. The right rule is all zeros.

> [!watch] Trusting a rule built on too few terms
> A rule of order $k$ has $k$ unknown factors and needs about $2k$ terms before it is fixed. Above, five terms gave order 3, and the sixth term changed it. Give at least $2k + 2$ terms, and check that the last ones did not change the rule.

> [!watch] One noisy term
> Changing the eighth term of the Jacobsthal list from 85 to 86 gives order 6 out of eight terms. When $2L$ exceeds the count, distrust the answer.

> [!watch] A modulus that is no prime
> Each correction divides by an earlier miss. Modulo 10, a miss of 4 has no inverse, and the program divides by something that does not exist. Use a prime. For a composite modulus there is a more difficult method.

### Check yourself

**1. Compute.** Through $(0, 1)$ and $(1, 3)$, what is the value at 4?

<details class="answer">
<summary>A line</summary>

9. The line is $f = 1 + 2x$, and $1 + 2 \cdot 4 = 9$.

</details>

**2. Predict.** The shortest rule for 5, 5, 5, 5.

<details class="answer">
<summary>Constant</summary>

Order 1: each term equals the one before, $s_i = s_{i-1}$.

</details>

**3. True or false.** A rule found by BM from $L$ terms can be trusted.

<details class="answer">
<summary>Count again</summary>

False. A rule of length $L$ has $L$ unknowns, so it takes $2L$ terms to fix it, and a few more to check it.

</details>

**4. What changes if** $x$ equals a sample point?

<details class="answer">
<summary>Still fine</summary>

The consecutive formula never divides by $x - j$, so it returns $y_x$.

</details>

**5. Which technique?** "The answer is a polynomial in $N$ of degree 7, $N$ up to $10^{18}$."

<details class="answer">
<summary>Eight samples</summary>

Compute the eight values $f(0)$ to $f(7)$ directly, because degree 7 is fixed by eight points. Then use Lagrange for the large $N$.

</details>

**6. Find the bug.** A solver uses `bottom = fact[i] * fact[n - i]`.

<details class="answer">
<summary>Count the factors</summary>

It should be $i!\,(n-1-i)!$, since there are $n-1$ factors.

</details>

**7. Explain it back.** Why does the old rule help fix the new one?

<details class="answer">
<summary>A known error</summary>

It already has an error of known size at an earlier place, so shifting and scaling it cancels the new error.

</details>

**Change one thing.** Look for a recurrence of $F_i \cdot i$ for Fibonacci $F_i$. It has order 4, because the characteristic roots are each doubled. BM finds it from eight terms.

### Book shelf for this lesson

[[book:SHP:498|SHP ch. 18 (pp. 483–498)]] treats linearly generated sequences and their minimal polynomial. [[book:GCP:207|GCP §11.7 (p. 196)]] shows the difference method and names Berlekamp–Massey. Lagrange interpolation is not in the mapped pages. The proof above and the tests are the evidence.
