---
id: CMB-07.02
title: "Generating functions, Stirling and Bell numbers"
level: L8
hard: false
prereqs: [CMB-07.01]
cues: ["Stirling numbers", "Bell numbers", "generating functions", "set partitions", "exponential generating function"]
---

> [!story] Dividing the guests
> Four guests arrive at a hall with many identical round tables. In how many ways can they split into groups? Which group sits at which table does not matter, and neither does the order inside a group.
>
> You can list 15 ways for four guests. For ten guests there are 115,975. For a list like that one needs structure, and it comes from a small question: **what does the last guest do?** They sit alone, or they join a group that is already there.

The second half of the lesson shows a tool that answers many such questions at once: pack all the answers into one series and calculate with the series.

### The picture: the last guest at the door

> [!picture] Alone or in company
> All guests but one are already seated. The last one looks round.
>
> | In the hall | In the program |
> |---|---|
> | guests | labelled items 1 to `n` |
> | groups | blocks of a set partition |
> | the last guest opens a new group | `s[i−1][k−1]` |
> | the last guest joins one of `k` groups | `k · s[i−1][k]` |
> | all ways, with any number of groups | the Bell number |

![The last guest sits alone or joins one of the existing groups](img/stirling.svg)

### The idea in plain words

Fix the number of groups `k`. Then the last guest has either no choice (a new group) or `k` choices (one of the old ones). That gives a table that is filled row by row. The Bell number is the sum of a row.

### A tiny example by hand

{{trace: CMB-07/stirling.trace.md}}

With three guests: all together, or one alone and two together (3 ways), or all alone.

> [!pause] Predict first
> Use this row, 1, 3, 1, to compute the number of ways for four guests with exactly two groups.
>
> <details class="answer">
> <summary>Answer</summary>
>
> The last one alone: 1 way (the other three form one group). Joining one of two groups: `2·3 = 6`. Together 7.
>
> </details>

### The precise version

The **Stirling number of the second kind** `S(n, k)` counts the partitions of `n` labelled items into `k` nonempty blocks without names. `S(0, 0) = 1` and

`S(n, k) = S(n − 1, k − 1) + k · S(n − 1, k)`.

The **Bell number** is `B(n) = Σ over k of S(n, k)`: 1, 1, 2, 5, 15, 52, 203, 877 for `n = 0` to 7.

{{code: CMB-07/stirling.teach.cpp region=solve}}

There is also a direct formula. The number of functions from `n` items onto `k` **named** boxes is known from [[CMB-07.01]]. Taking away the names divides by `k!`:

`S(n, k) = (1/k!) · Σ over j of (−1)^(k−j) · C(k, j) · j^n`.

### Why it works

**In one breath.** Remove the last item. What is left is a smaller partition, and you can say in how many ways it can come from.

**In more detail.** Take a partition of `n` items into `k` blocks. If `n` forms a block of its own, removing it gives a partition of `n − 1` items into `k − 1` blocks, and each of these arises exactly once. Otherwise, removing `n` leaves `k` nonempty blocks. Each partition of `n − 1` items into `k` blocks arises `k` times, once for each block that `n` can have been in. The two cases exclude each other and cover everything.

**Check on the tiny example.** `S(4, ·) = 1, 7, 6, 1`, and the sum is 15. ✓

### What it costs

The table needs `O(n·k)` time. One row is enough as memory, if `k` runs from high to low. For a single value with a large `n`, the direct formula takes `O(k log n)`. For a **whole row** with `n = 10^5`, note that the direct formula is a convolution of `j^n/j!` and `(−1)^i/i!`. One multiplication by NTT gives the row ([[ALG-04]]).

### Example problem E1: the guests

> **Problem.** Given `n` and `k`, print `S(n, k)` and the Bell number `B(n)` modulo `10^9 + 7`.
>
> Limits in the local tests: `n ≤ 9`.
>
> Example: `4 2` gives 7 and 15.

**From first reading to a plan.** Ask two questions about every "divide into groups" problem. Are the items different? Are the groups different? The answers choose the formula, as the table below shows.

**Testing.** All set partitions are generated and counted. Edge cases are `k = 0`, `k = n` and `k > n`.

