---
id: RARE-08.01
title: "Finding the shortest recurrence from the terms"
level: L8
hard: true
prereqs: [ALG-04]
cues: ["Berlekamp-Massey", "shortest linear recurrence", "guess the recurrence", "kth term of a sequence", "Kitamasa"]
---

> [!story]
> A problem asks how many ways there are to tile a strip that is a few cells tall and a billion billion cells long. You can write a slow program that answers lengths 1 to 20 in a blink. The numbers grow, wrap around the modulus and look like noise. Nobody can reach length 10^18 by counting one column after another. Yet those twenty numbers already contain the whole rule, if only something could read it out of them.

Berlekamp–Massey is that reader. Give it the first terms of a sequence over a prime modulus. It returns the shortest linear recurrence that produces them. Combine it with a fast way to jump ahead, and a slow solution for small inputs turns into a fast solution for huge ones.

This lesson builds the method from one idea: keep a rule, test it on the next term, and repair it when it fails. Then it shows how to jump to a far term, and how to know whether the answer can be trusted.

### The picture

> [!picture]
> Think of a forecaster who writes a formula for tomorrow's reading from the last few readings. Each morning the new reading tests the formula. If it fits, nothing changes. If it misses, the forecaster does not start again. They take an older formula that once failed, rescale its failure until it matches today's miss, and subtract it.
>
> | In the forecast office | In the method |
> |---|---|
> | daily readings | sequence terms |
> | today's formula | current recurrence |
> | the number of past days it reads | length of the recurrence |
> | a miss | discrepancy, called the gap here |
> | the last formula before the memory grew | saved polynomial |
> | rescaled old failure | correction term |
> | arithmetic on a clock face | arithmetic modulo a prime |

![Five known terms, a rule box reading the last two of them, and the predicted next term.](img/window.svg)

### The idea in plain words

A **linear recurrence of length L** says that every term, from position L on, is a fixed weighted sum of the L terms before it. Fibonacci has length 2 with weights 1 and 1. Powers of two have length 1 with weight 2. The sequence of squares has length 3 with weights 3, -3 and 1. A constant sequence has length 1.

Many counting processes produce such sequences without saying so. If a process has a fixed number of states, and each step moves between states by fixed rules, then every quantity read from it obeys a recurrence no longer than the number of states. Walks in a small graph, tilings of a narrow board, strings avoiding a short pattern and expected values in a small Markov chain are all of this kind.

So there are two separate jobs. The first is to **find** the rule from the terms. The second is to **use** the rule to reach a far index. Berlekamp–Massey does the first in time proportional to the number of terms times the length. Polynomial powering does the second in time proportional to the length squared times the number of bits of the index.

The rule must be exact. This is not curve fitting and there is no notion of being close. All arithmetic is done modulo a prime, so division is possible and equality is meaningful.

### A tiny example by hand

Feed the method the terms 1, 1, 2, 3, 5, 8 one at a time. It starts with the empty rule, which predicts zero for everything.

> [!pause] Before the table: predict
> After seeing only the first term, which is 1, what is the shortest length that can explain it? After how many terms do you expect the rule "add the previous two" to appear?

The first term already breaks the empty rule, since the empty rule predicts 0. A rule of length 1 may choose any weight, because no earlier term exists to test it. Later terms force the weight and then force a longer memory.

{{trace: RARE-08/bm.trace.md}}

Read the table by the **gap** column. A gap of zero means the current rule predicted this term, so it is kept. A non-zero gap means a repair. Here both repairs make the rule longer; other sequences also have repairs that change only the weights. At the third term the rule "1, 1" appears, and the last three terms pass with gap zero. Several clean terms in a row are a first sign that the rule is real.

The same table shows that early rules are temporary. Nothing printed before the data is long enough should be trusted. The method always returns some rule for any finite list, and that rule is the right one only when enough terms support it.

### The precise version

Write the rule as a polynomial `C(x) = 1 + c1·x + ... + cL·x^L`. It is **valid up to position i** when `s[i] + c1·s[i-1] + ... + cL·s[i-L] = 0` for every position from L to i. The familiar weights are the negations of these coefficients.

