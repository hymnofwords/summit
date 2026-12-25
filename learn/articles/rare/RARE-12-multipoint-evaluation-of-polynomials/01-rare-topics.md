---
id: RARE-12.01
title: "Evaluating a polynomial at many points"
level: L8
hard: false
prereqs: [ALG-04]
cues: ["multipoint evaluation", "subproduct tree", "polynomial remainder", "power series inverse", "fast interpolation"]
---

> [!story] A million questions about one formula
> A weather model describes a day's temperature curve by one polynomial with a hundred thousand coefficients. A hundred thousand sensors each want the value of that curve at their own moment. The formula is the same for everyone; only the moment changes.
>
> Asking each sensor to work through the whole formula costs a hundred thousand steps a hundred thousand times over: ten billion operations. The work is nearly identical from sensor to sensor, and none of it is shared.

**Multipoint evaluation** computes `P(x_1), P(x_2), …, P(x_m)` together, in about `O((n + m) log² m)` time modulo an NTT-friendly prime, instead of `O(n·m)`. The tools are a **tree of products** of the factors `(x − x_i)` and **polynomial remainder**. Run backwards, the same tree gives **fast interpolation**: from values back to coefficients.

You need one fact from earlier: the number-theoretic transform multiplies two polynomials of total size `s` modulo `998244353` in `O(s log s)` (see [[ALG-04]]). Everything here is built from that one routine.

### The picture: a sorting office that shrinks the parcel

> [!picture] Sorting office of remainders
> The post for a whole region goes to one regional office, which keeps only what its streets need and sends smaller bags down to district offices.
>
> | At the sorting office | In the mathematics |
> |---|---|
> | the whole bag of mail | the polynomial P |
> | an office serving some streets | a tree node holding some points |
> | the list of streets served | the product of (x − x_i) over those points |
> | keeping only what matters here | taking P modulo that product |
> | the two branch offices | the two halves of the point list |
> | delivery at one door | the value P(x_i) |

![A remainder is a smaller parcel that carries the same information for the points below.](img/multipoint.svg)

### The idea in plain words

Dividing `P(x)` by `(x − a)` leaves the constant `P(a)`. More generally, dividing by a product `M(x) = (x − a)(x − b)…` leaves a remainder `R` of degree below the number of factors, and `R(a) = P(a)`, `R(b) = P(b)`, and so on. So a long polynomial can be replaced by a short one without changing any value we care about.

Do this in halves. Reduce `P` by the product over all points. Then reduce that result by the product over the left half for the left points, and by the product over the right half for the right points. Keep halving. Each level works with shorter polynomials, and there are only about `log m` levels.

### A tiny example by hand

Take `P(x) = x³ + 2x + 1` and the points `1, 2, 3, 4`. Evaluate it through the tree instead of four times directly.

> [!pause] Before the table: predict
> What is the degree of the remainder left for the two points 1 and 2?

> [!pause] Predict first
> What is the product node for the points 1 and 2, and how could you get the value at 2 from the remainder alone?

<details class="answer">
<summary>Then check</summary>

The node is `x² − 3x + 2`. The remainder is `9x − 5`, and at `x = 2` it gives 13, which equals `8 + 4 + 1`.

</details>

{{trace: RARE-12/multipoint.trace.md}}

Degree at most 1: a line through the two required values.

### The precise version

**The product tree.** A leaf for point `x_i` stores `x − x_i`. An inner node stores the product of its two children. The root stores `M(x) = Π (x − x_i)`, of degree `m`. Building it costs one multiplication per node.

**The descent.** At the root replace `P` by `R = P mod M`. At a node holding remainder `R`, give the left child `R mod M_left` and the right child `R mod M_right`. At a leaf the remainder is a constant, and that constant is `P(x_i)`.

**Block leaves.** Divisions have large constant factors. Once a node has at most 16 points, evaluate its short remainder at each of them with **Horner's rule**, `value = value·x + coefficient`, from the top coefficient down. The answer is the same and the run is several times faster.