{{code: CMB-07/stirling.contest.cpp region=snippet}}

### Which kind of distribution is it?

`n` items go into `k` boxes:

| Items | Boxes | any number per box | no box empty |
|---|---|---|---|
| different | different | `k^n` | `k!·S(n, k)` |
| different | the same | `S(n, 0) + … + S(n, k)` | `S(n, k)` |
| the same | different | `C(n + k − 1, k − 1)` | `C(n − 1, k − 1)` |
| the same | the same | partitions of `n` into at most `k` parts | partitions into exactly `k` parts |

The last row belongs to [[CMB-07.06]].

**The first kind.** If the order **round the table** matters, the groups are cycles. The last guest then has `n − 1` places, to the left of each earlier guest. So `c(n, k) = c(n − 1, k − 1) + (n − 1)·c(n − 1, k)`. For `n = 4` the row is 6, 11, 6, 1, with the sum `4! = 24`. These numbers count permutations by cycles.

**What they are good for in algebra.** A power can be written with falling products: `x^n = Σ S(n, k) · x(x − 1)…(x − k + 1)`. In words: colour `n` items with `x` colours; group equal colours, and give the groups different colours. This helps with sums such as `Σ over i of i^m · C(n, i)`, because falling products cancel against binomial coefficients: `Σ over i of i(i − 1)…(i − j + 1) · C(n, i) = n(n − 1)…(n − j + 1) · 2^(n − j)`. So a sum with `n = 10^9` terms becomes one with `m + 1` terms.

### Generating functions: a clothes line for numbers

Hang the numbers `a_0, a_1, a_2, …` on the powers of `x`: `A(x) = a_0 + a_1·x + a_2·x² + …`. The `x` has no value. It only keeps the places apart. Now operations on objects become operations on series:

| Building objects | Series |
|---|---|
| choose from kind A **or** kind B | `A + B` |
| a pair of an A and a B, sizes add up | `A · B` |
| a sequence of any number of A's | `1/(1 − A)` |

**Labelled items** need one more idea. If a pair consists of a part with `i` labels and a part with `j` labels, there are also `C(i + j, i)` ways to share the labels out. Use `a_n/n!` as coefficients. Then the product produces this binomial coefficient by itself. This is the **exponential** generating function. For a **set** of A's without order, the series is `exp(A)`.

**Example: Bell numbers in one line.** A partition is a set of nonempty blocks. A nonempty block: one way for each size, series `e^x − 1`. So the Bell numbers have the series `exp(e^x − 1)`. If no block may have size 1, use `e^x − 1 − x`: `exp(e^x − 1 − x)`. For `n = 4` that gives 4: all together, or two pairs in 3 ways.

> [!pause] Quick check
> Guests form a **line** of nonempty groups, so the order of the groups matters. What is the series, and how many ways are there for 3 guests?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `1/(1 − (e^x − 1)) = 1/(2 − e^x)`. For 3 guests: `1·1! + 3·2! + 1·3! = 13`.
>
> </details>

### The "Snake Oil" method for ugly sums

Wilf gave this name to a trick that cures many sums [[book:GFO:123|(section 4.3)]]. To find `f(n) = Σ over k of (something with n and k)`:

1. Multiply by `x^n` and sum over all `n`.
2. **Exchange the two sums,** so that the one over `n` is inside.
3. Do the inner sum in closed form.
4. Do the outer sum, and read off the coefficients.

**Example.** `f(n) = Σ over k of C(k, n − k)`. Inside: `Σ over n of C(k, n − k)·x^n = x^k·(1 + x)^k`. Outside: `Σ over k of (x + x²)^k = 1/(1 − x − x²)`. That is the series of the Fibonacci numbers. Check for `n = 5`: `C(3, 2) + C(4, 1) + C(5, 0) = 3 + 4 + 1 = 8`. ✓

The trick works because the free variable `n` appears only once in the binomial coefficient, so the inner sum is easy.

### Worked example: shapes made of squares

How many shapes of `n` squares are there, up to shifting, if every row is a single unbroken bar? Call the bars from top to bottom `m₁, m₂, …`. A bar of length `m` and the next of length `n` must touch along at least one square. There are `m + n - 1` positions for that.