State kept by the algorithm:

1. `c`, the current polynomial, starting at 1.
2. `len`, its length L, starting at 0.
3. `b`, the polynomial that was current just before the length last changed.
4. `oldGap`, the gap that polynomial had when it failed.
5. `shift`, how many positions ago that failure happened.

For each position i:

1. Compute `gap = s[i] + c1·s[i-1] + ... + cL·s[i-L]`.
2. If the gap is zero, add one to `shift` and continue.
3. Otherwise subtract `(gap / oldGap) · x^shift · b(x)` from `c`.
4. If `2·len <= i`, the new length is `i + 1 - len`. Save the old `c` as `b`, the current gap as `oldGap`, and reset `shift` to 1.
5. Otherwise keep the length and add one to `shift`.

The division in step 3 is a modular inverse, computed by Fermat's theorem because the modulus is prime.

{{code: RARE-08/bm.teach.cpp region=solve}}

Rules to remember:

1. Reduce every input term into the range from 0 to p−1 first.
2. The modulus must be prime.
3. The saved polynomial is replaced only when the length grows.
4. Give the method at least twice as many terms as the true length, and a few more.
5. The returned weights read newest term first.

### Why it works

> [!why]
> Two facts carry the whole method. A scaled and shifted copy of an old failed rule is silent about every earlier position and speaks only at the current one. And a rule that is correct on a prefix but fails at position i forces every correct rule to have length at least i + 1 − L.

**Why the repair is correct.** The saved polynomial `b` was valid on every position before some position m, and missed at m by `oldGap`, which is not zero. Shift it by `i - m` places, which is the value of `shift`. Applied at any position before i, the shifted copy looks at positions before m, where `b` was valid, so it gives zero. Applied at position i it looks at position m and gives `oldGap`. Multiply by `gap / oldGap` and it gives exactly `gap` at position i and zero earlier. Subtracting it therefore cancels the miss and disturbs nothing before it.

![The current rule minus a scaled, shifted copy of an older failed rule.](img/repair.svg)

**Why the length is forced.** Suppose a rule A of length La fits everything through position i, while a rule B of length Lb fits everything before i but not position i. Assume `La + Lb <= i`. Then expand term `s[i]` by B into the Lb terms before it. Each of those terms sits at a position of at least La, so A expands it. Swap the two sums. The inner sums are now B applied to earlier terms, which are correct, and the result is A applied at position i, which equals `s[i]`. So B also predicts `s[i]`, a contradiction. Hence `La >= i + 1 - Lb`.

**Why the result is shortest.** By induction the current rule has the smallest possible length on the prefix. When it fails at position i, the bound says any rule fitting through i needs length at least `i + 1 - L`, and also at least L. The update sets the new length to the larger of those two values. It meets the lower bound, so it is optimal.

**Why it is unique when there is enough data.** Two different rules of lengths at most L that both fit 2L terms generate the same sequence forever, by the same swapping argument. When the terms are fewer than 2L, several shortest rules may exist, and the method returns one of them. That is why the programs print the weights only when `2L` is at most the number of terms.

### Jumping to a far term

Knowing the rule, stepping one term at a time costs about `k·L`, which is hopeless for k near 10^18. Treat the rule as an identity between powers of a symbol x:

`x^L = r1·x^(L-1) + r2·x^(L-2) + ... + rL`

Define an operation that reads a polynomial and replaces each power `x^j` with the term `s[j]`. The rule says this operation gives zero on the difference between the two sides above, and on that difference times any power of x. So a polynomial may be reduced by the rule without changing what the operation reads from it. Therefore `x^k` can be reduced to a polynomial of degree below L, and reading that small polynomial needs only the first L terms.

To compute the reduced form of `x^k`, use repeated squaring. Walk the bits of k from the top. Square the current polynomial, reduce it, and multiply by x when the bit is one. This is often called the Kitamasa method.

> [!pause] Follow one jump
> The rule is Fibonacci's and we want position 10. Which exponents will the loop pass through, reading the bits of 10 from the top?

