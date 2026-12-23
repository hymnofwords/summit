---
id: PRB-01.06
title: "Expectation and its linearity"
level: L4
hard: false
prereqs: [PRB-01.05]
cues: ["expected value", "expected number of", "linearity of expectation", "indicator trick", "average over all permutations", "sum over all arrangements", "expected number of pairs", "contribution technique"]
---

> [!story] The shuffled tiles
> Take letter tiles `A, A, B, B`, shuffle them and lay them in a row. How many neighbouring pairs match, on average? Listing the six distinct orders gives totals `2, 0, 1, 1, 0, 2`, an average of 1.
>
> With forty tiles there are billions of orders. Yet the average still falls out of one line of arithmetic, because you never need the orders. You need the chance that one particular neighbouring place matches, and then you add.

The **expected value** of a number is its average over all outcomes, weighted by probability. Its great property is that the expected value of a sum is the sum of the expected values, **even when the parts depend on each other**.

### The picture: splitting a restaurant bill

> [!picture] The average bill
> A group orders dishes. What each person orders depends on what the others order. Still, the average total of the evening is the average cost of dish one, plus the average cost of dish two, and so on. The bill adds up, whatever the habits behind it.
>
> | At the restaurant | In probability |
> |---|---|
> | one evening | one outcome |
> | one dish slot | one indicator or part `X_i` |
> | total bill | `X = X_1 + X_2 + ...` |
> | average cost of a slot | `E[X_i]` |
> | average total | the sum of the averages |

![Four letters give three neighbouring places, each with a light that is on when its two letters match. The expected number of lights on is one third three times, which is 1.](img/lights.svg)

### The idea in plain words

**Break the number into many small parts, each easy.** The favourite parts are indicators: 1 if something happens at a particular place, otherwise 0. The expected value of an indicator is the probability of its event. So "expected number of things" equals "sum over places of the chance a thing is there".

### A tiny example by hand

> [!pause] Before the table: predict
> Without listing orders, what is the chance that positions 1 and 2 of a shuffled `AABB` match?

{{trace: PRB-01/pairs.trace.md}}

The total is 6 over 6 orders. Per place: the second tile equals the first with chance `1/3`, because one of the other three tiles matches. Three places give `3 x 1/3 = 1`. Same answer, no listing.

### The precise version

**Definition.** `E[X] = sum over outcomes of P(w) X(w)`, which also equals `sum over values v of v P(X = v)`.

**Linearity.** `E[aX + bY] = a E[X] + b E[Y]`, for any `X, Y`.

**Indicators.** `E[I_A] = P(A)`.

**Recipe.**
1. Write the quantity as a sum of indicators, one per place, pair or object.
2. Find the chance of one indicator, using symmetry.
3. Add them.

For matching neighbours in a random arrangement with letter counts `c`: two given places hold the same letter with chance `sum c(c-1) / (n(n-1))`. There are `n - 1` neighbouring places, so the expectation is `sum c(c-1) / n`.

{{code: PRB-01/pairs.teach.cpp region=solve}}

### Why it works

**In one breath.** An average of a sum is a sum of averages because you may add the table by rows or by columns.

**Proof.** `E[X + Y] = sum over w of P(w) (X(w) + Y(w))`. Split the sum into `sum P(w) X(w)` and `sum P(w) Y(w)`. These are `E[X]` and `E[Y]`. No assumption about how `X` and `Y` are related was used.

**Why one place is enough.** In a uniform shuffle every ordered pair of tiles is equally likely to occupy places `i` and `i+1`. There are `n(n-1)` ordered pairs and `sum c(c-1)` of them match.

**Products are different.** `E[XY] = E[X]E[Y]` holds for independent variables, and can fail otherwise. For `Y = X`, a fair coin gives `E[X^2] = 1/2` but `E[X]^2 = 1/4`.

**Check on the tiny example.** `c = 2, 2`: `(2 + 2)/4 = 1`. ✓

### What it costs

One pass to count letters, `O(n)`. Listing arrangements costs `O(n! n)`. That gap is the point.

### Example problem E1: matching neighbours