So a DP over "squares used, length of the last bar" counts them. For three squares: one bar of 3 gives 1, the bars 1 and 2 give 2, the bars 2 and 1 give 2, and three bars of 1 give 1. Together 6.

The numbers go 1, 2, 6, 19, 61, 196. Because the factor `m + n - 1` is so simple, the generating function is a fraction, and the numbers obey `a(n) = 5a(n-1) - 7a(n-2) + 4a(n-3)`. Check: `5 · 19 - 7 · 6 + 4 · 2 = 61`. ✓

For **all** connected shapes of squares (polyominoes) no formula is known, and nobody expects one. The restriction to bars made the problem local: the next row needs to know only the length of the last one.

### Worked example: clocks that never meet

Every whole number is odd, or divisible by 4, or leaves remainder 2 modulo 4. So the three rules `1 mod 2`, `0 mod 4`, `2 mod 4` hit each number exactly once. When does a list of rules `aᵢ mod bᵢ` do this?

Write each rule as a series: `x^a + x^(a+b) + x^(a+2b) + … = x^a/(1 − x^b)`. Every number occurs exactly once, if and only if the sum of all these fractions is `1/(1 − x)`. Two facts can be read off:

- Multiply by `1 − x` and let `x` go to 1. Then `1/b₁ + 1/b₂ + … = 1`. In the example: `½ + ¼ + ¼ = 1` ✓.
- **The largest step occurs at least twice.** Suppose only one rule had the largest step `B > 1`. Near a primitive `B`-th root of unity, only its fraction grows without limit. Nothing could cancel it, but `1/(1 − x)` stays finite there. That is a contradiction.

So no list with steps such as 2, 3, 6 that are all different can work, although `½ + ⅓ + ⅙ = 1`. The section in the book is [[book:GFO:159|§4.10, PDF pages 159–162]].

### Families that add up nicely

`(x + y)² = x² + 2xy + y²` has relatives. Let `p(n, x)` be the number of ways to split `n` people into groups and give each group one of `x` colours. For two people it is `x + x²`. Now take `x` red shades and `y` blue ones. Each person ends in a red or in a blue group. So first choose who, and then

`p(n, x + y) = sum over k of C(n, k) · p(k, x) · p(n - k, y)`.

Families with this rule are said to be of **binomial type**. The powers `x^n` belong to them, and so do the falling products `x(x-1)(x-2)…`. Their exponential generating function always has the form `e^(x·f(t))`. Here `f(t) = e^t - 1`, the series of non-empty groups. So whenever objects fall into independent pieces and each piece is coloured, you may expect this rule.

### Worked example: how large is a coefficient?

You often want only the size of a term, for example to see whether brute force is hopeless. For a series `F` with positive coefficients there is a rule of thumb by **Hayman**. Find `r` with `r·F'(r)/F(r) = n`. Then the coefficient of `x^n` is about

`F(r) / (r^n · √(2π·b))`, where `b` is `r` times the derivative of `r·F'(r)/F(r)`.

Take the arrangements that undo themselves, `F = e^(x + x²/2)`, and `n = 6`. The condition is `r + r² = 6`, so `r = 2`. Then `b = r + 2r² = 10` and `F(2) = e^4 ≈ 54.6`. The estimate is `54.6 / 64 / √(20π) ≈ 0.1076`. Times `6! = 720` that gives 77.5. The true number is 76.

For `F = e^x` the same rule gives Stirling's formula for `n!`. It fails for series with a finite radius such as `1/(1-x)`, where the nearest singularity decides the size.

### Where the picture breaks

> [!picture] Where the hall differs
> The words "different" and "the same" decide everything.
>
> | The picture suggests | What is true |
> |---|---|
> | the guests are people, so different | in many problems the items are equal balls; then partitions of a number are asked for |
> | a table may be empty | blocks are never empty; "at most `k`" needs a sum |
> | each group can have any size | with a limit on the size, count over the block of the last item |
> | the series has a value | it is only a container; whether it converges does not matter |

### Mistakes and misconceptions