The code has two parts. The first is the polynomial toolkit: transform, product, series inverse and division.

{{code: RARE-12/multipoint.teach.cpp region=poly}}

The second part is the tree itself. This is the part that is specific to this topic.

{{code: RARE-12/multipoint.teach.cpp region=solve}}

Rules to remember:

1. **Reduce by the root first**, so the length never exceeds the number of points.
2. **Children divide the parent's remainder**, not the original polynomial.
3. **Leaves hold** `x − x_i`, so the constant term is the negated point modulo the prime.
4. **Stop the descent early** and use Horner on small blocks.
5. **Outputs stay in input order**: the tree splits the list by position, not by value.

### Why it works

**In one breath.** A remainder modulo a product keeps exactly the values at that product's roots, so the polynomial can be shortened each time the set of points is halved.

**In more detail.** Write `P = Q·M + R` with `deg R < deg M`. At a root `a` of `M` the first term vanishes, so `P(a) = R(a)`. This needs no assumption that the roots are distinct.

Now suppose a node's remainder `R` agrees with `P` on all its points, and `M_L` is the product for its left half. Write `R = Q_L·M_L + R_L`. At any point `a` of the left half `M_L(a) = 0`, so `R_L(a) = R(a) = P(a)`. The property passes to the child, and by induction down to every leaf. At a leaf `M` has degree 1, so the remainder is a constant, and that constant equals `P(x_i)`.

The degrees shrink as required: a child remainder has degree below the number of points in the child, which is half the parent's.

**Check on the tiny example.** `R = 9x − 5` serves the points 1 and 2: `R(1) = 4 = P(1)` and `R(2) = 13 = P(2)`. The other node gives `39x − 83`, with `R(3) = 34` and `R(4) = 73`, matching `27 + 6 + 1` and `64 + 8 + 1`. ✓

### What it costs

Let `M(s)` be the cost of multiplying polynomials of size `s`, here `O(s log s)`. A division of that size costs a constant number of multiplications, `O(s log s)`.

At each level of the tree the node sizes add up to `m`, so a level costs `O(m log m)`, and there are about `log₂ m` levels. Building and descending are both `O(m log² m)`. The first reduction of a long `P` by the root costs `O((n + m) log(n + m))`.

| Quantity | Value |
|:---|:---|
| time | O(n log n + m log² m) |
| memory | O(m log m) numbers for the tree |
| n and m about 100,000 | well under a few seconds with an ordinary transform |
| direct method at that size | 10¹⁰ operations, far too slow |

All values are kept in `0 … 998244352` in 64-bit integers, so a product of two of them never overflows. The transform size must be a power of two at most `2²³`, which limits the total polynomial length to about eight million.

### Example problem E1: the sensor readings

> **Problem.** Given the coefficients `c_0 … c_{n−1}` of `P` and `m` moments `x_i`, print every `P(x_i)` modulo 998244353.
>
> Limits: `n, m ≤ 120` in the stress tests; the same code handles `10^5`.
>
> Example: `P = 1 + 2x + 3x²` at `0` and `1` gives `1` and `6`.

**Plan.** Build the tree over the moments, reduce `P` by the root, and push remainders down.

**Testing.** Compared on thousands of random inputs with a program that sums `c_j·x^j` term by term, including repeated moments, zero, and a polynomial shorter than the list of points.

**Contest version.**

{{code: RARE-12/multipoint.contest.cpp region=snippet}}

**Reading the trace of a failure.** If only the points in one half are wrong, a child divided by the wrong product. If all values are wrong by the same pattern, check the leaf sign. If small inputs pass and large ones fail, the bug is in the division, because blocks of at most sixteen points never divide.

### Dividing polynomials quickly

The descent is only as good as the division. School long division of `A` (length `n`) by `B` (length `m`) costs `O((n − m + 1)·m)`, which would bring the quadratic cost straight back. The fast method turns division into multiplication.

