## The 60-second version

**A generating function** turns a whole sequence into one series, $F(x) = f_0 + f_1 x + f_2 x^2 + \cdots$. Building rules become algebra on the series. The computer then does the algebra on the first $n$ coefficients, with the number theoretic transform, in about $O(n \log n)$.

1. **Choose the series.** Parts side by side give an ordinary series. Named items split between parts give an exponential one, $\sum a_n x^n / n!$ ([[ALG-05.01]]).
2. **Divide.** $1/A$ by Newton doubling, when $a_0 \ne 0$ ([[ALG-05.01]]).
3. **Log and exp.** "Any set of connected pieces" is $\exp$ of the pieces ([[ALG-05.02]]).
4. **Roots, powers, remainders.** A huge power is one log and one exp. Division reverses the polynomials ([[ALG-05.03]]).
5. **Rebuild a rule from values.** Lagrange for a polynomial, Berlekamp–Massey for a recurrence ([[ALG-05.04]]).
6. **Jump far.** Kitamasa gives term $10^{18}$. Taylor shift moves the origin ([[ALG-05.05]]).
7. **Guess, then test.** A pattern is believed only if it survives values you held back ([[ALG-05.06]]).

### One-minute example

Strips of length 1 and 2 build a wall. A wall is empty, or a first strip and then a wall. So $F = 1 + (x + x^2) F$, which gives $F = 1/(1 - x - x^2)$. The coefficients are 1, 1, 2, 3, 5, 8. You never looked for a recurrence. The sentence "empty, or a strip and then a wall" already was one.

### What ties these together

A series keeps every size at once. So one operation answers all sizes. The price is that you must say precisely what is being built. Is order significant? Do the items have names? May a piece repeat? Each answer picks a factor, and the rest is library work.

## Use this when

- The statement asks for **every** $n$ up to $10^5$, and the DP is $O(n^2)$.
- A thing is **a sequence, a set or a cycle of smaller things**.
- You see **labelled objects** and the words "connected" or "groups".
- A list of choices multiplies: many weights, or one die rolled $10^{18}$ times.
- A **recurrence has order in the hundreds** or thousands and $n$ is huge.
- You can compute small answers but cannot derive the formula.

Choose something else when $n$ is a few thousand: a plain DP is shorter and safer. Choose [[ALG-01]] when the recurrence has a handful of terms. Choose a knapsack table when you need a maximum or a yes or no, because series only count.

### Recognition clues

| Statement says | Move | Lesson |
|---|---|---|
| "any number of pieces in a row" | $1/(1-C)$ | [[ALG-05.01]] |
| "split named people into groups" | exp of the group series | [[ALG-05.02]] |
| "number of connected ..." | log of all structures | [[ALG-05.02]] |
| "subsets with each sum", many items | log, sum, exp | [[ALG-05.02]] |
| "roll $k$ times", $k$ huge | series power | [[ALG-05.03]] |
| "binary trees", "balanced brackets" shaped | square root | [[ALG-05.03]] |
| "polynomial of degree $d$", $N$ huge | Lagrange | [[ALG-05.04]] |
| "hidden linear rule" | Berlekamp–Massey | [[ALG-05.04]] |
| "term $10^{18}$", order large | Kitamasa | [[ALG-05.05]] |
| "replace $x$ by $x + c$" | Taylor shift | [[ALG-05.05]] |
| only small cases are computable | differences, BM, spares | [[ALG-05.06]] |

### Map of the article

| Lesson | What you get |
|---|---|
| [[ALG-05.01]] | Both kinds of series and the doubling inverse |
| [[ALG-05.02]] | Logarithm, exponential, connected structures, subset counting |
| [[ALG-05.03]] | Square roots, powers, division with remainder |
| [[ALG-05.04]] | Interpolation and shortest recurrences |
| [[ALG-05.05]] | Far terms of a recurrence, shifted polynomials |
| [[ALG-05.06]] | Honest guessing |

Read .01 to .03 in order, since each uses the one before. Lessons .04 to .06 can be read on their own, though .05 uses the division from .03. The transform underneath is taught in [[ALG-04.05]]. The older DP view is in [[CMB-05.08]].

## When you're stuck on a problem like this

