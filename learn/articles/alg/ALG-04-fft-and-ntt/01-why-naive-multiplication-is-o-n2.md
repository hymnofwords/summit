---
id: ALG-04.01
title: "Why naive multiplication is O(n²)"
level: L7
hard: false
prereqs: [DP-08]
cues: ["polynomial multiplication", "convolution", "O(n^2)", "Karatsuba", "coefficient pairs"]
---

> [!story] The catering list
> A caterer has a price list of starters and a price list of mains. For every total price, they want to know how many different two-course meals cost exactly that much. The natural way is to take every starter with every main and put a tally mark beside the total. With ten of each, that is a hundred marks.
>
> With a hundred thousand of each, it is ten billion marks. On this machine, the double loop on two lists of 10^5 numbers took 6.55 seconds. A typical limit is 1 or 2 seconds. The transform built in the next lessons did the same job in 0.15 seconds.

This lesson looks at the job itself: what is being computed, why the direct way needs so many steps, and where there is room to save.

### The picture: a multiplication table read along its diagonals

> [!picture] Every pair lands on one diagonal
> Write the first list down the side of a table and the second list across the top. Fill each cell with the product of its row and its column. The cells whose row number and column number add up to the same `k` lie on one slanted line. The answer for `k` is the sum along that line.
>
> | In the table | In the program |
> |---|---|
> | row `i` | the coefficient `a[i]` |
> | column `j` | the coefficient `b[j]` |
> | the cell | the product `a[i]*b[j]` |
> | the slanted line `i + j = k` | everything that is added into `c[k]` |
> | the number of cells | the running time, `n·m` |

![A grid of products; cells with the same i + j lie on one diagonal, and the number of cells is the work](img/naive.svg)

### The idea in plain words

Multiplying two polynomials means multiplying every term of one by every term of the other, then collecting terms with equal powers. The powers add: `x^2 · x^3 = x^5`. So the product `a[i]·b[j]` belongs to position `i + j`. This "multiply all pairs, group by the sum of the indices" operation is called a **convolution**.

It appears far from polynomials too. Whenever a question says "over all ways to split a total `k` into a part from here and a part from there", you are looking at one.

### A tiny example by hand

Take `A(x) = 1 + 2x` and `B(x) = 3 + x`. As lists of coefficients, lowest power first, they are `a = [1, 2]` and `b = [3, 1]`.

> [!pause] Predict first
> How many cells does the table have, and how many different powers can the answer contain?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Four cells, because each of the 2 terms meets each of the 2 terms. The powers run from 0 + 0 to 1 + 1, so there are only three of them: 0, 1 and 2. Two cells must share a power.
>
> </details>

{{trace: ALG-04/naive.trace.md}}

Two rows of the trace have power 1. They are added together: `1 + 6 = 7`. The result is `[3, 7, 2]`, which stands for `3 + 7x + 2x²`.

You can test this with any value of `x`. At `x = 1`, the factors are 3 and 4, and the product gives `3 + 7 + 2 = 12`. At `x = 10`, they are 21 and 13, and the product gives `3 + 70 + 200 = 273 = 21 · 13`. Keep this trick: **checking one value is a cheap test of a whole product**. The next lesson turns it into the main idea.

### The precise version

Let `a` have length `n` and `b` have length `m`, with `n, m ≥ 1`. Their convolution `c` has length `n + m − 1`, and

`c[k] = Σ a[i]·b[k − i]`, over every `i` with `0 ≤ i < n` and `0 ≤ k − i < m`.

In words: `c[k]` collects every pair of positions that add up to `k`. The largest index is `(n − 1) + (m − 1) = n + m − 2`, and counting index 0 gives the length `n + m − 1`.

{{code: ALG-04/naive.teach.cpp region=solve}}

Follow the code from the top:

1. The vector `c` gets its final length at once, filled with zeros. Every cell will be **added** to it, so it must start at zero.
2. The outer loop picks a term of `a`, the inner loop a term of `b`.
3. `c[i + j] += a[i] * b[j]` puts the product on its diagonal. Nothing else decides where a product goes.

### Why it works

**In one breath.** Each pair of terms is visited once, and its product is added at the only place it belongs.

**In more detail.** Expand the product with the distributive law: `(Σ a[i]x^i)(Σ b[j]x^j)` becomes the sum of `a[i]·b[j]·x^(i+j)` over all pairs `(i, j)`. No pair is missing and none appears twice, because the two loops visit each pair exactly once. Collecting equal powers gives the coefficient of `x^k` as the sum over pairs with `i + j = k`. That is the definition of `c[k]`, and it is the sum the code builds.

