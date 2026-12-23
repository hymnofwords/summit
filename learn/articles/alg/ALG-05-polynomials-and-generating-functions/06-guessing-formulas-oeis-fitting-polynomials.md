---
id: ALG-05.06
title: "Guessing formulas (OEIS, fitting polynomials)"
level: L7
hard: true
prereqs: [ALG-05.05]
cues: ["guess the formula", "OEIS", "difference table", "fit a polynomial", "brute force small cases", "pattern from small values"]
---

> [!story] A count nobody can derive
> You are asked: in how many ways can something be arranged in a strip of length $n \le 10^{18}$? You cannot derive the formula. You can write a brute force that handles $n \le 12$.
>
> Those twelve numbers may hold the answer. The job is to find the pattern **and** to know whether to believe it.

A guess is a hypothesis. This lesson is about making good ones and testing them.

### The picture: a detective with a test

> [!picture] A detective and a suspect
> A theory explains the clues. A good detective then asks the suspect about something that was **not** used to form the theory.
>
> | In the case | In the program |
> |---|---|
> | the clues | the values from brute force |
> | the theory | a polynomial or a recurrence |
> | the alibi check | terms held back for testing |
> | an airtight case | a proof |
> | "he looked guilty" | a fit with no spare terms |
>
> **Where the picture breaks:** a court can stop at "beyond reasonable doubt". A program that is right on 20 values can still be wrong on the 21st.

### Three tools, in order

1. **Difference table.** If the $d$-th differences are constant, the values follow a polynomial of degree $d$.
2. **Berlekamp–Massey.** If the sequence obeys a linear recurrence, [[ALG-05.04]] finds it.
3. **A sequence dictionary.** The On-Line Encyclopedia of Integer Sequences, OEIS, lists known sequences with formulas. [[book:GCP:207|GCP §11.7 (pp. 196–199)]] shows it, and notes that it needs the internet. In an offline contest you cannot use it.

A polynomial is also a linear recurrence, of order $d + 1$. So the second tool covers the first.

> [!pause] Pick the tool
> A brute force gives 1, 3, 9, 27, 81. Which tool finds the rule, and what is it?
>
> <details class="answer">
> <summary>Ratios first</summary>
>
> Each term is three times the last. BM finds order 1 with coefficient 3. The difference table would never reach zero.
>
> </details>

### The difference table

Write the values in a row. Write under it the gaps between neighbours. Repeat until a row is all zero.

![Rows of differences of the sums of squares, ending in a row of zeros.](img/06.svg)

{{trace: ALG-05/06.trace.md}}

The first table ends in zeros with three entries to spare. The second ends with a single zero.

#### Rebuild the polynomial

Read the first entry of each row, $\Delta^0, \Delta^1, \ldots, \Delta^d$. Newton's forward formula is
$$p(N) = \sum_{j=0}^{d} \Delta^j p(0) \binom{N}{j}.$$
In words: take binomial coefficients as building blocks and weigh them by the first differences.

{{code: ALG-05/guess.hpp region=fit}}

{{code: ALG-05/guess.hpp region=predict}}

For squares-sum, the leading entries are 0, 1, 3, 2. So the value at $N$ is $\binom{N}{1} + 3\binom{N}{2} + 2\binom{N}{3}$. At $N = 100$ the program prints 338350, and $100 \cdot 101 \cdot 201 / 6 = 338350$.

> [!pause] Predict
> How many values does it take to determine a degree-3 polynomial? And to have two spares?
>
> <details class="answer">
> <summary>Degree plus one</summary>
>
> Four to determine it. Six to have two checks.
>
> </details>

#### Walking the first table

The row 0, 1, 5, 14, 30, 55, 91 has gaps 1, 4, 9, 16, 25, 36. Those are the squares added at each step. Their gaps are 3, 5, 7, 9, 11, the odd numbers. Their gaps are all 2. One more row is zero.

Three rows of differences to a constant means degree 3. The leading entry of the constant row is 2, so the top coefficient is $2/3! = 1/3$. That matches $n(n+1)(2n+1)/6$, whose leading term is $n^3/3$.

[[book:GCP:207|GCP §11.7]] uses this same idea and peels off one leading term at a time. The forward formula does it in one pass, with no subtraction of powers.

### Why it works

> [!why] Differences lower the degree
> Each difference of a degree-$d$ polynomial has degree $d - 1$.

**Step.** $(n+1)^d - n^d = d\,n^{d-1} + \cdots$, so the top degree falls by one each time. After $d$ steps you have a constant, and after $d+1$ steps zeros. **The formula.** $\binom{N}{j}$ has the difference $\binom{N}{j-1}$. So the sum above has $j$-th difference at 0 equal to $\Delta^j p(0)$. Two sequences with the same first row of differences are the same sequence.

