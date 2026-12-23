---
id: ALG-05.03
title: "Square root and powers of a series, and division with remainder"
level: L7
hard: true
prereqs: [ALG-05.02]
cues: ["square root of a series", "power of a power series", "raise a polynomial to a huge power", "polynomial division", "polynomial remainder", "polynomial modulo"]
---

> [!story] The spinner that is spun a billion billion times
> A wheel has sectors marked 0 to 9. You spin it $k = 10^{18}$ times and add the numbers. For each total below $S = 100{,}000$, how many of the outcome sequences reach it?
>
> One spin is a polynomial: coefficient $v$ counts the sectors marked $v$. Two spins multiply. $k$ spins are $A(x)^k$. Multiplying $k$ times is hopeless. Squaring repeatedly takes 60 rounds of transforms. There is a better way.

### The picture: a recipe scaled up

> [!picture] A baker scaling a recipe
> Scaling a recipe by 1,000 is not done by adding it to itself 1,000 times. You take each amount, work in "rates", multiply the rate, and turn it back into amounts.
>
> | In the kitchen | With series |
> |---|---|
> | the original recipe | $A(x)$ |
> | turning amounts into rates | $\log$ |
> | multiplying the rate by $k$ | $k \log A$ |
> | back to amounts | $\exp$ |
> | a recipe with no flour at the bottom | leading zeros, which must be taken out first |
>
> **Where the picture breaks:** real rates are ordinary numbers. Here $\log$ only exists when the constant term is 1, so you have to tidy the series before you start.

### Powers with log and exp

Since $A^k = e^{k \log A}$ when $A(0) = 1$, a power costs one log and one exp. That is $O(n \log n)$, whatever $k$ is.

A general $A$ may start later. Let $s$ be its first nonzero position and $c$ its coefficient there. Write $A = c x^s B$ with $B(0) = 1$. Then
$$A^k = c^k x^{sk} B^k.$$
In words: take out the lowest term, raise the tidy part, put the factors back.

Three details matter.

1. If $sk \ge n$, the answer below $x^n$ is all zeros. Test this **without** computing $sk$, which may overflow.
2. In $k \log B$ the multiplier is $k \bmod p$, because $B^p = B(x^p) = 1$ below $x^n$ when $n \le p$.
3. In $c^k$ the exponent is $k \bmod (p-1)$, by Fermat.

{{code: ALG-05/series.hpp region=pow}}

> [!pause] Predict
> Why are the two reductions of $k$ different?
>
> <details class="answer">
> <summary>Two different periods</summary>
>
> A scalar residue repeats every $p - 1$ powers. The coefficient $k$ in $k \log B$ is an ordinary multiplication in the field, so it repeats every $p$.
>
> </details>

#### A power by hand

Take $A = 2x + 4x^2$ and $k = 3$, keeping terms below $x^6$. The lowest term is $2x$, so $s = 1$ and $c = 2$. Then $B = A / (2x) = 1 + 2x$. Now $B^3 = 1 + 6x + 12x^2 + 8x^3$. Multiply by $c^3 = 8$ and shift by $sk = 3$. The answer is $8x^3 + 48x^4 + 96x^5$. Terms from $x^6$ are dropped.

Notice how $k$ moved the answer. Every power of $x$ below 3 is zero, so a large $k$ soon empties the whole window. That is why the shift test runs first.

#### What if k is zero

The empty product is 1, even when $A$ is zero. The function returns 1 first, before looking for a lowest term. Problems that count "zero rolls" rely on this.

### Square roots

To solve $B^2 = A$ with $A(0) = 1$, Newton's step is the average:
$$B \leftarrow \frac{1}{2}\left(B + \frac{A}{B}\right).$$
This is the method your calculator uses for numbers. Each pass doubles the correct terms.

{{code: ALG-05/series.hpp region=sqrt}}

A general $A(0)$ needs a square root of a number modulo $p$, by Tonelli–Shanks, and leading zeros must be an even number. That number-theory part belongs to a later article.