<details class="answer">
<summary>Then check</summary>

Ten is 1010 in binary. The exponent goes 1, then 2, then 5, then 10. Each step doubles and sometimes adds one.

</details>

{{trace: RARE-08/kth.trace.md}}

The last row says that `x^10` reduces to `34 + 55x`. Reading it gives `34·s0 + 55·s1`, and with both starting terms equal to 1 that is 89.

{{code: RARE-08/kth.teach.cpp region=solve}}

### What it costs

| step | time | memory |
|---|---|---|
| Berlekamp–Massey on n terms | about n times L | about n |
| one squaring and reduction | about 2·L squared | about L |
| jump to term k | about 2·L squared times log k | about L |

With `L = 1000` and `k = 10^18`, the jump does about sixty squarings of two million operations each, which fits in a second or two. With `L = 100000` the quadratic multiplication is too slow, and the same structure is kept with a number theoretic transform for the multiplication, as studied in [[ALG-04]].

The other cost is often the largest: **producing the terms**. If each term comes from a dynamic program over S states with T transitions, then 2S terms cost about `2·S·T`. Count this before choosing the method.

Every product of two residues below about one billion fits in a 64-bit integer. Reduce after each product, and do not add several unreduced products together.

### Example problem E1: walks in a small one-way graph

> **Problem.** A graph has n vertices and m one-way roads. Count the walks with exactly k roads from vertex 0 to vertex n−1, modulo a prime. Repeated vertices and roads are allowed.
>
> Limits in the tests: n at most 6, m at most 12, k up to about one trillion.
>
> Example: the triangle 0 to 1 to 2 to 0 with one extra loop at 0, and k equal to 8.

**Spotting it.** The state is the current vertex, so there are n states. The count after k steps is one entry of the k-th power of the adjacency matrix. Every entry of matrix powers obeys the matrix's characteristic polynomial, so the counts follow a recurrence of length at most n.

**Plan.** Run the ordinary one-step dynamic program for 2n+2 steps and record the count at the target. Find the rule. Jump to k.

{{trace: RARE-08/walks.trace.md}}

The rule found says that a new count equals the previous count plus the count three steps back. That matches the picture: a walk either takes the loop or goes once around the triangle.

**Testing.** The program was compared with repeated squaring of the adjacency matrix on many random graphs, including graphs with no roads and very large k.

**Contest version.**

{{code: RARE-08/walks.contest.cpp region=snippet}}

**Compared with matrix powering.** Powering costs n cubed per bit of k. Generating terms and jumping costs about `n·m` for the terms and n squared per bit for the jump. For n of 6 there is no reason to care. For n of 500 with a sparse graph, the recurrence route is far faster.

### Example problem E2: a tiling strip

> **Problem.** Count tilings of a board of height 3 and length k with 2 by 1 dominoes.

**Plan.** Do not derive the recurrence by hand. Write the column-by-column dynamic program over the 8 patterns of occupied cells. Collect the first 20 counts, run Berlekamp–Massey and jump.

The counts for even lengths begin 1, 3, 11, 41, 153, and odd lengths give zero. Over all lengths the rule found is: the new term equals four times the term two back minus the term four back. The method finds the zeros and the pattern together, so there is no need to treat parity separately. This is the usual contest workflow: a brute force that you are sure of, followed by a machine that reads its output.

### Example problem E3: expected values

Expected values in a chain with a few states also satisfy recurrences. Compute probabilities modulo the prime, using inverses for fractions. The probability of being absorbed exactly at step t forms a linear recurrent sequence in t. So does its running total, with length one larger. Feed whichever quantity the problem asks for.

### Where the recurrence comes from

It helps to be able to say why a sequence must be linear recurrent before trusting a rule found by machine.

**Matrix form.** If a vector of S values is updated by multiplying with a fixed matrix, then any fixed combination of its entries obeys a recurrence of length at most S. The reason is that the matrix satisfies its own characteristic polynomial.