**Check on the tiny example.** For `k = 1` the pairs are `(0, 1)` and `(1, 0)`, giving `1·1 + 2·3 = 7`. ✓

### What it costs

There are `n·m` pairs, and each takes constant time, so the cost is `O(n·m)`. When both lists have length `n`, this is `O(n²)`. The memory is `O(n + m)`.

These are measured times for two lists of equal length, next to the transform from [[ALG-04.03]]:

| length of each list | pairs | double loop | transform |
|---:|---:|---:|---:|
| 1,000 | 10^6 | 0.0007 s | 0.0011 s |
| 10,000 | 10^8 | 0.069 s | 0.015 s |
| 100,000 | 10^10 | 6.55 s | 0.15 s |

Look at the first row. For short lists the double loop **wins**, because it has almost no overhead. Libraries use it below a threshold, often when the shorter list has at most about 60 elements.

Also look at the size of the numbers. Each `c[k]` is a sum of at most `min(n, m)` products. With `n = 10^5` and values up to `10^6`, that is up to `10^5 · 10^12 = 10^17`. This fits in `long long`, whose limit is about `9.2·10^18`. With values up to `10^7`, the bound becomes `10^19` and no longer fits.

### Example problem E1: the catering list

> **Problem.** You are given the coefficients of two polynomials, lowest power first. Print the coefficients of their product.
>
> Limits in the local tests: up to 12 coefficients in each, values from −100 to 100.
>
> Example: `[1, 2]` and `[3, 1]` give `3 7 2`.

**From first reading to a plan.** The statement asks for every coefficient, not one of them. The small limits allow at most 144 products, so the double loop is right. The bound on a single answer is `12 · 100 · 100 = 120,000`, which even a 32-bit integer holds. No cleverness is needed, and reaching for a transform here would only add risk.

**Testing.** The teaching and contest versions are compared with a separate brute force that evaluates the defining sum for each `k` directly.

{{code: ALG-04/naive.contest.cpp region=snippet}}

### Where the direct method wastes work

The answer has only `n + m − 1` numbers, but we do `n·m` multiplications to find them. That gap is a hint that something is being repeated. It is not a proof that we can do better, but two better methods do exist.

**Karatsuba's method: three products instead of four.** Split each list into a low half and a high half: `A = A0 + A1·x^h` and `B = B0 + B1·x^h`. The product seems to need four half-size products: `A0B0`, `A0B1`, `A1B0` and `A1B1`. But the two middle ones are only needed as a sum, and

`A0B1 + A1B0 = (A0 + A1)(B0 + B1) − A0B0 − A1B1`.

So three half-size products are enough. On the tiny example: `A0B0 = 3`, `A1B1 = 2`, and `(1 + 2)(3 + 1) = 12`. The middle term is `12 − 3 − 2 = 7`. ✓

Applying the same trick inside each half-size product gives `T(n) = 3T(n/2) + O(n)`, which is `O(n^1.585)`. For `n = 10^5` that is about `8·10^7` basic steps instead of `10^10`. Its advantage is that it uses only addition, subtraction and multiplication, so it stays exact and works under any modulus.

**The transform: change the representation.** The next lesson does not speed up the pairs. It avoids them, by describing each polynomial in a form where multiplication takes one step per number.

> [!pause] Which one would you pick?
> Two lists of 50 numbers, multiplied once. Double loop, Karatsuba or transform?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The double loop. It does 2,500 multiplications, far below a millisecond. The other two are correct as well, but they are longer to write and slower at this size.
>
> </details>

### Where the picture breaks

> [!picture] Where the table stops matching the task
> The table is a good way to see the sum. It is a poor guide to these points.
>
> | The picture suggests | What is true |
> |---|---|
> | the diagonals are all equally long | the end diagonals have one cell; the middle ones have `min(n, m)` |
> | you must fill the table to read a diagonal | the transform finds every diagonal sum without filling it |
> | only products can go in the cells | a different rule per cell, such as a maximum, has the same shape but the transform does not apply |
> | the lists must be equally long | they need not be; a list of length 5 against one of length 10^6 is cheap with two loops |

### Mistakes and misconceptions

> [!watch] Giving the result length `n + m`
> `[1, 2]` times `[3, 1]` prints `3 7 2 0`. The degrees are 1 and 1, so the product has degree 2 and three coefficients. The extra zero is harmless inside a program, but a judge that compares output exactly rejects it. Use `n + m − 1`.

> [!watch] Writing into `c[k]` with `=` instead of `+=`
> On the tiny example, position 1 first receives 1 and is then overwritten by 6. The output is `3 6 2`. Every diagonal with more than one cell must be summed.