> **Problem.** The letters of a word are shuffled uniformly. Print the expected number of neighbouring places holding equal letters, as a reduced fraction.
>
> Limits: `1 ≤ length ≤ 10^6`, capital letters.
>
> Example: `AABB` prints `1/1`. `AB` prints `0/1`.

**Plan.** Count letters, add `c(c-1)`, divide by `n`.

**Testing.** The program was compared with a brute force over all `n!` position orders.

**Contest version,** adding the ordered pairs as they appear:

{{code: PRB-01/pairs.contest.cpp region=snippet}}

**The contribution technique.** The same idea counts totals over all arrangements: total = expectation times number of arrangements. To sum a value over all subsets, count for each element how many subsets use it.

### Worked example: how often do five heads come in a row?

Toss a coin 100 times. How many places are there at which five heads begin? There are 96 possible places, each with chance `1/32`. So on average `96 / 32 = 3`.

And how likely is it that there is at least one? Not 3, naturally, and not near 1 either: it is about 0.81. The places overlap. Where five heads begin, the next place has a good chance as well, so they come in clusters. The average does not see that.

So keep three questions apart: "how many on average" (linearity, no trouble), "at least one" (needs a DP over the current run), and "the longest run" (a DP as well). People who invent coin tosses usually write too few long runs. In 100 real tosses five equal in a row are the rule.

Adding averages is always allowed. Reading a chance out of an average is allowed only as an upper bound: the chance of at least one is never more than the average.

### Where the picture breaks

> [!picture] Where adding averages is not enough
> The bill adds. Other questions about an evening do not.
>
> | The picture says | What to remember |
> |---|---|
> | totals add | maxima do not: `E[max(X,Y)]` is not `max(E[X], E[Y])` |
> | dishes add | ratios do not: `E[X/Y]` is not `E[X]/E[Y]` |
> | the average says what to expect | it may be a value that never happens, like 3.5 on a die |
> | a finite menu | with endlessly many parts, the sum needs to converge |

### Mistakes and misconceptions

> [!watch] Asking for independence before adding
> Whether place 1 is a peak depends on place 2, so you do not dare to add. But averages may always be added: `E[X + Y] = E[X] + E[Y]`, even for `Y = X`. Independence is needed only for products.

> [!watch] Multiplying the expectations of variables that depend on each other
> For one die `E[X] = 3.5`, and `3.5² = 12.25`. But `E[X · X]` is `91/6`, about 15.17, because large values meet large values. The product rule needs independence. The rule for sums does not.

> [!watch] Using c squared
> Two places hold two different tiles, so the matching pairs number `c(c-1)`, not `c^2`. With one `A`, `c^2` predicts a match with itself.

> [!watch] Counting `n` neighbouring places
> `AABB` has three neighbouring places, each a match with the chance 1/3: together 1. With four places you get 4/3. Only in a ring is the last tile beside the first, and there it is `n`.

> [!watch] Moving the expectation into a function
> For one die `1 / E[X] = 0.286`, but `E[1 / X]` is `(1 + 1/2 + … + 1/6) / 6 = 0.408`. The order matters for every function that is not a straight line. Compute the function for each outcome first, and average afterwards.

> [!watch] Averaging the values without their chances
> A ticket wins 10 with the chance 1/10, otherwise 0. The middle of 0 and 10 is 5, but the expected gain is `0.9 · 0 + 0.1 · 10 = 1`. Each value counts as often as it occurs. Multiply first, then add.

> [!watch] Rounding an expected value
> A die has the expected value 3.5, which it never shows. If you round to 4 because "a die shows whole numbers", 100 dice give 400 instead of 350. The expected value is an average over many games and may be a fraction.

### Check yourself

**1. Predict.** Expected number of heads in 10 flips?

<details class="answer">
<summary>Ten indicators</summary>

`10 x 1/2 = 5`.

</details>

**2. True or false.** Expected number of fixed points of a random permutation is 1 for every `n`.

<details class="answer">
<summary>Chance that item i stays</summary>

True: `n` indicators of chance `1/n` each.

</details>

**3. Find the bug.** A solution computes `1 - (1 - p)^n` as the expected number of successes.

<details class="answer">
<summary>What does that expression measure?</summary>