**Sums and products.** The sum of two recurrent sequences with lengths a and b has length at most a + b. The term-by-term product has length at most a times b. Running totals add one. Taking every second term does not increase the length.

**Generating functions.** A sequence is linear recurrent exactly when its generating function is a fraction of two polynomials. The length of the rule is read from the degrees.

**What does not qualify.** Factorials, primes, the Catalan numbers and the number of integer partitions have no fixed-length rule with constant weights. If the transitions depend on the step number, such as multiplying by i at step i, the argument fails.

### Matrix determinant and sparse systems

The same tool works on large sparse matrices. Pick random vectors u and v and compute the numbers `u · A^i · v` for i up to twice the size. Their shortest recurrence is, with high probability, the minimal polynomial of the matrix. From that polynomial one can solve a linear system or compute a determinant using only matrix-vector products. This is known as Wiedemann's method. It is described here for recognition only; the code in this lesson does not implement it.

### Where the picture breaks

> [!picture] The forecaster never knows whether tomorrow will break the formula.
> The data supports a rule only as far as it goes.
>
> | The picture says | What to remember |
> |---|---|
> | a formula that fitted yesterday will fit tomorrow | only if the sequence really is recurrent and enough terms were given |
> | a near miss is a good forecast | there is no near; the gap is zero or it is not |
> | numbers can be measured | terms must be exact residues modulo a prime |
> | an old formula is thrown away | the last one before a length change is essential |
> | more readings only refine | one new reading can double the length |

### Mistakes and misconceptions

> [!watch] Too few terms
> With a true length of L, give at least 2L terms. With fewer, the method returns a rule that fits the data and then drifts. Generate a generous number and confirm the length stays below half of it.

> [!watch] A composite modulus
> The repair divides by an old gap. Modulo a composite number that inverse may not exist. The Fermat inverse then returns garbage without any warning. Use a prime, or change approach.

> [!watch] Negative terms left unreduced
> A term of -1 and a term of p-1 must look identical. Reduce every input into range before running, or the zero test fails.

> [!watch] Replacing the saved rule at each repair
> A repair that does not lengthen the rule must not change the saved one. If you replace it every time, later repairs begin too late in the list, and the rule becomes longer than necessary. Save only when the length grows.

> [!watch] Reading the weights backwards
> The first weight multiplies the most recent term. Reversing the order gives a rule that happens to work for symmetric cases such as Fibonacci and fails on others.

> [!watch] Jumping with terms that do not fit the rule
> Some processes settle into a rule only after a few steps. The method then reports a longer length that absorbs the odd start. If you trim leading terms, shift the index k by the same amount.

> [!watch] Forgetting the empty rule
> A sequence of zeros has length 0. Code that reads the first weight or the first starting term without checking will read outside the array. Return 0 at once.

> [!watch] Trusting floating point
> Running the method on doubles fails quickly, because rounding makes gaps that should be zero look non-zero. Work modulo a large prime, or use exact fractions.

### How to check a found rule

Treat the output as a guess until it passes a test it has not seen.

1. Generate more terms than you feed in. Predict them with the rule and compare.
2. Check that twice the length is comfortably below the number of terms used.
3. Increase the number of terms and confirm the length does not change.
4. Compare the jump with direct stepping for every k up to a few hundred.
5. If the problem has parameters, confirm that the length grows the way the state count predicts.

A length equal to about half the number of terms is the warning sign. It means the method is memorising, not finding structure.

### Check yourself

**1. Explain it back.** What does the gap measure?

<details class="answer">
<summary>Think about a prediction</summary>

It is the difference between the actual term and the value the current rule predicts, written as the rule applied to the newest window.

</details>

**2. Compute by hand.** What is the shortest rule for 3, 6, 12, 24?

<details class="answer">
<summary>Look at ratios</summary>

Length 1 with weight 2. Each term is twice the previous one.

</details>

**3. Predict.** What length is returned for 0, 0, 0, 0, 0, 1?

<details class="answer">
<summary>Apply the length bound</summary>

Length 6. The empty rule first fails at position 5, and the new length is 5 + 1 − 0. No shorter rule can produce a 1 after only zeros.