1. **Say the construction in one sentence.** "A string is empty, or a block followed by a string." Turn each "or" into a plus and each "followed by" into a product.
2. **Ask whether items are labelled.** If you must choose which names go where, use factorials.
3. **Compute the first terms by brute force** before any series work. Keep them as your test.
4. **Check the constant terms.** Inverse needs nonzero. Log and sqrt need 1. Exp needs 0.
5. **Watch the lengths.** Cut every series to the same number of terms, and no shorter than you need.
6. **Check the modulus.** These methods assume 998244353. Another modulus needs the three-prime trick from ALG-04.
7. **If no construction appears,** collect values and try [[ALG-05.06]] and [[ALG-05.04]].

## Cheat card

| You want | You write | Needs |
|---|---|---|
| Sequences of pieces $C$ | $1/(1-C)$ | $c_0 = 0$ |
| Sets of labelled pieces $D$ | $e^{D}$ | $d_0 = 0$ |
| Connected from all $H$ | $\log H$ | $h_0 = 1$ |
| Inverse step | $B \leftarrow B(2 - AB)$ | $a_0 \ne 0$ |
| Exp step | $B \leftarrow B(1 + F - \log B)$ | $f_0 = 0$ |
| Sqrt step | $B \leftarrow (B + A/B)/2$ | $a_0 = 1$ |
| $A^k$ | $c^k x^{sk} e^{k \log(A / c x^s)}$ | $k$ mod $p$ inside, mod $p-1$ on $c$ |
| Division | $\text{rev}(q) = \text{rev}(a) \cdot \text{rev}(b)^{-1}$ | $m = \deg a - \deg b + 1$ terms |
| Degree $d$ polynomial | Lagrange with $d+1$ points | distinct points |
| Order $L$ recurrence | BM on at least $2L$ terms | prime modulus |
| Term $n$ | $x^n \bmod P$, dot with first terms | $O(k^2 \log n)$ |
| $f(x+c)$ | correlate $a_j j!$ with $c^t/t!$ | $n < p$ |

**Numbers to remember.** Length $10^5$: inverse and log about 0.1 s, exp and huge power about 0.25 s on the machine used here. Transform length is at most $2^{23}$.

**The three most common bugs.** Wrong constant term, which fails silently. A series cut too short inside a Newton pass. Reducing a huge exponent by the wrong number.

**Snippets.** `series_inverse`, `series_log`, `series_exp`, `series_sqrt`, `series_pow`, `divide`, `lagrange_consecutive`, `berlekamp_massey`, `kitamasa`, `taylor_shift`, `fit_polynomial`.

### Practice assignment · Six problems

Six original tasks cover the lessons. Task 01 is open. Solve the others with the lesson closed, then compare. Each has a starter file and a local checker in the practice folder. Run `node check.mjs 01` there. All counts are modulo 998244353. You will need your own copy of the series code in each solution file, so build it once and reuse it.

#### 01 · Ribbon patterns

A ribbon of length $i$ is made of pieces laid left to right. There are $m$ piece types, each with a length and a number of colours, and two types may share a length. For **every** $i$ from 1 to $n$ print the number of different ribbons. Input `n m`, then `m` lines `length colours`. Limits $1 \le n, m, \text{length} \le 100{,}000$ and $1 \le \text{colours} < 998244353$.

```input
6 2
1 1
2 1
```

```output
1 2 3 5 8 13
```

There is one piece of length 1 and one of length 2, so the counts follow Fibonacci.

<details class="answer">
<summary>Hint</summary>

A ribbon is empty or a first piece and a ribbon. Types longer than $n$ never appear. See [[ALG-05.01]].

</details>

<details>
<summary>02 · Rowing crews</summary>

$n$ named rowers are split into crews. Everyone is in one crew and crews have no order. A crew of $k$ rowers can arrange itself in $w_k$ ways. Count the splits with arrangements. Input `n`, then $w_1 \ldots w_n$. Limits $n \le 100{,}000$ and $0 \le w_k < 998244353$.

```input
3
1 1 2
```

```output
6
```

Three singles give 1 way. A pair and a single give 3 ways, since $w_2 = 1$. One crew of three gives 2. The total is 6.

<details class="answer">
<summary>Hint</summary>

Sets of labelled pieces. Divide each $w_k$ by $k!$ first, and multiply the answer by $n!$. See [[ALG-05.02]].

</details>
</details>

<details>
<summary>03 · Token machine</summary>