This is the chance of **at least one** success. The expected number is `n p`. For `n = 2`, `p = 1/2` they are 3/4 and 1.

</details>

**4. What changes if...** the tiles form a circle?

<details class="answer">
<summary>Count the places</summary>

There are `n` places, so the answer is `sum c(c-1)/(n-1)` for `n >= 2`.

</details>

**5. Compute by hand.** Throw 3 balls into 3 boxes. Expected empty boxes?

<details class="answer">
<summary>One indicator per box</summary>

A box is empty with chance `(2/3)^3 = 8/27`, so `3 x 8/27 = 8/9`.

</details>

**6. Explain it back.** Why can you add without knowing how the parts interact?

<details class="answer">
<summary>Which order of summation?</summary>

The definition is a sum over outcomes, and a sum of two terms per outcome can be split into two sums.

</details>

### Worked example: inversions

An inversion is a pair of positions whose values are in the wrong order. In a random permutation of `n` items, take one pair of positions: each order of their two values is equally likely, so the indicator has expectation `1/2`. There are `n(n-1)/2` pairs, so the expected number is `n(n-1)/4`. For `n = 3` the six permutations have `0, 1, 1, 2, 2, 3` inversions, an average of `1.5`.

### Worked example: records

Scan a random permutation and count the values larger than everything before them. The indicator for position `i` asks whether the largest of the first `i` items sits at the end of that prefix. By symmetry that happens with chance `1/i`. So the expected number of records is `1 + 1/2 + ... + 1/n`, about `ln n`. The records are related to each other, and linearity does not care.

### Worked example: comparisons in quicksort

With random pivots, when are the values of rank `i` and `j` compared? Look at the ranks from `i` to `j`. They stay together until one of them is chosen as pivot. The two are compared only if the first chosen is `i` or `j`, a chance of `2/(j - i + 1)`. Adding over all pairs gives about `2n ln n` comparisons. For `n = 3` the sum is `1 + 1 + 2/3 = 8/3`.

This is a good test of the method: a whole recursive process, analysed with one indicator per pair.

### How to find the right indicators

Ask what is being counted and give each possible instance its own indicator: each place, each pair, each element, each triple. Then ask for the chance of one instance, usually by symmetry: "which of these few things comes first?" If one instance is still hard, you have chosen instances that are too large; split them.

### Worked example: sums over all subsets

How much do the sizes of all subsets of `n` items add up to? Pick a subset uniformly: each item is in it with chance `1/2`, so the expected size is `n/2`. Multiply by the `2^n` subsets: `n x 2^(n-1)`. For `n = 3` that is `12`.

The same idea sums the largest element over all non-empty subsets of sorted values `v_0 < v_1 < ...`. Value `v_i` is the maximum exactly when it is chosen and nothing larger is, so it is counted in `2^i` subsets. The total is `v_0 + 2 v_1 + 4 v_2 + ...`. For values `1, 2, 3` it is `1 + 4 + 12 = 17`.

### Expectation of a square

`X` counts heads in `n` fair flips, `X = I_1 + ... + I_n`. Then `X^2` is the sum of all products `I_i I_j`. When `i = j` the product is `I_i`, with expectation `1/2`. When `i != j` it is 1 only if both are heads, `1/4`. So `E[X^2] = n/2 + n(n-1)/4`. Expanding a power into pairs or triples of indicators is the standard way to get sums of squares and cubes over all arrangements.

### Change one thing

Ask for the expected number of pairs of equal letters **anywhere**, not only neighbours. The answer is then fixed: every pair exists in every order. Predict it for `AABB`: two pairs, no randomness at all.

### Variants and extensions

- **Expected inversions** of a random permutation: `n(n-1)/4`.
- **Expected distinct values** appears in [[PRB-01.09]].
- **Random graphs:** expected triangles is the number of triples times `p^3`.
- **Sum of squares:** write `X^2` as a sum over pairs of indicators.

### What to practise next

- Derive the expected inversions.
- Compute the expected number of runs of equal letters from the matches.
- Continue with expected-value DP.

### Quick recap

- `E[X]` is the weighted average.
- Sums of expectations need no independence.
- Count things with indicators.
- Products and maxima need more care.