> [!watch] Storing the sums in 32 bits
> Take two lists with 1,000 entries, all equal to 2,000. The middle coefficient is `1000 · 4,000,000 = 4·10^9`, above the `int` limit of `2,147,483,647`. Each single product fits, so the first small tests pass. Bound the **sum**, not the product.

> [!watch] Reading the coefficients in the wrong order
> A statement may list the highest power first. If only one list is reversed, `[1, 2]` and `[1, 3]` give `1 5 6` instead of `3 7 2`. Decide on one order, write it down, and reverse the input if needed. Reversing both inputs reverses the output.

> [!watch] Confusing convolution with a pointwise product
> Multiplying entries at the same position gives `[1·3, 2·1] = [3, 2]`. That pairs position 0 with position 0 and position 1 with position 1. It answers a different question and misses every pair with `i ≠ j`.

> [!watch] Reducing modulo `p` too rarely
> With values below `998244353`, one product is just under `10^18`. A `long long` holds nine such products, but the tenth can overflow. Reduce after every addition of a product, or accumulate in a wider type with a stated bound.

> [!watch] Believing that fewer output numbers must mean less work
> "There are only `2n` answers, so it must be possible in `O(n)`" is not a proof. The answer size gives a lower limit on the time. It does not give a method. Quote an algorithm, and its cost, before you rely on it.

### Check yourself

**1. Predict.** What is `(1 + x)(1 + x)` as a list of coefficients?

<details class="answer">
<summary>Answer</summary>

`[1, 2, 1]`. Power 1 is reached in two ways, `1·x` and `x·1`, so its two products are added.

</details>

**2. True or false.** Multiplying polynomials with 4 and 7 coefficients gives 11 coefficients.

<details class="answer">
<summary>Answer</summary>

False. It gives `4 + 7 − 1 = 10`. The highest power is `3 + 6 = 9`, and powers 0 to 9 are ten numbers.

</details>

**3. Compute by hand.** Convolve `[2, 0, 1]` with `[1, 4]`.

<details class="answer">
<summary>Answer</summary>

`[2, 8, 1, 4]`. The entry 2 contributes `2, 8` at positions 0 and 1. The zero contributes nothing. The entry 1 contributes `1, 4` at positions 2 and 3. Check at `x = 1`: `3 · 5 = 15 = 2 + 8 + 1 + 4`.

</details>

**4. Find the bug.** A learner loops `k` from 0 to `n + m − 2` and `i` from 0 to `k`, adding `a[i]*b[k-i]`.

<details class="answer">
<summary>Answer</summary>

The loops are not cut to the valid range. For `k = 2` and `i = 2` with two-element lists, `a[2]` does not exist. Restrict `i` to `max(0, k − m + 1) ≤ i ≤ min(k, n − 1)`.

</details>

**5. Estimate the cost.** The lists have lengths 5 and 10^6. Is the double loop acceptable?

<details class="answer">
<summary>Answer</summary>

Yes. It does `5·10^6` multiplications, a few milliseconds. The cost is `n·m`, not the square of the longer length.

</details>

**6. What changes if.** the values can be negative?

<details class="answer">
<summary>Answer</summary>

Nothing in the method. Diagonal sums may cancel, so a coefficient can be zero even though its products are not. The bound for overflow uses absolute values.

</details>

**7. Explain it back.** In two sentences, say why the direct method takes `n·m` steps and why that does not settle the matter.

<details class="answer">
<summary>Answer</summary>

It creates every product of a term from `A` and a term from `B`, and there are `n·m` of them. The answer only needs sums of products, and sums can be found without listing every product, as Karatsuba's three-for-four trade shows.

</details>

### Change one thing

Suppose only the coefficient `c[k]` for a single `k` is wanted. Predict the cost before reading on.

One diagonal has at most `min(n, m)` cells, so a single loop is enough: `O(min(n, m))`. The transform would be wasteful. It pays only when many or all of the coefficients are needed.

### Quick recap

- A convolution adds `a[i]·b[j]` into position `i + j`.
- The result of lengths `n` and `m` has length `n + m − 1`.
- The double loop costs `O(n·m)` and is the best choice for short lists.
- Bound the sums before you choose a type.
- Karatsuba needs three half-size products instead of four. The transform avoids the pairs altogether.

Skiena lists more places where this shape hides: integer multiplication, comparing two signals at every shift, moving averages and string matching [[book:ADM:179|(p. 163 printed)]]. Next, [[ALG-04.02]] finds a form in which multiplying is easy.