For each of $m$ distinct values $v$ there are $c_v$ different tokens of that value. You draw $k$ times with replacement and add the values. For every total $0 \ldots S-1$ print the number of draw sequences. With $k = 0$ there is one empty sequence. Input `m S k`, then `m` lines `v c`. Limits $m, S \le 100{,}000$, $0 \le v \le 100{,}000$, $1 \le c \le 10^6$ and $0 \le k \le 10^{18}$.

```input
2 7 2
1 2
2 1
```

```output
0 0 4 4 1 0 0
```

One spin gives value 1 in two ways and value 2 in one way. Two spins give totals 2, 3 and 4 in 4, 4 and 1 ways.

<details class="answer">
<summary>Hint</summary>

One draw is a polynomial and $k$ draws are its $k$-th power. Test a huge $k$ with a value 0 and without it. See [[ALG-05.03]].

</details>
</details>

<details>
<summary>04 · The unmarked dial</summary>

A dial shows a number at each step, modulo 998244353. A hidden linear recurrence with constant coefficients, of order at most $t/2$, produces it. You see steps $0 \ldots t-1$. Print step $N$. Input `t N`, then the readings. Limits $t \le 1000$, $N \le 10^{18}$.

```input
6 10
0 1 1 2 3 5
```

```output
55
```

The readings are Fibonacci numbers, so step 10 is 55.

<details class="answer">
<summary>Hint</summary>

Find the shortest rule, then jump. The start values are the first terms, not the last. See [[ALG-05.04]] and [[ALG-05.05]].

</details>
</details>

<details>
<summary>05 · New year zero</summary>

A polynomial $f$ of degree $n$ has coefficients $a_0 \ldots a_n$. Print the coefficients of $g(x) = f(x + c)$, lowest first. Input `n c`, then the coefficients. Limits $n \le 100{,}000$ and $|c| \le 10^6$.

```input
2 3
5 998244349 1
```

```output
2 2 1
```

Here $f = x^2 - 4x + 5$, with $-4$ written as 998244349. Shifting by 3 gives $x^2 + 2x + 2$.

<details class="answer">
<summary>Hint</summary>

Write the binomial sum, split the factorials, and reverse one list. Make $c$ non-negative first. See [[ALG-05.05]].

</details>
</details>

<details>
<summary>06 · Harbour ledger</summary>

You have $f(0) \ldots f(t-1)$. Accept a polynomial only if at least two of the values lie beyond what its degree needs, and all agree. If accepted, print the smallest degree and $f(N)$. Otherwise print `unsure`. The zero polynomial has degree $-1$. Input `t N`, then the values. Limits $t \le 60$ and $N \le 10^{18}$.

```input
5 10
0 1 4 9 16
```

```output
2 100
```

Five values of $n^2$ give degree 2 with two spares, and $f(10) = 100$.

<details class="answer">
<summary>Hint</summary>

Take differences until a row of zeros has at least two entries. Newton's forward formula then works for any $N$. See [[ALG-05.06]].

</details>
</details>

### Where to return if you get stuck

| If this went wrong | Go back to |
|---|---|
| Counts are right for small $n$, then drift | [[ALG-05.01]] |
| Groups counted too often, or too rarely | [[ALG-05.02]] |
| A huge exponent gives nonzero totals | [[ALG-05.03]] |
| The found rule fails on a later term | [[ALG-05.04]] |
| A far term or shifted coefficient is wrong | [[ALG-05.05]] |
| A fit is accepted too easily | [[ALG-05.06]] |

### Book shelf

| Book | Where | What to read |
|---|---|---|
| generatingfunctionology | [[book:GFO:8\|ch. 1–2 (pp. 3–72)]] | From recurrences to series, both kinds |
| generatingfunctionology | [[book:GFO:78\|ch. 3 (p. 73)]] | The exponential formula |
| Concrete Mathematics | [[book:CM:333\|ch. 7 (p. 320)]] | Solving with series, convolutions |
| Mathematics for CS | [[book:MCS:743\|ch. 16 (p. 735)]] | A gentle start |
| Shoup | [[book:SHP:483\|ch. 17–18 (p. 465)]] | Polynomial arithmetic and linear sequences |
| Guide to CP | [[book:GCP:207\|§11.7 (p. 196)]] | Guessing formulas |
| Matters Computational | [[book:ARN:642\|§32.3 (p. 630)]] | Log and exp of series |
| Matters Computational | [[book:ARN:678\|§35.1 (p. 666)]] | Recurrences by polynomial powering |