**Why it can lie.** Any $n$ values fit some polynomial of degree below $n$. So a fit with no spare term means nothing at all. That is why `spare` is a parameter.

### A second picture: a warranty

> [!picture] A warranty stamp
> A pattern that survives extra tests earns a stamp. It is not a proof, only a date on which it last held.
>
> | At the shop | In the guess |
> |---|---|
> | stamped once | one spare term agreed |
> | stamped many times | many spare terms agreed |
> | a manufacturer's proof | a mathematical argument |
> | a fault after the stamp | the formula breaks beyond your test range |
>
> **Where the picture breaks:** warranties run out by time. A guess runs out at the first value you did not test.

#### Worked example: two honest guesses

The values 1, 2, 4, 8, 16 have two natural stories. The difference table with no spare requirement gives degree 4 and predicts 31 next. BM finds the rule "double", and predicts 32. Both agree with every value seen.

The first is the circle problem: points on a circle, all chords drawn, count the regions. Its formula is $\binom{n}{4} + \binom{n}{2} + 1$. The sixth value really is 31. The second is the number of subsets, which is 32. Only a sixth value tells them apart.

### Example problem E1: a count with a safety check

> **Problem.** Given $t \le 50$ values $f(0), \ldots, f(t-1)$ of an unknown function, print the degree and $f(N)$ if the values pass the polynomial test, else "unsure". Require two spare values.

**Plan.** Call `fit_polynomial(values, 2)`. If it fails, say unsure. Otherwise predict at $N$, which may be $10^{18}$. The assignment's sixth task is this.

**Test.** For 0, 1, 4, 9 the table reaches zero only with one spare, so the answer is unsure. With 0, 1, 4, 9, 16 there are two spares and the degree is 2.

#### Brute force first

To guess well you need reliable data. Write the slowest obvious program, check it by hand on $n = 1, 2$, then run it up to the largest $n$ you can. Collect $f(0)$ too. Print the values, and keep the last three out of the fit as a test.

#### Choosing what to feed in

If the answer depends on two parameters, fix one and study the other. If values explode, divide by the obvious factor, such as $n!$ or $2^n$, and try again. A factor that makes the numbers small often makes the pattern polynomial.

#### Ratios

If $f(n)/f(n-1)$ looks like a fraction with small numbers, the sequence is built from factorials. Catalan numbers give ratios $1, 2, 5/2, 14/5$. The difference table will fail on them, and so will a short recurrence.

### Example problem E2: two parameters

> **Problem.** A brute force gives $f(n, k)$, the number of ways for a small grid. You need $f(n, 3)$ for $n$ up to $10^{18}$.

**Plan.** Fix $k = 3$ and tabulate $f(n, 3)$ for $n = 0, 1, \ldots, 12$. Run the difference table. If it ends in zeros with spares, predict. If not, try BM.

**Why fix one.** The pattern in $n$ for a fixed $k$ is usually simpler than the pattern in both. Often the degree grows with $k$, which you can see by comparing $k = 1, 2, 3$.

**What could go wrong.** The formula may differ for $n < k$, where the grid is too small to hold the pattern. Drop those rows and fit again, then check the dropped rows separately.

#### When nothing fits

No zero row and no short recurrence means one of three things. The function is not of these kinds, the data contain a bug, or you need more terms. Check the brute force first. Then look at ratios, factor the values, and compare with powers and factorials. If it is still a mystery, the problem wants a derivation.

### Worked example: the most famous false guess

Put $n$ points on a circle and join all of them, so that no three lines meet in one point inside. How many regions? For $n = 1, 2, 3, 4, 5$ one counts 1, 2, 4, 8, 16. Everyone says: powers of two.

For $n = 6$ there are 31.

The difference table shows what is going on:

| | | | | | |
|:---:|:---:|:---:|:---:|:---:|:---:|
| 1 | 2 | 4 | 8 | 16 | 31 |
| 1 | 2 | 4 | 8 | 15 | |
| 1 | 2 | 4 | 7 | | |
| 1 | 2 | 3 | | | |
| 1 | 1 | | | | |

With five values, the last row had a single entry and could not confirm anything. With six, two equal entries appear, and that hints at degree 4. Continue the table: the next rows give 4, 11, 26 and finally 57. The true value for 7 points is 57. ✓

So a polynomial of degree 4 passes through 1, 2, 4, 8, 16 just as well as $2^{n-1}$. **Five values cannot tell the two apart.** Only spare values can.

### Worked example: finding a recurrence

Suppose the brute force gives 1, 3, 7, 17, 41. The differences 2, 4, 10, 24 do not calm down, so it is no polynomial. The quotients approach 2.41, which smells like a recurrence. Try $a_n = p\,a_{n-1} + q\,a_{n-2}$:

- $7 = 3p + q$
- $17 = 7p + 3q$

From the first, $q = 7 - 3p$. Then $17 = 21 - 2p$, so $p = 2$ and $q = 1$. Now the spare value: $2 \cdot 17 + 7 = 41$. ✓

Two unknowns needed four values, and the fifth was the test. In general, a rule with $k$ terms needs $2k$ values plus spares. The Berlekamp–Massey algorithm finds the shortest rule automatically, and its warning sign is easy to read: if the rule it finds grows with every new value, there is none.

### Patterns that change with the remainder

The number of ways to pay $n$ with coins 1 and 2 is 1, 1, 2, 2, 3, 3, 4. The differences jump between 0 and 1 for ever. Look at the even and the odd places separately: both are 1, 2, 3, 4. So before giving up, split the values by $n$ modulo 2, 3, 4 or 6, and run the table on each part.

### Where the guess breaks

Modular arithmetic hides size. A difference that is a multiple of $p$ looks like zero. Exact integers or two primes guard against it.

A fit holds only for the range where the rule holds. Many answers have different formulas for small $n$ and for large $n$. Drop the first few values and fit again if the start misbehaves.

### Mistakes and misconceptions

> [!watch] Fitting with no spare values
> On 1, 2, 6, 24, 120 the table "finds" degree 4 and predicts 411. The true next value is 720.

> [!watch] Running BM on a sequence that is not linear
> On 1, 2, 6, 24, 120, 720 it returns order 3 and predicts 4896 where 5040 is right.

> [!watch] Believing a fit because it matches the input
> Through 1, 2, 4, 8, 16 there is always a polynomial of degree 4. It predicts 31, while doubling predicts 32. Matching the values it was built from is no evidence. Keep some values back, and test the rule on those.

> [!watch] Leaving out $f(0)$
> If the first value belongs to $n = 1$, but the program treats it as $n = 0$, every prediction is one step off. For 2, 5, 10, 17 with $f(1) = 2$ the fifth value is $f(5) = 26$. Write the index next to each value, and test the formula on a known one.

> [!watch] Building differences with decimals
> For values near 10^17 the neighbouring `double` values are 16 apart. The fifth differences are then pure rounding error, and a row that should be 0 is not. Use whole numbers, or calculate modulo a prime.

> [!watch] Looking for a polynomial in an exponential
> The differences of 1, 2, 4, 8, 16 are 1, 2, 4, 8: the same sequence again. No row ever becomes 0. The table only gets shorter until one number is left, and that proves nothing. Try a linear recurrence instead.

> [!watch] Forgetting where the formula begins
> Many counts follow a rule only from a certain size on. A formula for $n \ge 3$ may give -1 or a fraction for $n = 1$. Compute the small cases by brute force, and store them in the program as exceptions.

### Check yourself

**1. Compute.** Differences of 2, 5, 10, 17.

<details class="answer">
<summary>Two rows</summary>

3, 5, 7, and then 2, 2. The second row is constant, so the degree is 2.

</details>

**2. Predict.** The next value of that sequence.

<details class="answer">
<summary>Extend the row</summary>

26: the next first difference is `7 + 2 = 9`.

</details>

**3. True or false.** Constant second differences mean a quadratic.

<details class="answer">
<summary>Read carefully</summary>

True for the values that you have seen. The next value can still break the pattern, so it is no proof for later ones.

</details>

**4. What changes if** you only have four values of a cubic?

<details class="answer">
<summary>No spare</summary>

The fit is forced: a cubic goes through any four values. Nothing is left to check it with.

</details>

**5. Which technique?** "Values $2^n + n$."

<details class="answer">
<summary>A recurrence</summary>

It is no polynomial. Berlekamp–Massey finds a rule of order 3, for the roots 2, 1 and 1.

</details>

**6. Find the bug.** A solver accepts when the last difference row has one zero.

<details class="answer">
<summary>Spares</summary>

One zero is a single check, and it can be a coincidence. Ask for at least two spare values.

</details>

**7. Explain it back.** Why does a recurrence cover a polynomial?

<details class="answer">
<summary>Zero differences</summary>

For degree $d$, the $(d+1)$-th difference is 0. This is a linear rule for $d+2$ neighbouring terms, and so a recurrence.

</details>

**Change one thing.** Apply the tools to the cube sums 0, 1, 9, 36, 100, 225. The difference table needs degree 4, and you need at least seven values to have two spares.

### Book shelf for this lesson

[[book:GCP:207|GCP §11.7 (pp. 196–199)]] on OEIS and difference tables. [[book:CM:343|CM §7.2 (p. 330)]] shows how to read sequences from series. [[book:GFO:8|GFO ch. 1 (pp. 3–30)]] goes from recurrences to formulas with generating functions.
