---
id: CMB-04.05
title: "Identities (hockey stick, Vandermonde)"
level: L5
hard: false
prereqs: [CMB-04.04]
cues: ["sum of binomials", "hockey stick identity", "Vandermonde convolution", "sum of C(i,k) over i", "simplify a double sum", "prefix sums in Pascal triangle", "combinatorial identity"]
---

> [!story] The staircase of boxes
> A warehouse stacks crates in triangles, then stacks the triangles into pyramids. A manager asks how many crates are in layers `l` to `r` of a huge pyramid, for thousands of different `l` and `r`.
>
> Adding layer by layer is too slow. But the sum of a whole column of Pascal's triangle is a single entry, one row further down.

Many counting solutions produce a **sum of binomial coefficients**. A small number of identities collapse those sums into one or two terms. Knowing them turns `O(n^2)` into `O(1)`.

### The picture: the hockey stick

> [!picture] A stick drawn in Pascal's triangle
> Run down a column of the triangle, then step once down and to the right. The column entries add up to that last entry. The highlighted shape looks like a hockey stick.
>
> | In the triangle | In the formula |
> |---|---|
> | a column `k` | `C(i, k)` for growing `i` |
> | from row `k` to row `r` | the handle |
> | one row down, one right | the blade, `C(r+1, k+1)` |
> | a partial handle | difference of two blades |
> | each step | Pascal's rule |