The teaching version finds one coefficient at a time:

{{code: ALG-05/slow.hpp region=slow-sqrt}}

### A second picture: halving the error

> [!picture] Finding the side of a square plot
> You know the area. Guess a side. If it is too long, the other side (area ÷ guess) is too short. Take the average.
>
> | In the field | With series |
> |---|---|
> | the area | $A$ |
> | your guess for the side | $B$ |
> | the matching other side | $A/B$ |
> | the average | the new $B$ |
> | the error shrinking fast | correct terms doubling |
>
> **Where the picture breaks:** a plot has two roots, one positive and one negative. A series also has two, and the code always picks the one with constant term 1.

#### A tiny example by hand

The series $\sqrt{1 - 4x}$ gives the Catalan numbers, the counts of balanced bracket strings.

{{trace: ALG-05/03.trace.md}}

Passes 1 to 3 trust 2, 4 and 8 terms. Then $(1 - \sqrt{1-4x})/(2x)$ starts 1, 1, 2, 5, 14. [[book:GFO:49|GFO §2.3 (p. 44)]] derives the same numbers from the bracket recurrence $f = 1 + x f^2$.

### Division with remainder

For polynomials $a$ and $b \ne 0$ there are unique $q$ and $r$ with $a = qb + r$ and $\deg r < \deg b$. Long division takes $O(nm)$.

{{code: ALG-05/slow.hpp region=slow-divide}}

The trick for speed is to look at the **top** of the numbers. The highest terms of $a$ are explained by $q$ and $b$ alone, because $r$ is small. Reversing the order of coefficients turns "highest" into "lowest", where series work.

![The dividend and divisor are reversed, and the quotient is read from the low end.](img/03.svg)

Let $\text{rev}(f)$ list the coefficients backwards. If $a$ has degree $n$, $b$ has degree $d$ and $q$ has degree $n - d$, then
$$\text{rev}(a) = \text{rev}(q)\,\text{rev}(b) + x^{n-d+1}\,\text{rev}(r).$$
In words: the remainder only disturbs positions from $n - d + 1$ onwards. So
$$\text{rev}(q) = \text{rev}(a) \cdot \text{rev}(b)^{-1} \pmod{x^{n-d+1}}.$$
The divisor's leading coefficient is nonzero, so $\text{rev}(b)$ has an inverse. Then $r = a - qb$.

{{code: ALG-05/series.hpp region=divide}}

> [!pause] Recap
> How many quotient terms are there when $a$ has 5 coefficients and $b$ has 3?
>
> <details class="answer">
> <summary>Difference plus one</summary>
>
> $5 - 3 + 1 = 3$.
>
> </details>

#### Division by hand, the slow way

Divide $x^4 + 2x - 1$ by $x^2 - x - 1$. Work from the top.

| Step | Leading term left | Quotient term | What remains after subtracting |
|---:|---|---|---|
| 1 | $x^4$ | $x^2$ | $x^3 + x^2 + 2x - 1$ |
| 2 | $x^3$ | $x$ | $2x^2 + 3x - 1$ |
| 3 | $2x^2$ | $2$ | $5x + 1$ |

The quotient is $x^2 + x + 2$ and the remainder is $5x + 1$. The fast method reaches the same answer with one inverse and two products. Each step used only the top of what was left, which is why the low terms can wait until the end.

#### A check you can always run

After any division, verify $q b + r = a$ and $\deg r < \deg b$. Two multiplications catch nearly every slip in reversal or cutting.

### Why it works

> [!why] Reversal
> Reversal moves the unknown remainder above the terms we keep.

**Claim.** The identity above holds. **Step.** Substitute $1/x$ into $a = qb + r$, then multiply by $x^n$. The left side is $\text{rev}(a)$. The product becomes $\text{rev}(q)\,\text{rev}(b)$, because the degrees $n-d$ and $d$ add to $n$. The remainder has degree at most $d-1$, so $x^n r(1/x)$ is $x^{n-d+1}$ times its reversal. **End.** Cutting at $x^{n-d+1}$ removes the remainder.

