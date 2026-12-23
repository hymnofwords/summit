---
id: ALG-05.05
title: "Kitamasa's method and the Taylor shift"
level: L7
hard: true
prereqs: [ALG-05.04]
cues: ["Kitamasa", "n-th term of a linear recurrence", "large order recurrence", "Taylor shift", "substitute x plus c", "shift a polynomial"]
---

> [!story] Term number one quintillion
> A sequence obeys a rule with 500 earlier terms: $a_i = c_1 a_{i-1} + \cdots + c_{500} a_{i-500}$. You need $a_n$ with $n = 10^{18}$, modulo 998244353.
>
> [[ALG-01]] raises a $500 \times 500$ matrix to the $n$-th power. One matrix product is $1.25 \cdot 10^8$ operations, and you need about 90 of them. That is over $10^{10}$.

The matrix holds far more information than you need. A single polynomial of length 500 holds it all. That is **Kitamasa's method**.

### The picture: receipts rewritten

> [!picture] An expense clerk
> Each new term is a fixed mix of older ones. The clerk refuses to file a receipt for term 500 or later. It is rewritten as receipts for older terms, again and again, until only terms 0 to 499 remain.
>
> | At the desk | In the algorithm |
> |---|---|
> | the first $k$ terms | $a_0 \ldots a_{k-1}$, the only original receipts |
> | term $n$ written as a mix of them | the polynomial $x^n \bmod P$ |
> | rewriting a receipt | replacing $x^k$ by $c_1 x^{k-1} + \cdots + c_k$ |
> | the final total | dot product with the first terms |
>
> **Where the picture breaks:** the clerk would never write a receipt for a quintillionth term. We reach it by squaring, not one by one.

### The idea in plain words

Think of the letter $x^i$ as standing for the term $a_i$. The rule says $x^k = c_1 x^{k-1} + \cdots + c_k$, so the relevant polynomial is
$$P(x) = x^k - c_1 x^{k-1} - \cdots - c_k.$$
Working modulo $P$, every power of $x$ becomes a polynomial of degree below $k$. Its coefficients say which mix of the first $k$ terms makes $a_n$.

So compute $x^n \bmod P$ by repeated squaring. Each squaring is one multiplication and one remainder.

![The exponent grows 1, 3, 6, 13 while the remainder keeps only two numbers.](img/05.svg)

#### A tiny example by hand

Fibonacci: $k = 2$, rule $x^2 = x + 1$, and $n = 13$. The bits of 13 are 1, 1, 0, 1.

{{trace: ALG-05/05.trace.md}}

The last remainder is $144 + 233 x$. So $a_{13} = 144 a_0 + 233 a_1$. With $a_0 = 0$ and $a_1 = 1$ that is 233.

> [!pause] Predict
> What is $x^2$ modulo $x^2 - x - 1$?
>
> <details class="answer">
> <summary>Use the rule once</summary>
>
> $x + 1$, which stands for $a_2 = a_1 + a_0$.
>
> </details>

#### Reading the squaring

Each row of the trace starts from the previous remainder $R = r_0 + r_1 x$. Squaring gives $r_0^2 + 2 r_0 r_1 x + r_1^2 x^2$. If the next bit is 1, multiply by $x$ as well. Then replace $x^2$ by $x + 1$, and $x^3$ by $2x + 1$.

Take the third row. $R = 1 + 2x$ with bit 0. The square is $1 + 4x + 4x^2$. Replace $x^2$: $1 + 4x + 4x + 4 = 5 + 8x$. That is the row in the table.

The bits are read from the top. After $b$ bits the exponent is the number formed by those bits. Each step doubles it and adds the next bit, which matches "square, then maybe multiply by $x$".

#### Multiplying by x cheaply

Multiplying by $x$ shifts every coefficient up one place. The top coefficient falls off the end as $x^k$, and the rule rewrites it into all $k$ places at once. That costs $O(k)$, while a squaring costs $O(k^2)$. The plain version does it separately for this reason.

### The code

The first version does the rewriting by hand, from the highest power down. The second uses the fast multiplication and division of lesson 3.

{{code: ALG-05/kitamasa.hpp region=kitamasa}}

{{code: ALG-05/kitamasa.hpp region=fast}}

#### What the answer vector is