Write `rev(F)` for `F` with its coefficients in the opposite order. From `A = Q·B + R`, substituting `1/x` and multiplying by `x^{n−1}` gives `rev(A) = rev(Q)·rev(B) + x^{n−m+1}·rev(R)`. The remainder has moved up to powers of `x` at least `k = n − m + 1`, which is exactly the number of quotient coefficients. Therefore, **modulo** `x^k`, the remainder disappears:

`rev(Q) ≡ rev(A) · rev(B)^{−1} (mod x^k)`

`rev(B)` has a non-zero constant term, namely the leading coefficient of `B`, so it has an inverse as a power series. Once `Q` is known, `R = A − Q·B`, and only its lowest `m − 1` coefficients need to be computed.

![Division through reversal](img/division.svg)

{{trace: RARE-12/remainder.trace.md}}

{{code: RARE-12/remainder.teach.cpp region=solve}}

### Inverting a power series

We need `G` with `F·G ≡ 1 (mod x^k)`. **Newton's iteration** doubles the number of correct coefficients each round: if `F·G ≡ 1 (mod x^t)` then `G' = G·(2 − F·G)` satisfies `F·G' ≡ 1 (mod x^{2t})`.

The proof is one line. Put `E = 1 − F·G`, which has no terms below `x^t`. Then `F·G' = F·G·(2 − F·G) = (1 − E)(1 + E) = 1 − E²`, and `E²` has no terms below `x^{2t}`.

The first value is `G = 1/F(0)`. The rounds have sizes 1, 2, 4, …, so their total cost is a geometric series dominated by the last round: inversion costs only a constant number of multiplications.

For example, invert `1 − 3x + 2x²` to two terms. Start with `G = 1`. Then `F·G = 1 − 3x` modulo `x²`, so `2 − F·G = 1 + 3x`, and `G' = 1 + 3x`. Check: `(1 − 3x)(1 + 3x) = 1 − 9x²`, which is 1 modulo `x²`.

### Going backwards: fast interpolation

Now the values are known and the polynomial is wanted. Given distinct `x_i` and values `y_i`, the **Lagrange formula** says

`P(x) = Σ_i  y_i / M'(x_i)  ·  M(x) / (x − x_i)`

where `M` is the product of all factors and `M'` its derivative. The derivative appears because `M'(x_i)` equals the product of `(x_i − x_j)` over all `j ≠ i`: differentiating a product gives a sum of terms, and every term but one still contains the factor `(x − x_i)`, which vanishes at `x_i`.

So three steps suffice. Evaluate `M'` at all the points with the machinery above. Form the weights `w_i = y_i / M'(x_i)`. Then combine up the same tree: a node's answer is `left_answer · M_right + right_answer · M_left`, starting from the single weight at each leaf. That combination is exactly the sum in the formula, with shared factors taken out of the brackets.

{{trace: RARE-12/interpolate.trace.md}}

{{code: RARE-12/interpolate.teach.cpp region=solve}}

The points must be distinct modulo the prime. A repeated point makes `M'(x_i) = 0`, which has no inverse; evaluation, in contrast, accepts repeats.

### A larger problem-shaped example

**Statement.** A shop offers `m` discount codes. Code `i` multiplies each of `n` item prices, given as a polynomial in the discount level, by its own level `x_i`: the total bill under code `i` is `Σ_j c_j · x_i^j`. Print all `m` bills modulo 998244353.

This is evaluation as it stands. The pattern to notice is **one fixed list of coefficients and many independent arguments**. If the arguments were consecutive integers or powers of one number, a single convolution would do the job with far less code: see below. The tree is for arguments with no structure at all.

### When the points have structure

**Geometric points** `x_i = q^i`. The **chirp-z transform** uses `i·j = C(i+j, 2) − C(i, 2) − C(j, 2)` to turn all `m` values into one convolution, in `O((n + m) log(n + m))`.

**Roots of unity.** That is the number-theoretic transform itself, `O(n log n)`.

**Consecutive integers** `0 … m−1` for interpolation. Factorials and one convolution, or the linear-time formula of [[RARE-07.01]] for a single new value.

