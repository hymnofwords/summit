---
id: DP-10.09
title: "DP with matrix powers"
level: L7
hard: false
prereqs: [DP-10.08]
cues: ["matrix exponentiation DP", "walks of length k", "linear recurrence huge n", "transfer matrix", "repeated squaring"]
---

> [!story] The film projector and the time-lapse
> In a film, each picture arises from the one before by the same rule. If you want the picture number 10^18, you cannot play the film. But you can note what **two** pictures do together, then four, then eight. After 60 such notes you know the rule for 10^18 pictures.
>
> If a DP makes the same linear step again and again, this rule is a matrix. And the time-lapse is its power.

### The picture: from single steps to jumps

> [!picture] Rules can be joined
> A rule says how the next picture arises from the present one. Two rules one after the other are again a rule.
>
> | In the film | In the program |
> |---|---|
> | a picture | the row of DP values, a vector |
> | the rule from picture to picture | the matrix `T` |
> | "twice the rule" | `T·T` |
> | notes for 1, 2, 4, 8, … | `base` in the loop |
> | the wanted picture | start vector · `T^k` |

![About log k products.](img/matrix.svg)

### The idea in plain words

Write down how each new value is put together from the old ones. The factors form the matrix. If they are the same in each step, use fast powers ([[ALG-01.06]]). The real work is the first step: to choose **few** states and to find the matrix.

### A tiny example by hand

Closed walks at one corner of a triangle:

{{trace: DP-10/matrix.trace.md}}

The next numbers are 6, 10, 22, 42. In general `(2^k + 2·(−1)^k)/3`.

> [!pause] Predict first
> How many closed walks of the length 4 are there?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `(16 + 2)/3 = 6`.
>
> </details>

Count the short ones by hand. A walk of length 1 always leaves the corner, so 0. With length 2 you step to one of the two other corners and come back: 2. With length 3 you go once around the triangle, in either direction: 2.

There is a quick check for the next numbers. After `k` steps there are `2^k` walks in all. Every walk that is **not** at home has exactly one way home with its next step. So the next count is `2^k` minus the present one: `4 − 2 = 2`, `8 − 2 = 6`, `16 − 6 = 10`.

### The precise version

Let `T[i][j]` be the number of ways to come from the state `i` to the state `j` in one step. Then `(T^k)[i][j]` is the number of ways with exactly `k` steps.

{{code: DP-10/matrix.teach.cpp region=solve}}

### Why it works

**One step more.** A way with `k + 1` steps consists of one with `k` steps to some state `m` and a step from `m` to `j`. Summing over `m`: `Σ (T^k)[i][m]·T[m][j]`, the definition of the matrix product.

**Fast powers** need only that the order of brackets does not matter: `T^(a+b) = T^a·T^b`.

**In one breath.** Joining ways is multiplying matrices, and powers can be doubled.

**Check on the tiny example.** Length 2: from the corner to one of two neighbours and back: 2 ✓. Length 3: once round in two directions: 2 ✓.

### What it costs

`O(s³·log k)` for `s` states. For `s = 100` and `k = 10^18` that is `60·2·10^6 = 1.2·10^8`. If only **one** start is asked, multiply a vector by the matrices `T, T², T⁴, …` that belong to the bits of `k`. That saves half of the products. For many questions with the same matrix, calculate these powers once; then each question costs only `O(s²·log k)`.

### Example problem E1: walks

> **Problem.** The number of walks with exactly `k` edges from the first to the last vertex. Modulo `10^9 + 7`.
>
> Limits in the local tests: `n ≤ 5`, `k ≤ 40`; in contests up to `10^18`.
>
> Example: for `k = 0` and a single vertex it is 1.

**From first reading to a plan.** A length of 10^9 to 10^18 and a small second number. That is the signature of this method.

**Testing.** Take `k` single steps.

{{code: DP-10/matrix.contest.cpp region=snippet}}

### From the DP to the matrix: a longer example

In how many ways can a floor of `3 × n` cells be covered with dominoes?

**States.** `a_n`: ways for the full rectangle. `b_n`: ways for the rectangle of the length `n` in which one corner cell of the last column is missing.