The numbers $r_0, \ldots, r_{k-1}$ do not depend on the first terms. They depend only on the rule and on $n$. So one computation of $x^n \bmod P$ serves many sequences that share a rule. Change the start values and take a new dot product in $O(k)$.

This is also how to get several consecutive terms. Multiply the remainder by $x$ and reduce once, and you have the mix for $a_{n+1}$.

### Why it works

> [!why] A linear map
> The map that sends $x^i$ to $a_i$ kills every multiple of $P$.

**Define** $\phi(x^i) = a_i$, extended linearly. **Fact.** For any $j \ge 0$, $\phi(x^j P) = a_{j+k} - c_1 a_{j+k-1} - \cdots - c_k a_j = 0$. That is the recurrence itself. **Consequence.** $\phi$ kills every multiple of $P$. **Result.** Write $x^n = Q P + R$ with $\deg R < k$. Then $a_n = \phi(x^n) = \phi(R) = \sum_i r_i a_i$.

**Check on the trace.** $\phi(144 + 233x) = 144 a_0 + 233 a_1$.

**Why the order of rewriting matters.** Replacing $x^i$ puts new mass on lower powers, some still $k$ or above. Going from the highest down means each power is rewritten after it has received all of its mass.

#### Connection with Berlekamp–Massey

[[ALG-05.04]] finds the rule $c$. Kitamasa uses it. Together they answer "term $n$ of a sequence given only its first $2k$ terms". The assignment's fourth task joins them.

#### The same thing seen as a matrix

[[ALG-01]] keeps a vector of $k$ recent terms and multiplies it by a **companion matrix** $M$. That matrix satisfies $P(M) = 0$. So $M^n$ equals $R(M)$, where $R = x^n \bmod P$. A whole $k \times k$ power is described by $k$ numbers.

That is where the saving comes from. A general matrix needs $k^2$ numbers. A power of this particular matrix never needs more than $k$, because all of its powers are mixes of $I, M, \ldots, M^{k-1}$. Squaring the $k$ numbers costs $O(k^2)$ instead of $O(k^3)$.

The same observation explains when Kitamasa does **not** apply. If your transition matrix is not of companion form, first find the recurrence. Simulate about $2k$ terms of the quantity you want, run Berlekamp–Massey, and continue here. The rule it finds may be shorter than $k$, which makes the jump cheaper still.

#### A second trace to try yourself

Take the rule $a_i = 2a_{i-1} - a_{i-2}$, so $P = x^2 - 2x + 1$. Compute $x^5$ by hand. The bits of 5 are 1, 0, 1. You should finish with $5x - 4$, so $a_5 = 5a_1 - 4a_0$. For an arithmetic sequence that is $a_0 + 5(a_1 - a_0)$, as it must be.

### What it costs

Schoolbook gives $O(k^2 \log n)$. With the transform it is $O(k \log k \log n)$. On this machine, for $n = 10^{18}$:

| Order $k$ | Schoolbook | With transforms |
|---:|---:|---:|
| 100 | 0.001 s | 0.003 s |
| 1,000 | 0.117 s | 0.029 s |
| 10,000 | — | 0.847 s |

For small $k$, the simple version wins. Switch only when $k$ is in the thousands.

### Part two: moving the origin

Given $f(x) = \sum a_i x^i$, find the coefficients of $f(x + c)$. This is the **Taylor shift**.

> [!picture] Renumbering floors
> A building's plan is written from floor 0. You renumber so that old floor $c$ is new floor 0. Every formula for heights must be rewritten in the new numbering.
>
> | On the plan | In the algebra |
> |---|---|
> | the old zero | $x = 0$ |
> | the new zero | $x = c$ |
> | the same physical height | the same value of $f$ |
> | new formula | $g(x) = f(x + c)$ |
>
> **Where the picture breaks:** a building has a few floors. The new coefficients here each mix many old ones.

Expanding with the binomial theorem,
$$b_i = \sum_{j \ge i} a_j \binom{j}{i} c^{\,j-i} = \frac{1}{i!}\sum_{j \ge i} (a_j\, j!)\,\frac{c^{\,j-i}}{(j-i)!}.$$
In words: the sum has $j - i$ inside, so it is a **correlation**. Reverse one list and it becomes a convolution.