**Very few points**, say under a hundred. Horner's rule for each, `O(n·m)`, is shorter and often faster.

Always ask what is special about the points before writing a subproduct tree.

### A full hand run of the descent

Points `1, 2, 3, 4` and `P = x³ + 2x + 1`.

Build. Leaves: `x − 1`, `x − 2`, `x − 3`, `x − 4`. Next level: `x² − 3x + 2` and `x² − 7x + 12`. Root: `x⁴ − 10x³ + 35x² − 50x + 24`.

Descend. `P` has degree 3, below the root's degree 4, so the root remainder is `P` itself. Left child: divide `P` by `x² − 3x + 2`. The quotient is `x + 3`, and `P − (x + 3)(x² − 3x + 2) = (x³ + 2x + 1) − (x³ − 7x + 6) = 9x − 5`. Right child: divide by `x² − 7x + 12`; the quotient is `x + 7` and the remainder is `39x − 83`.

Leaves. `9x − 5` modulo `x − 1` is its value at 1, which is 4; at 2 it is 13. `39x − 83` gives 34 at 3 and 73 at 4. Four answers, each obtained from a polynomial of degree one.

### Saving time and memory

**Store the tree level by level** if memory is tight; each level is a single array of length about `2m`.

**Reuse the tree.** Several polynomials evaluated at the same points need the products only once. The inverses of the reversed products can be cached too, since each node is divided into repeatedly across different polynomials.

**Trim before dividing.** If the incoming remainder is already shorter than the child's product, pass it down unchanged; the division routine does this.

**Raise the block size.** Values between 32 and 256 for the Horner cut-off often run faster than 16. Measure on the largest input you expect.

A faster variant based on the **transposition principle** replaces the repeated divisions with middle products and needs only one series inverse at the root. It is about three times quicker and worth knowing when limits are tight; it is not coded here.

### Recognising the problem in disguise

**Evaluate a rational function at many places.** Evaluate numerator and denominator separately, then invert the denominators all at once with prefix products.

**Product of many linear factors.** Only the tree build is needed: it gives the coefficients of `Π (x − x_i)`, which are the elementary symmetric functions up to sign. Stirling numbers of the first kind come out this way.

**Factorial of a huge number modulo a prime.** Let `v` be about the square root of `n`, multiply the `v` factors `(x + 1) … (x + v)` into one polynomial, and evaluate it at `0, v, 2v, …`. Multiplying those values gives the factorial of `v²` in about `O(√n log² n)`.

**Sum over pairs of a polynomial expression** where one side is fixed: collect that side into coefficients, then evaluate at the other side's points.

### Testing a submission

Compare with Horner on random polynomials and points. Include a polynomial much longer than the point list and one much shorter, a single point, a single coefficient, the point 0, the point `p − 1`, and repeated points. For interpolation, the cleanest test is a round trip: interpolate, then evaluate the result and compare with the original values. It needs no second implementation.

Then time the largest case. A common surprise is that the program is correct and four times too slow because each transform recomputes its roots of unity with fast powering inside the inner loop; precomputing them once is the first thing to tune.

### Why the obvious shortcuts do not work

**Precomputing powers.** A table of `x_i^j` still has `n·m` entries. The cost is in the number of pairs, not in computing each power.

**Splitting into even and odd parts.** `P(x) = E(x²) + x·O(x²)` halves the degree but leaves the number of points unchanged unless the points come in pairs `±x`. That pairing is exactly what roots of unity provide and arbitrary points do not.

**Sorting the points.** Arithmetic modulo a prime has no useful order; neighbouring residues have unrelated values.

**Caching repeated points.** Helpful when there are few distinct ones, and then plain Horner over the distinct values may already be enough.

The tree works because it uses the one structure every set of points has: it can be split in two, and each half has a product polynomial.

### Checklist before coding