**Transitions.** In the full rectangle, the last column is covered either by three dominoes lying across, or by an upright one plus one across (above or below): `a_n = a_(n−2) + 2·b_(n−1)`. In the other shape, the two free cells in the last column are covered by an upright domino, or by two lying across: `b_n = a_(n−1) + b_(n−2)`.

**Values.** `a_0 = 1`, `b_1 = 1`, `a_2 = 1 + 2 = 3`, `b_3 = 3 + 1 = 4`, `a_4 = 3 + 8 = 11`, `b_5 = 15`, `a_6 = 11 + 30 = 41` ✓.

**The matrix** goes in steps of two columns, with the vector `(a_n, b_(n+1))`: `b_(n+1) = a_n + b_(n−1)`. From `(a, b)` with `b = b_(n+1)` follow `a' = a + 2b` and `b' = a' + b = a + 3b`. So the rows of the factors are (1, 2) and (1, 3). Test: `(1, 1)` becomes `(3, 4)`, then `(11, 15)`, `(41, 56)` ✓. Two states are enough for `n = 10^18`.

> [!pause] Quick check
> Which recursion for `a` alone follows from it?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The trace is 4, the determinant 1: `a_(n) = 4·a_(n−2) − a_(n−4)`. Test: `4·11 − 3 = 41` ✓.
>
> </details>

### Useful additions to the matrix

- **Sums.** "In total with **at most** `k` steps": an extra state that counts what has arrived so far, with a loop to itself. Or a rule `S_(n+1) = S_n + a_(n+1)`.
- **Constants and powers of `n`.** For `a_(n+1) = 2a_n + n + 3`, use the vector `(a_n, n, 1)`.
- **Different lengths of edges.** An edge of the length `L ≤ 5` is split into a chain of single steps. That needs up to 5 times as many states.
- **Edges in place of vertices.** If the way must not go straight back, the state is the last edge.
- **Forbidden words.** The states are those of the automaton for the pattern ([[STR-02.06]]). "Words of the length `n` over a and b without `aab`": three states, with the numbers 1, 2, 4, 7, 12, 20, 33 for `n = 0, 1, 2, …`.
- **Changing rules.** If the rule repeats with a period of 3, use the product of the three matrices. If it changes at some known places, calculate the pieces between them separately.

**The words without `aab` in detail.** State 0: no useful ending. State 1: the word ends with one `a`. State 2: it ends with `aa`. The letter `a` leads from 0 to 1, from 1 to 2 and from 2 to 2. The letter `b` leads from 0 to 0, from 1 to 0, and from 2 into the forbidden word: that arrow is left out. So the rows of `T` are (1, 1, 0), (1, 0, 1), (0, 0, 1). From (1, 0, 0) one gets (1, 1, 0), (2, 1, 1), (3, 2, 2), with the sums 2, 4, 7 ✓. For the length 10^18, only the power has to be calculated.

**Another arithmetic.** In place of (+, ×) one can use (min, +): then `T^k` contains the shortest ways with exactly `k` edges. With (or, and) it tells whether there is a way, and bitsets make it 64 times faster. All that is needed: the "product" is associative and distributes over the "sum" ([[ALG-01.04]]).

### Find the matrix without thinking twice

If the step already exists as a program, let it build the matrix for you. Call the step once for each unit vector: set one entry of the old row to 1, all others to 0, and run the usual transition. The new row is exactly the row of `T` for this state. This costs `s` calls and avoids nearly all mistakes with indices. Afterwards, compare `T` applied five times with five normal steps.

It also shows whether the step is linear at all. If "both entries 1" does not give the sum of the two single results, a `max` or a product of two states is hidden somewhere, and this method is not allowed.

### Fewer states

The time grows with `s³`. So it pays to save states.

1. **Unreachable states** do not belong in the matrix. In a profile DP with `2^h` masks, often only a part is reachable from 0.
2. **Symmetry.** States that behave alike are combined into one: "upper corner missing" and "lower corner missing" above. The factors have to count the members then.
3. **A linear recursion.** For `s` states, the sequence of answers satisfies a recursion of an order of at most `s`. Calculate the first `2s` values with an ordinary DP, find the recursion (Berlekamp–Massey, [[ALG-05.04]]), and jump with `O(s² log k)` ([[ALG-05.05]]). In this way even 2000 states are possible.

### Where the picture breaks