{{code: ALG-05/shift.hpp region=shift}}

The teaching version applies Horner's rule. It multiplies by $(x + c)$ and adds the next coefficient, in $O(n^2)$.

{{code: ALG-05/shift.hpp region=slow-shift}}

For $f = x^2 - 4x + 5$ and $c = 3$, the trace's second table gives $2, 2, 1$. So $f(x+3) = x^2 + 2x + 2$. Check: $f(3) = 2$.

#### Why the indices line up

Put $u_{n-1-j} = a_j j!$ and $v_t = c^t/t!$. The product at position $n-1-i$ collects $u_{n-1-j} v_{j-i}$, since $(n-1-j) + (j-i) = n-1-i$. That is the sum above, and dividing by $i!$ finishes.

> [!pause] Recap
> Why divide by $i!$ at the end?
>
> <details class="answer">
> <summary>The binomial</summary>
>
> $\binom{j}{i} = j!/(i!\,(j-i)!)$, and only $i!$ depends on the output index.
>
> </details>

### Worked example: term of a sequence after a shift

If you only need the values $f(c), f(c+1), \ldots$ you could shift once and read. Shifting also lets you combine a recurrence's parts that are written around different origins. A polynomial of degree $10^5$ shifted took 0.015 seconds here.

### Example problem E1: the long queue

> **Problem.** Given $k \le 2000$ coefficients $c_i$, first terms $a_0 \ldots a_{k-1}$ and $n \le 10^{18}$, print $a_n$.

**Reading it.** $k^3 \log n$ is about $5 \cdot 10^{11}$. Too slow.

**Plan.** $k^2 \log n$ is $2.4 \cdot 10^8$ with light inner loops. Kitamasa's plain version passes. The fast version is safer.

**Answer.** Call `kitamasa(c, first, n)`.

**Check by hand.** With $k = 1$, $c = (2)$ and $a_0 = 1$, the answer is $2^n$.

### Example problem E2: a translated price list

> **Problem.** A cost is a polynomial in the day number, $f(d) = \sum a_i d^i$ with up to $10^5$ terms. The calendar is changed so that day 0 is old day $c$. Print the new coefficients.

**Reading it.** The new polynomial is $g(d) = f(d + c)$, a Taylor shift.

**Trap.** Expanding each term with the binomial theorem costs $O(n^2) = 10^{10}$. The convolution form costs $O(n \log n)$.

**Code.** Call `taylor_shift(a, c)`. If $c$ is negative, add $p$ first.

**Check.** Evaluate both at one day. $g(0)$ must equal $f(c)$, so $b_0$ equals the value of the old polynomial at $c$.

#### A related trick

The shift also evaluates $f$ at many shifted points, and helps when combining two recurrences written around different origins. When a problem says "define $h(x) = f(x + 1) - f(x)$", a shift and a subtraction give $h$.

### What it cannot do

Kitamasa needs constant coefficients. A rule with $i$ inside, such as $a_i = i\,a_{i-1}$, is not of this kind. It also needs the first $k$ terms. A rule with a constant added, $a_i = \ldots + C$, needs one extra order, by subtracting the shifted rule. [[book:ARN:682|ARN §35.1.3 (p. 670)]] shows how.

Taylor shift needs $n < p$, because it divides by factorials.

### Worked example: jumping instead of walking

The sequence $a_n = a_{n-1} + a_{n-2} + a_{n-3}$ starts with 0, 0, 1. We want $a_7$. The rule says $x^3 = x^2 + x + 1$.

**Square.** $(x^3)^2 = (x^2 + x + 1)^2 = x^4 + 2x^3 + 3x^2 + 2x + 1$. Replace $x^4$ by $2x^2 + 2x + 1$ and $x^3$ by $x^2 + x + 1$. The result is $x^6 = 7x^2 + 6x + 4$.

**One more step.** $x^7 = 7x^3 + 6x^2 + 4x = 13x^2 + 11x + 7$.

**Insert the first terms.** $a_7 = 13 \cdot a_2 + 11 \cdot a_1 + 7 \cdot a_0 = 13$. The sequence is 0, 0, 1, 1, 2, 4, 7, 13. ✓

The exponent 7 is 111 in binary: go from 1 to 3 to 7, or from 3 to 6 to 7 as here. For $10^{18}$ there are 60 squarings.