Is the modulus NTT-friendly? If it is `10^9+7`, you need a three-prime or split-coefficient multiplication underneath, which is slower but changes nothing above it. Is the total length within the transform's limit? Are the points distinct, if interpolating? Are leading zeros harmless? The division here only requires the divisor's leading coefficient to be non-zero, and every product of factors `(x − x_i)` is monic, so that holds automatically.

### Where the picture breaks

> [!picture] Where the sorting office differs
> A real sorting office divides the letters into separate piles.
>
> | The picture says | What to remember |
> |---|---|
> | each letter goes one way | both children receive information from the same remainder |
> | bags get lighter for free | each reduction costs a division |
> | offices can have any number of branches | two halves keep the sizes balanced |
> | any post can be sorted | the trick needs a polynomial and exact arithmetic |
> | the order of streets matters | any grouping of the points is valid |

### Mistakes and misconceptions

> [!watch] Reducing the original polynomial at every node
> With 10^5 points there are thousands of nodes near the leaves. If each of them divides the full `P` with its 10^5 coefficients, the answers are right, but the work is quadratic again. The remainder of the parent already holds all that the child needs, and it is short. Divide **that** remainder.

> [!watch] A leaf of x + a
> The factor is `x − x_i`; its constant term is `p − x_i`, taken modulo `p` so that `x_i = 0` gives 0.

> [!watch] Quotient one coefficient short
> Divide `x³` (4 coefficients) by `x` (2 coefficients). The quotient `x²` has 3 coefficients: 0, 0, 1. With `n − m = 2` the highest one is lost, and the remainder is wrong at every node. The number is `n − m + 1`.

> [!watch] Forgetting to reverse the quotient back
> `(x² + 3x + 2) / (x + 1)` is `x + 2`. The series gives the coefficients from the highest down, so without the last reversal you use `2x + 1`. Quotients that read the same in both directions, such as `x + 1`, hide this. Reverse exactly the first `n − m + 1` coefficients.

> [!watch] Inverting a series with zero constant term
> You store the divisor `x − 5` as `−5, 1, 0`, with one zero too many. Division works on the reversed list, and this one now begins with 0. A series that begins with 0 has no inverse, and the quotient is nonsense. Remove zeros at the highest places before you divide.

> [!watch] Using floating-point FFT for large values
> Coefficients below 998244353 have products near `10^18`, and thousands of them are added. A `double` is exact only up to about `9·10^15`. The rounded result is off by some units, and modulo `p` it is then a completely different number. Use the number theoretic transform, or split the coefficients into two halves.

> [!watch] Interpolating with repeated points
> For the points 2 and 2 the product is `(x − 2)²`. Its derivative at 2 is 0, and the weight would be `1 / 0`. A power like `0^(p − 2)` returns 0 without a warning, and the polynomial is wrong. The method needs different points, also modulo `p`. Remove repeats first.

> [!watch] Transform length not a power of two
> Two polynomials with 3 coefficients each have a product with 5. A transform of length 5 does not work, because the butterflies halve the length again and again. There is no error message, only wrong numbers. Take the next power of two, here 8, and cut the result to 5 afterwards.

### Check yourself

**1. Predict.** What is `P mod (x − 5)` for `P = x² + 1`?

<details class="answer">
<summary>Remainder theorem</summary>

The constant `26`, which is `P(5) = 25 + 1`.

</details>

**2. True or false.** Multipoint evaluation needs the points to be distinct.

<details class="answer">
<summary>Look at the proof</summary>

False. `P = Q·M + R` gives `P(a) = R(a)` for any root `a`, repeated or not. Interpolation is what needs distinct points.

</details>

**3. Find the bug.** The quotient length was written as `a.size() − b.size()`.

<details class="answer">
<summary>Count degrees</summary>

It must be `a.size() − b.size() + 1`; a polynomial divided by one of equal length still has a constant quotient.

</details>

**4. What changes if....** the points are `1, q, q², …`?

<details class="answer">
<summary>Structure</summary>

Use the chirp-z transform: one convolution instead of a tree.

</details>

**5. Compute by hand.** Invert `1 − x` to four terms with Newton.