</details>

**4. True or false.** A rule found from 10 terms with length 5 is certainly right for term 11.

<details class="answer">
<summary>Count the freedom</summary>

False. Five unknown weights and five testing positions can almost always be solved, whatever the data.

</details>

**5. Find the bug.** A program computes the inverse of the gap with `power(gap, MOD - 1)`.

<details class="answer">
<summary>Recall Fermat</summary>

That returns 1. The inverse is the gap to the power MOD − 2, and it is the old gap that must be inverted.

</details>

**6. What changes if the index k is smaller than the number of terms?**

<details class="answer">
<summary>Avoid needless work</summary>

Return the known term directly. The jump still gives the right value when the rule fits all the terms.

</details>

**7. Cost.** For length 200 and k equal to 10^18, about how many multiplications does the jump need?

<details class="answer">
<summary>Squares and bits</summary>

About 2 times 40000 per bit and 60 bits, so near five million.

</details>

**8. Explain it back.** Why does the old rule, shifted, not disturb earlier positions?

<details class="answer">
<summary>Where does it look</summary>

At earlier positions it looks only at places where it was valid, so it evaluates to zero there.

</details>

**9. Predict.** The squares 0, 1, 4, 9, 16, 25, 36, 49 are fed in. What length appears?

<details class="answer">
<summary>Differences of a polynomial</summary>

Length 3, with weights 3, −3 and 1. A polynomial of degree d needs length d + 1.

</details>

### Change one thing

Suppose the modulus is 10^9 itself instead of a prime. The repair step may need the inverse of an even number, which does not exist. For a composite modulus a different algorithm, due to Reeds and Sloane, handles prime powers, and the results are combined by the Chinese remainder theorem. In a contest it is usually simpler to build a matrix from the known structure and power it, which needs no division at all.

Suppose instead the query asks for the **sum** of the first k terms. Form the running totals first and run the method on those. The length grows by at most one and the rest of the program is unchanged.

Suppose there are many queries on the same sequence. Find the rule once. Each query then costs one jump, and the powers of x for each bit can be precomputed to save the squarings.

### Variants and extensions

- Fast multiplication with a transform for very long rules.
- The Bostan–Mori method, which reaches term k by halving the generating fraction.
- **Large sparse systems.** Wiedemann applies the matrix to a vector again and again, and finds the shortest recurrence of one coordinate. Only products with the matrix are needed.
- Minimal polynomials of linear feedback shift registers, the setting where the algorithm was first used in coding theory.

### Contest workflow

1. Write the slow solution and be certain it is right.
2. Argue that a fixed number of states exists, which bounds the length.
3. Print the first terms and run the method on them.
4. Check that the length is well below half the term count.
5. Test the jump against the slow solution for small k.
6. Submit, with k handled for the values below the number of known terms.

The habit of step 2 matters. A machine will happily return a rule for noise. The state argument is what turns an observation into a proof.

### A worked repair

It is worth doing one repair completely. Take the terms 1, 2, 4, 9. After the first three the current rule is "double the previous term", written as the polynomial 1 − 2x. At position 3 it predicts 8, but the term is 9, so the gap is 1. The saved polynomial is the empty rule, 1, which failed at position 0 with gap 1. That was three positions ago, so the correction is `x^3` times 1. Subtract it with scale 1 to get `1 − 2x − x^3`. Because `2·1 <= 3`, the length becomes `3 + 1 − 1 = 3`. The new rule says a term is twice the previous one plus the term three back. Check it: `9 = 2·4 + 1`. It is correct on everything seen, and no rule of length 2 could be, by the bound proved above.

Notice how thin the support is. Three weights and one testing position is not evidence of anything. Four terms cannot justify a length of 3.

### Quick recap

- A shortest linear recurrence can be read from about twice its length in terms.
- Each miss is repaired with a scaled, shifted copy of an older rule.
- Length grows only when a lower bound forces it.
- Reducing `x^k` by the rule reaches term k in logarithmically many squarings.
- Use a prime modulus, exact residues and more terms than you think you need.