**Check on the trace.** For $x^4 + 2x - 1$ by $x^2 - x - 1$, the quotient is $x^2 + x + 2$ and the remainder is $5x + 1$. Multiply out to see it.

For power: $A^k = c^k x^{sk} B^k$ is ordinary algebra, and $B^k = e^{k\log B}$ follows from $\log(B^k) = k \log B$.

### What it costs

| Task | Time |
|---|---|
| sqrt, $n$ terms | $O(n\log n)$ |
| $k$-th power, $n$ terms | $O(n\log n)$, any $k$ |
| divide degree $n$ by degree $d$ | $O(n\log n)$ |

This machine took 0.127 seconds for a square root of length 100,000, 0.231 seconds for a huge power, and 0.101 seconds to divide length 200,000 by length 100,000.

Repeated squaring with truncation also works for powers. It costs $O(n \log n \log k)$, which is fine when $k$ is small. It needs no field tricks, so it works for any modulus and any constant term.

### Worked example: totals of the spinner

Take the wheel as $A(x)$, cut to $S$ terms. Call the power routine with $k = 10^{18}$. If every sector is 0 or more, leading zeros only matter when 0 is absent: then every total is at least $s k$, far above $S$.

### Example problem E1: the dice tower

> **Problem.** A die has faces with values from 1 to 100,000, each with a given number of sides. Roll it $k$ times. Print the number of roll sequences for every total below $S$.

**Reading it.** The answer is $A^k$ cut to $S$. Here $s \ge 1$, so if $k \ge \lceil S/s \rceil$ every total is zero. Otherwise $k$ is small compared with $10^{18}$, and the code still handles it through log and exp.

**Plan.** Build $A$, call `series_pow`, print. The assignment's third task is this.

**Test.** For two rolls of a die with faces 1 and 2, the totals 2, 3, 4 occur 1, 2, 1 times.

### Worked example: a power of a short polynomial

If $A$ has only a few terms, there is a way without any transform. From $B = A^k$ follows $A B' = k A' B$. Comparing coefficients gives, for $A(0) = 1$:

$$n\,b_n = \sum_{i \ge 1} (k i - n + i)\, a_i\, b_{n-i}.$$

Take $(1 + x + x^2)^3$. Then $b_0 = 1$ and $b_1 = 3$.

- $2 b_2 = (3 - 1) \cdot 3 + 6 \cdot 1 = 12$, so $b_2 = 6$.
- $3 b_3 = (3 - 2) \cdot 6 + (6 - 1) \cdot 3 = 21$, so $b_3 = 7$.
- $4 b_4 = 0 \cdot 7 + (6 - 2) \cdot 6 = 24$, so $b_4 = 6$.

By symmetry the result is 1, 3, 6, 7, 6, 3, 1, with sum $27 = 3^3$. ✓

Each coefficient costs as many steps as $A$ has terms. For a die with six faces and $10^6$ terms of the answer, that is faster than log and exp, and it needs only inverses of small numbers.

### Where the remainder is heading

The remainder is what makes a huge index possible. In lesson 5 we compute $x^n$ modulo a recurrence's polynomial. Each squaring is followed by exactly this division.

#### Multipoint evaluation, named

Evaluating one polynomial at many points also uses remainders: $f(x_i) = f \bmod (x - x_i)$. Halving the point set and reducing at each level gives $O(n \log^2 n)$. It is not implemented here.

### Example problem E2: exactly k bracket blocks

> **Problem.** A balanced string splits into top-level blocks such as `()(())`. Count the balanced strings with $n$ bracket pairs and exactly $k$ blocks, for all $n$ below $10^5$.

**Model.** A block is a pair around any balanced string. If $C(x)$ counts balanced strings by pairs, one block is $xC(x)$. Exactly $k$ blocks in order is $(xC)^k = x^k C^k$.

**Solve.** Get $C$ from the square root, as in the trace. Raise it to the $k$-th power with `series_pow`, then shift by $k$. That is one sqrt, one log and one exp.