<details class="answer">
<summary>Two rounds</summary>

`1`, then `1 + x`, then `1 + x + x² + x³`. The number of correct terms doubles in each step.

</details>

**6. Explain it back.** Why does reversing the coefficients make division possible?

<details class="answer">
<summary>Where does the remainder go?</summary>

It moves to the high powers, so modulo `x^k` it vanishes and only the quotient and divisor remain.

</details>

**7. Estimate the cost.** `n = m = 2·10^5`.

<details class="answer">
<summary>log squared</summary>

About `m·18·18`, some tens of millions of transform operations times a constant: a few seconds at most.

</details>

### Worked example: the factorial trick

To see evaluation solve a problem that does not mention polynomials, find `16!` modulo the prime with blocks of size `v = 4`. Let `F(t) = (t + 1)(t + 2)(t + 3)(t + 4)`. The first block `1·2·3·4` is `F(0)`, the second `5·6·7·8` is `F(4)`, the third is `F(8)` and the fourth is `F(12)`. So

`16! = F(0) · F(4) · F(8) · F(12)`.

`F` is built with the product tree from four linear factors, and the four arguments are evaluated together. For `n` near `10^9` the block size is about thirty thousand: one tree of thirty thousand factors and one evaluation at thirty thousand points replace a billion multiplications. Whatever is left over, when `n` is not a perfect square, is multiplied in one term at a time, at most about `2√n` steps.

The same shape handles any product `f(1)·f(2)·…·f(n)` where `f` is a small polynomial, for example the denominators that appear in huge binomial coefficients.

### Worked example: a second division

Divide `A = x⁴` by `B = x − 2`. Here `n = 5`, `m = 2`, so the quotient has `k = 4` coefficients. Reversed, `A` is `1, 0, 0, 0, 0` and `B` is `1, −2`. The series inverse of `1 − 2x` to four terms is `1, 2, 4, 8`. Multiplying by the reversed `A`, which is just 1, and cutting to four terms leaves `1, 2, 4, 8`. Reading it backwards gives the quotient `x³ + 2x² + 4x + 8`. The remainder is `x⁴ − (x − 2)(x³ + 2x² + 4x + 8) = 16`, and indeed `2⁴ = 16`, as the remainder theorem demands.

### What to verify while writing it

Write the pieces in order and test each alone. Multiplication against the double loop on random inputs. Inversion by checking that the product is `1, 0, 0, …`. Division by checking `A = Q·B + R` with `R` shorter than `B`. Only then the tree. Each test is a few lines, and each removes one whole layer from the list of suspects when the final answer is wrong.

A useful habit is to keep the convention for empty results fixed: a remainder always has exactly `m − 1` entries, padded with zeros, so that the next division never has to ask how long it is. An exact division then returns a list of zeros rather than an empty list, and trimming is left to the caller who needs it.

### Change one thing

Suppose you need `P'(x_i)` as well as `P(x_i)` at every point. Do you need a second algorithm? No: differentiate the coefficients, which is linear, and evaluate the new polynomial on the same tree. Building the tree once and descending twice costs much less than two separate runs.

### Variants and extensions

- **Points `1, w, w², …`.** For powers of one number, `ij = C(i + j, 2) − C(i, 2) − C(j, 2)` turns everything into one convolution.
- **Transposed evaluation**, using middle products instead of divisions.
- **Sample shifting**: from values at `0 … n` to values at `c … c + n` with one convolution.
- **Fast factorial and fast linear recurrences** modulo a prime.
- **Reed–Solomon decoding**, where evaluation and interpolation are the encoder and the erasure decoder.

### What to practise next

- Work the four-point descent by hand.
- Write the series inverse and test that the product is 1.
- Then division, then the tree.
- Do the three practice tasks.

### Quick recap

- A remainder by a product keeps the values at its roots.
- Halve the points, shorten the polynomial.
- Division is a series inverse of the reversed divisor.
- Interpolation is the same tree read upwards.
- Look for structure in the points first.