![Pascal's triangle rows 0 to 6 with a column highlighted and its sum.](img/identity.svg)

### The idea in plain words

**Pascal's rule** says `C(n+1, k+1) = C(n, k) + C(n, k+1)`: each entry is the sum of the two above it. Apply it repeatedly to the right-hand term and the whole column appears.

**Vandermonde** says: choosing `k` people from two groups is the same as choosing some from the first and the rest from the second.

### A tiny example by hand

Add column `k = 2` down the rows.

> [!pause] Before the table: predict
> What is `1 + 3 + 6 + 10`?

{{trace: CMB-04/identity.trace.md}}

The running total always equals `C(i+1, 3)`, the entry one row down and one column right.

Why does the sum appear in exactly that place? `C(7, 3) = 35` counts the ways to choose three of the numbers 1 to 7. Sort the choices by their **largest** number. If it is 5, the other two come from 1 to 4, which gives `C(4, 2) = 6` ways. The largest number can be 3, 4, 5, 6 or 7. That gives `1 + 3 + 6 + 10 + 15`, the column you have just added.

### The precise version

**Hockey stick.** `C(k,k) + C(k+1,k) + ... + C(r,k) = C(r+1, k+1)`.
**Range form.** `C(l,k) + ... + C(r,k) = C(r+1,k+1) - C(l,k+1)`.
**Vandermonde.** `sum over i of C(a,i) C(b,k-i) = C(a+b, k)`.
**Row sum.** `sum over k of C(n,k) = 2^n`.
**Alternating row sum.** `sum (-1)^k C(n,k) = 0` for `n >= 1`.

{{code: CMB-04/identity.teach.cpp region=solve}}

Rules to remember:

1. `C(n, k) = 0` **when** `k > n`**,** so the range form works for any `l`.
2. **Factorials must reach** `r + 1`**.**
3. **Keep subtractions non-negative** under the modulus.
4. **Check identities on tiny values** before trusting them.

### Why it works

**In one breath.** The right-hand side counts subsets by their largest element, and the left adds up those groups.

**Proof of the hockey stick.** Count the `(k+1)`-element subsets of `{0, ..., r}`: there are `C(r+1, k+1)`. Group them by their largest element `i`. The other `k` elements come from `{0, ..., i-1}`, so there are `C(i, k)` such subsets. Summing over `i` from `k` to `r` gives the identity. The range form subtracts the groups with `i < l`, which total `C(l, k+1)`.

**Proof of Vandermonde.** Split the pool of `a + b` people into a first group of `a` and a second of `b`. A committee of `k` takes some `i` from the first and `k - i` from the second, counted `C(a,i) C(b,k-i)` ways. Every committee has one such `i`.

**Check on the tiny example.** `1 + 3 + 6 + 10 = 20 = C(6,3)`. ✓

### What it costs

`O(n)` to build factorials, `O(1)` per query after. A direct loop would be `O(r - l)` per query; with `10^5` queries over ranges of `10^5`, that is `10^10` steps against `10^5`.

### Example problem E1: the pyramid

> **Problem.** For each query print `C(l,k) + C(l+1,k) + ... + C(r,k)` modulo `10^9 + 7`.
>
> Limits: `q ≤ 2 * 10^5`, `0 ≤ l ≤ r ≤ 4 * 10^5 - 1`, `0 ≤ k ≤ 4 * 10^5`.
>
> Example: `l = 2, r = 5, k = 2` gives `20`.

**Plan.** Factorials once, then two binomials per query.

**Testing.** The program was compared with a Pascal table up to row 200, including `k > r`.

**Contest version.**

{{code: CMB-04/identity.contest.cpp region=snippet}}

### Worked example: a weighted sum

`sum over k of k x C(n, k)` equals `n x 2^(n-1)`. Proof: choose a committee and then a chair. Picking the chair first gives `n` choices and `2^(n-1)` ways to fill the rest. For `n = 3`: `3 + 6 + 3 = 12 = 3 * 4`.

Similarly `sum k (k-1) C(n,k) = n (n-1) 2^(n-2)`.

### Worked example: sum of squares of a row

`sum of C(n,i)^2 = C(2n, n)`. It is Vandermonde with `a = b = n` and `k = n`, since `C(n, n-i) = C(n, i)`. For `n = 3`: `1 + 9 + 9 + 1 = 20 = C(6,3)`. ✓

### Sums over pairs

The number of monotone paths from `(0,0)` to a cell in the rectangle `[0..a] x [0..b]`, summed over all cells, is `C(a+b+2, a+1) - 1`. It follows from applying the hockey stick twice. For `a = b = 1` the cells give `1 + 1 + 1 + 2 = 5 = C(4,2) - 1`. ✓

A rectangle sum over `[x1..x2] x [y1..y2]` then comes from four prefix values by inclusion–exclusion, the same as with 2-D prefix sums.

### Finding an identity

When a sum appears, try in order:

1. **Compute small values** and look for a known sequence.
2. **Read it as a story:** what is being chosen twice?
3. **Match a standard shape:** hockey stick (upper index varies), Vandermonde (two lower indices add to a constant), row sum (lower index varies over all).
4. **Use** `k C(n,k) = n C(n-1,k-1)` to remove a factor of `k`.

The absorption rule in step 4 is worth memorising. For example `C(n,k) / (k+1) = C(n+1,k+1) / (n+1)`, which removes a division inside a sum.

### Worked example: a product inside the sum

What is `1·4 + 2·3 + 3·2 + 4·1`? That is `4 + 6 + 6 + 4 = 20`. In general, the sum of `i · (n - i)` is `C(n+1, 3)`, here `C(6, 3) = 20`. ✓

The story behind it: choose three numbers from `0, 1, …, n`. Let the middle one be `i`. Below it there are `i` numbers, above it `n - i`. So group by the **middle** element, and the sum appears.

Whenever a sum contains "ways to the left times ways to the right", ask which element stands in the middle.

### Worked example: squares in front

`sum of k² · C(n, k) = n(n+1) · 2^(n-2)`. For `n = 4`: `1·4 + 4·6 + 9·4 + 16·1 = 80`, and `4 · 5 · 4 = 80`. ✓

The proof uses `k·C(n, k) = n·C(n-1, k-1)`, which is called **absorption**. Split `k² = k(k-1) + k`. The first part becomes `n(n-1)·C(n-2, k-2)`, with sum `n(n-1)·2^(n-2)`. The second gives `n·2^(n-1)`. Together `n·2^(n-2) · (n - 1 + 2)`.

So: write a power of `k` as a sum of `k`, `k(k-1)`, `k(k-1)(k-2)`, …, and each piece disappears into the binomial.

### Sums that a machine can prove

Two questions can be answered by an algorithm, and you should know that they exist.

**Is there a closed form for a partial sum?** Look for a function `T` with `T(k+1) - T(k) = t(k)`. Then the sum collapses. For `t(k) = k · k!` take `T(k) = k!`, since `(k+1)! - k! = k · k!`. So `1·1! + 2·2! + 3·3! = 4! - 1 = 23`. ✓ If the quotient `t(k+1)/t(k)` is a fraction of polynomials, **Gosper's method** finds such a `T` or proves that none exists.

**Is an identity true for all** `n`**?** Divide so that the right side is 1. Then find a companion `G` with `F(n+1, k) - F(n, k) = G(n, k+1) - G(n, k)`. Summed over all `k`, the right side collapses to 0. So the sum does not depend on `n`, and one test at `n = 0` finishes the proof. This is the **WZ method**. For `F = C(n, k) / 2^n` the companion is `G = -C(n, k-1) / 2^(n+1)`. Check it with `n = 2, k = 1`: left `3/8 - 2/4 = -1/8`, right `-2/8 + 1/8 = -1/8`. ✓

### Where the picture breaks

> [!picture] Where the stick stops fitting
> Identities need exact shapes.
>
> | The picture says | What to remember |
> |---|---|
> | the column is complete | a stepping column, `C(i, k)` for even `i` only, has no single-term form |
> | the lower indices sum to `k` | if both upper and lower vary, look for a different identity |
> | there is a closed form | a partial row sum `sum_{k<=m} C(n,k)` has none; answer offline instead |
> | exact arithmetic | under a small modulus, use Lucas, [[NT-05.02]] |

### Mistakes and misconceptions

> [!watch] One row too high
> `C(2,2) + C(3,2) + C(4,2) = 1 + 3 + 6 = 10`. That is `C(5, 3)`, not `C(4, 3) = 4`. The result stands one row **below** the last term and one column to the right. Check it with two terms before you use it.

> [!watch] Subtracting the wrong start
> For the rows 3 to 4 in column 2 the sum is `3 + 6 = 9`. You must remove everything up to row 2, and that is `C(3, 3) = 1`: `10 - 1`. With `C(2, 3) = 0` row 2 stays in the sum. For rows `l` to `r`, subtract `C(l, k + 1)`.

> [!watch] Looking for a formula for part of a row
> The whole row gives `2^n`. For the first few entries, such as `C(10,0) + … + C(10,4)`, no simple closed formula is known, and guesses like "half of it" fail. Add them up in a loop, or update the sum from one query to the next.

> [!watch] Reading outside for impossible choices
> In `sum C(4, i) · C(3, 5 - i)`, `i = 0` asks for `C(3, 5)`, and `i = 6` for a negative index. Both are 0, since nobody can choose 5 of 3. Let the function return 0, instead of reading `fact[-2]`.

> [!watch] Vandermonde with two rising indices
> In `sum C(4, i) · C(3, i)` the lower numbers do not add up to a constant. Turn one round: `C(3, i) = C(3, 3 - i)`. Now `i + (3 - i) = 3`, and the sum is `C(7, 3) = 35`.

> [!watch] A table that is one row too small
> The sum up to row `r` needs the entry in row `r + 1`. With `r = 10^6` and factorials up to 10^6, the last query reads outside. Allocate `r + 2` entries.

> [!watch] Not recognising the stick when both numbers grow
> `C(2,0) + C(3,1) + C(4,2) = 1 + 3 + 6` looks like a new kind of sum. Turn each term round: `C(3,1) = C(3,2)` and `C(4,2)` stays, so it is the column 2 again and gives `C(5, 2) = 10`. Try the symmetry before you give up.

### Check yourself

**1. Predict.** `C(1,1) + C(2,1) + C(3,1) + C(4,1)`?

<details class="answer">
<summary>Blade</summary>

`C(5,2) = 10`.

</details>

**2. True or false.** `sum_i C(4,i) C(3,2-i) = 21`.

<details class="answer">
<summary>Vandermonde</summary>

True: `C(7,2)`.

</details>

**3. Find the bug.** `C(r, k+1) - C(l, k+1)`.

<details class="answer">
<summary>Blade row</summary>

The first term needs the row below the last one: `C(r+1, k+1) - C(l, k+1)`.

</details>

**4. What changes if...** the sum is over `k` of `C(n,k) 3^k`?

<details class="answer">
<summary>Binomial theorem</summary>

`4^n`, by the binomial theorem: `(1 + 3)^n`.

</details>

**5. Compute by hand.** `sum k C(4,k)`.

<details class="answer">
<summary>n 2^(n-1)</summary>

`32`: `n · 2^(n-1) = 4 · 8`. Choose a group and its leader, or first the leader and then the rest.

</details>

**6. Explain it back.** Why group by the largest element?

<details class="answer">
<summary>Disjoint cases</summary>

Every subset has exactly one largest element, so each is counted once and none is lost.

</details>

### Worked example: the pyramid of crates

Layer `i` of a triangular pyramid holds `C(i+1, 2)` crates: `1, 3, 6, 10, 15`. The first five layers hold `C(7, 3) - C(2, 3) = 35` crates, and indeed `1 + 3 + 6 + 10 + 15 = 35`. Layers 3 to 5 hold `C(7,3) - C(4,3) = 35 - 4 = 31`: check `6 + 10 + 15 = 31`.

### Sums of powers through columns

Polynomials can be written in the binomial basis. Since `i^2 = 2 C(i,2) + C(i,1)`, the sum of squares up to `n` is `2 C(n+1, 3) + C(n+1, 2)` by two hockey sticks. For `n = 4`: `2 * 10 + 10 = 30 = 1 + 4 + 9 + 16`. The same works for any polynomial: convert to the basis `C(i, j)`, then raise each lower index by one.

### A sum that needs Vandermonde in disguise

Count the ways to deal a team of `k` with exactly a captain from the first group of `a`, the rest from `a + b` people without restriction on the other members: fix the captain, `a` choices, then choose `k - 1` from the remaining `a + b - 1`. Writing the same count by the number `i` of other members from the first group gives `a x sum C(a-1, i) C(b, k-1-i)`, and Vandermonde collapses it to `a x C(a+b-1, k-1)`.

### Checking identities by machine

Write a loop over all `n, k <= 30`, compare left and right, and print the first failure. It takes a minute and catches every off-by-one in the upper index. Do this before building a solution on an identity you half remember.

### Change one thing

Replace `C(i, k)` by `C(i, k) x C(n - i, m)` and sum over `i`. Predict. It is another Vandermonde-type identity: the answer is `C(n+1, k+m+1)`.

### Variants and extensions

- **Proof by generating functions.** Compare coefficients of `(1 + x)ᵐ(1 + x)ⁿ = (1 + x)ᵐ⁺ⁿ`. Vandermonde's identity appears ([[ALG-05.01]]).
- **Two rules for tidying up.** `k·C(n, k) = n·C(n − 1, k − 1)` pulls a factor out of a sum. `C(n, k) = C(n, n − k)` turns the index round.
- **Many partial row sums.** For `S(n, k) = C(n, 0) + … + C(n, k)`: `S(n + 1, k) = 2S(n, k) − C(n, k)`. Sort the queries and move `n` and `k` step by step, as in Mo's algorithm ([[DS-11.04]]).
- **Stirling and Eulerian numbers** have their own identities.

### What to practise next

- Prove Vandermonde for `a = b = 2`.
- Check the rectangle sum for `a = 2, b = 1`.
- Continue with restricted permutations.

### Quick recap

- Column sum: `C(r+1,k+1)`.
- Two groups: Vandermonde.
- `k C(n,k)`: absorb the `k`.
- Test on small values first.