> [!watch] Multiplying by `k!` without need, or forgetting it
> "Into `k` teams" with names needs `k!·S(n, k)`. For 4 guests and 2 named teams that is 14, not 7.

> [!watch] Dividing `k^n` by `k!`
> `2^4/2! = 8`, but the right number of partitions into at most 2 blocks is `1 + 7 = 8`. This agrees by luck. For `3^4/3! = 13.5` it is not even whole. Ways with empty boxes have fewer different renamings.

> [!watch] Taking the ordinary series for labelled items
> `1/(1 − x)²` counts pairs of sizes, `n + 1` for the size `n`. Labelled items can be shared out in `2^n` ways. With `e^x·e^x = e^(2x)` this comes out right.

> [!watch] Updating the row in the wrong direction
> With one array, `s[k] = s[k−1] + k·s[k]` must run from high `k` to low. Upwards, `s[k − 1]` is already the new value.

> [!watch] Setting `S(0, 0)` to 0
> Every entry is built from the ones above it. With 0 at the top the whole table is 0, `S(5, 2) = 15` too. There is exactly one way to divide nobody into no groups: set it to 1.

> [!watch] Reducing `j^n` with `n mod p`
> Exponents go modulo `p − 1`, if `j` is not a multiple of `p`. For normal sizes, use fast powers with the real `n`.

> [!watch] Mixing the two kinds of Stirling numbers
> `S(4, 2) = 7` counts groups, `c(4, 2) = 11` counts seatings round tables. With three people at a table there are two different orders.

### Check yourself

**1. Compute by hand.** `S(5, 2)` and `S(5, 3)`.

<details class="answer">
<summary>Answer</summary>

`1 + 2·7 = 15` and `7 + 3·6 = 25`.

</details>

**2. Predict.** What is `S(n, 2)` in general?

<details class="answer">
<summary>Answer</summary>

`2^(n−1) − 1`. Item 1 is in some block. Each other item is with it or not, but not all of them.

</details>

**3. True or false.** `B(n + 1) = Σ C(n, k)·B(k)`.

<details class="answer">
<summary>Answer</summary>

True. Look at the block of the item `n + 1`. The `k` items outside this block are chosen in `C(n, k)` ways and partitioned in `B(k)` ways.

</details>

**4. Compute by hand.** The coefficient of `x^4` in `1/((1 − x)(1 − x²))`.

<details class="answer">
<summary>Answer</summary>

3. It counts the ways to pay 4 with coins 1 and 2: `1+1+1+1`, `1+1+2`, `2+2`.

</details>

**5. Find the bug.** A program for "at most `k` groups" prints `S(n, k)`.

<details class="answer">
<summary>Answer</summary>

`S(n, k)` is for **exactly** `k` groups. "At most" also allows fewer, so add `S(n, 0)` to `S(n, k)`. For `n = 3`, `k = 2` that is `0 + 1 + 3 = 4`.

</details>

**6. What changes if.** no two **consecutive** numbers may be in the same block?

<details class="answer">
<summary>Answer</summary>

The answer for exactly `k` blocks is `S(n − 1, k − 1)`. The item `n` may not join the block of `n − 1`, so it has only `k − 1` choices, and the recurrence shifts by one.

</details>

**7. Explain it back.** Why does the exponential series divide by `n!`?

<details class="answer">
<summary>Answer</summary>

So that the product of two series produces `C(i + j, i)`, the number of ways to share the labels between the two parts.

</details>

### Change one thing

Each group may have at most 3 members. Predict the recurrence for the total number of ways.

Look at the group of the last guest. It has 1, 2 or 3 members: `a(n) = a(n − 1) + (n − 1)·a(n − 2) + C(n − 1, 2)·a(n − 3)`. This is what the series `exp(x + x²/2 + x³/6)` says. For `n = 4`: `5 + 3·2 + 3·1 = 14`. All 15 partitions except the one with four together. ✓

### Quick recap

- What does the last item do? That question gives both Stirling recurrences.
- First decide what is labelled: the items, the boxes, both or neither.
- Ordinary series for equal items, exponential series for labelled ones.
- Sequence: `1/(1 − A)`. Set of labelled objects: `exp(A)`.
- Ugly sums: hang them on `x^n` and exchange the sums.