**Check by hand.** For $n = 3$ and $k = 2$ there are two strings, `()(())` and `(())()`. The series $x^2 C^2$ starts $x^2 (1 + 2x + \cdots)$, so coefficient 3 is 2.

This is a typical chain: a recursive structure gives the square root, and "exactly $k$ of them" gives the power. Each tool is one line of the model.

### Mistakes and misconceptions

> [!watch] Reducing the scalar exponent by $p$
> With $A = 2$ and $k = p = 998244353$, the answer is 2. Using $k \bmod p$ for $c^k$ prints 1.

> [!watch] Skipping the shift test
> For $A = x^{16}$ and $k = 2^{60}$, the product $sk$ is $2^{64}$, which wraps to 0. The broken code prints 1 at position 0. Everything should be zero.

> [!watch] Using sqrt on a constant term of 4
> $\sqrt{4 + 4x}$ starts 2, 1. The code assumes 1 and prints three large residues. There is no error message.

> [!watch] Forgetting the halving
> Without the factor $\frac{1}{2}$, $\sqrt{1 + 2x}$ comes out as 499122179, 499122179 and so on, not 1, 1.

> [!watch] Dividing without reversing
> On the trace's example the broken program prints quotient 1, −3, 4 and an empty remainder. The right answer is quotient 2, 1, 1 and remainder 1, 5.

> [!watch] One quotient term too few
> Using $n - d$ terms instead of $n - d + 1$ gives quotient 1, 1 and remainder 0, 4. The answer is 2, 1, 1 and 1, 5.

> [!watch] Leaving trailing zeros in the divisor
> A divisor stored as 1, 0, 0 has degree 0, not 2. Trim before reversing, or the reversed series starts with 0 and has no inverse.

### Check yourself

**1. Compute.** The first three terms of $(1+x)^{10}$.

<details class="answer">
<summary>Binomials</summary>

1, 10, 45: the binomials $\binom{10}{0}$, $\binom{10}{1}$ and $\binom{10}{2}$.

</details>

**2. Predict.** $A = x^2$ and $k = 3$ cut to 5 terms.

<details class="answer">
<summary>Shift</summary>

All zero. The only term is $x^6$, and you keep the powers 0 to 4.

</details>

**3. True or false.** A square root of a series is unique.

<details class="answer">
<summary>Two signs</summary>

False. If $B$ works, then $-B$ works too, because the signs cancel in the square. The code takes the one with constant term 1.

</details>

**4. What changes if** $a$ has lower degree than $b$?

<details class="answer">
<summary>Nothing to divide</summary>

The quotient is 0, because $b$ does not fit even once, and the remainder is $a$ itself. Test this before you reverse anything.

</details>

**5. Which technique?** "Remainder of $x^{10^{18}}$ by a degree 500 polynomial."

<details class="answer">
<summary>Squaring with division</summary>

Binary powering: square, and take the remainder after each product. That is about 60 rounds.

</details>

**6. Find the bug.** A power routine reduces $k$ mod $p$ and then tests $sk \ge n$.

<details class="answer">
<summary>Reduced too early</summary>

The test asks how many leading zeros the power has, and this needs the true $k$. After reduction, a huge exponent can look small.

</details>

**7. Explain it back.** Why does reversing help division?

<details class="answer">
<summary>Move the unknown</summary>

It puts the remainder above the terms we compute, so only the quotient is left.

</details>

**Change one thing.** Ask for $\sqrt{A}$ where $A$ starts with $x^4$. Write $A = x^4 B$, take $\sqrt{B}$, then shift by 2. An odd shift has no square root.

### Book shelf for this lesson

[[book:SHP:483|SHP ch. 17 (pp. 465–485)]] treats division with remainder and Euclid's algorithm over a field. [[book:GFO:78|GFO ch. 3]] raises series to powers in combinatorial settings. [[book:CM:343|CM §7.2 (p. 330)]] lists shifts, derivatives and convolutions.