> [!picture] Where the film differs
> A rule must not depend on the number of the picture.
>
> | The picture suggests | What is true |
> |---|---|
> | every DP can be sped up like this | only linear ones with a constant (or periodic) rule |
> | the time-lapse shows the pictures in between | only the end; for other `k` one needs a new calculation |
> | a large `k` is the problem | `k` costs only `log k`; the number of **states** is the problem |
> | numbers stay handy | they grow exponentially; a modulus is needed |

### Mistakes and misconceptions

> [!watch] The matrix transposed
> `T[i][j]` is "from `i` to `j`" here, with the vector as a **row** on the left. In "new = matrix · column", the row `i` contains the factors for the new value `i`. Do not mix the two.

> [!watch] One step too many
> `a_n` with a start vector for `n = 1` needs `T^(n−1)`. Test with `n = 1, 2, 3`.

> [!watch] Starting the product with `T`
> For `k = 0` nothing has happened yet: each state is where it was, so the result is the identity matrix. If the result starts with `T`, all answers are one step too far, and for `k = 0` you print the walks of length 1. Start with the identity.

> [!watch] The exponent in an `int`
> 10^18 does not fit. The input operation fails or the number is cut, and the loop over its binary digits computes another power. No error appears. Read `k` as `long long`, and pass it on as `long long` too.

> [!watch] No modulus in the inner sum
> `s` products below 10^18 overflow from about 9 of them on. Reduce after each one, or collect with `unsigned __int128`.

> [!watch] `max` with a "never" value
> Two towns have no road, and the entry is 0. All real roads have values such as −5. The maximum prefers 0, so the best route uses a road that does not exist. "Impossible" must lose every comparison. Use a value such as `−10^18`, and do not add to it, or cap it.

> [!watch] A matrix that is too large
> With 1,000 states one product takes 10^9 steps, and 60 squarings take 6·10^10. Look for symmetry that merges states. If only one value is wanted, find its linear recursion, or multiply a **vector** by the matrix when `k` is small.

### Check yourself

**1. Compute by hand.** Words of the length 3 over a, b without `aa`?

<details class="answer">
<summary>Answer</summary>

5: abb, aba, bab, bba, bbb. The matrix for "last letter b, last letter a" is (1, 1; 1, 0).

</details>

**2. Predict.** How many products does `k = 10^18` need?

<details class="answer">
<summary>Answer</summary>

About 60 squarings, and at most 60 further multiplications, one for each binary digit that is 1.

</details>

**3. Compute by hand.** The matrix for `a_(n+1) = 3a_n + 2`?

<details class="answer">
<summary>Answer</summary>

Vector `(a, 1)`: rows of the factors (3, 2) and (0, 1).

</details>

**4. True or false.** The sum of all entries of `T^k` is the number of all walks of the length `k`.

<details class="answer">
<summary>Answer</summary>

True. Each entry counts the walks for one start and one end, and the sum runs over all of them.

</details>

**5. Find the bug.** For "at most `k` steps", a learner adds a 1 at every place of the diagonal.

<details class="answer">
<summary>Answer</summary>

Then waiting is allowed at any place and at any time, and each walk is counted several times. The loop belongs only to a separate end state.

</details>

**6. What changes if.** 10^5 questions with different `k` are asked for the same graph with 50 vertices?

<details class="answer">
<summary>Answer</summary>

Calculate 60 powers once (`60·50³ = 7.5·10^6`). Each question: a vector times up to 60 matrices, `1.5·10^5` steps. For 10^5 questions that is too much: then use the recursion or a base larger than 2.

</details>

**7. Explain it back.** Why is the matrix product the right operation?

<details class="answer">
<summary>Answer</summary>

The sum over the middle state `m` is exactly "first to `m`, then on from `m`". So it joins every first half with every second half.

</details>

### Change one thing

In place of the number of walks, you want the **expected value** of a quantity after `k` random steps. Predict the change.

`T` contains probabilities in place of numbers. Then `T^k` contains the probabilities after `k` steps. The mean is the row for the start times the column of the values. If each step pays something, add an extra column that collects it.

### Quick recap

- Same linear step many times: a matrix and fast powers.
- `O(s³·log k)`: save states, `k` is harmless.
- Extra states for sums, constants, long edges, forbidden words.
- (min, +) for shortest ways with exactly `k` edges.
- For many states: find the linear recursion.