### Worked example: sums as well

You want $S_n = a_0 + \ldots + a_n$. No new method is needed. If the sequence obeys the polynomial $P$, then its sums obey $P \cdot (x - 1)$.

For Fibonacci numbers $P = x^2 - x - 1$, and the product is $x^3 - 2x^2 + 1$. So $S_n = 2 S_{n-1} - S_{n-3}$. The sums are 0, 1, 2, 4, 7, 12, and indeed $2 \cdot 7 - 2 = 12$. ✓

In general, multiplying the polynomials combines the sequences: if $a$ obeys $P$ and $b$ obeys $Q$, then $a + b$ obeys $P \cdot Q$. So a rule with an added $n^2$ or $3^n$ can be turned into a pure one.

Before you use such a combined rule, compute a few terms by hand and compare. A product polynomial with one wrong sign still gives believable numbers.

### Mistakes and misconceptions

> [!watch] Coefficients in the wrong order
> For rule $(1, 2)$ and $n = 6$, using $c_k$ first gives 42 where 21 is right.

> [!watch] Rewriting from low to high
> For rule $(1, 1, 1)$ and $n = 9$, ascending order gives 7 instead of 44.

> [!watch] Dotting with the first terms backwards
> With $a = (0, 1)$ and $n = 6$, reversing them gives 5 instead of 8.

> [!watch] Using one extra initial term
> $k$ coefficients need exactly $a_0 \ldots a_{k-1}$. Term $k$ is produced by the rule.

> [!watch] Not reversing in the shift
> The program prints 5, 11 and a large residue where 2, 2, 1 is right.

> [!watch] Forgetting $1/i!$ on the powers
> The shift needs $c^i / i!$ in one of the two series. With plain $c^i$ the higher terms are too heavy: above you get 11, 2, 1 instead of 2, 2, 1. The last coefficients are still right, so do not test only these.

> [!watch] A negative shift not normalised
> For $c = -1$ pass $p - 1$. Then $x^2$ becomes 1, 998244351, 1, which is $x^2 - 2x + 1$.

### Check yourself

**1. Compute.** $x^3$ modulo $x^2 - x - 1$.

<details class="answer">
<summary>Apply the rule twice</summary>

$2x + 1$. Replace $x^2$ by $x + 1$ twice: $x^3 = x^2 + x = 2x + 1$.

</details>

**2. Predict.** $f(x) = x^3$ shifted by 1.

<details class="answer">
<summary>Binomials</summary>

1, 3, 3, 1, the coefficients of $(x + 1)^3$.

</details>

**3. True or false.** Kitamasa needs the matrix of the recurrence.

<details class="answer">
<summary>Only the polynomial</summary>

False. It needs only the polynomial $P(x)$ and the first $k$ terms.

</details>

**4. What changes if** $n < k$?

<details class="answer">
<summary>Already given</summary>

The answer is $a_n$ itself. The method returns it too, because $x^n$ is already smaller than $P$ and is not reduced.

</details>

**5. Which technique?** "$k = 3$, $n = 10^{18}$."

<details class="answer">
<summary>Either</summary>

Both work. A $3\times3$ matrix needs about 60 squarings with 27 products each, so take the one you know better.

</details>

**6. Find the bug.** The fast version keeps $x^n$ and reduces only at the end.

<details class="answer">
<summary>Degree explodes</summary>

The degree would reach $10^{18}$. Reduce after every step.

</details>

**7. Explain it back.** Why does $x^i \mapsto a_i$ kill multiples of $P$?

<details class="answer">
<summary>That is the rule</summary>

In $x^j P$, the powers are replaced by terms, and the result is the recurrence at position $j + k$. That is 0 for every $j$.

</details>

**Change one thing.** Add a constant 7 to the rule $a_i = a_{i-1} + a_{i-2}$. Subtract the shifted rule to get order 3: $x^3 - 2x^2 + 1$.

### Book shelf for this lesson

[[book:ARN:678|ARN §35.1 (pp. 666–672)]] gives the polynomial method and timings. [[book:SHP:499|SHP §18.1 (p. 484)]] defines the minimal polynomial of a sequence. Taylor shift is not in the mapped pages. The identity above and the tests are the evidence.
