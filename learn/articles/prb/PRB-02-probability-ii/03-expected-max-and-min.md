---
id: PRB-02.03
title: "Expected max and min"
level: L5
hard: false
prereqs: [PRB-02.02]
cues: ["expected maximum", "expected minimum", "largest of the rolls", "smallest chosen number", "tail sum", "P(X >= t)"]
---

> [!story] The three spinners
> A fair-ground game has three spinners, numbered 1–2, 1–3 and 1–6. You spin all three and are paid the **highest** number, in coins. What should the stall charge to break even?
>
> The first idea: the average of each spinner is 1.5, 2 and 3.5, so the answer is 3.5. That is wrong. The true value is 3.75.

The mistake is treating "largest" like "sum". The average of a sum is the sum of the averages. The average of a maximum is **not** the maximum of the averages. Sometimes the small spinner wins.

Listing all 36 outcomes works here. With 1,000 spinners of up to 1,000 faces, listing is impossible. There is still a short route.

### The picture: a water mark on a ladder

> [!picture] Marks on a flood pole
> [[PRB-01.09]] pictured a staircase for counting. Stand a pole in a river. It has a mark at height 1, 2, 3 and so on. A flood of height 4 wets the first four marks. So the height equals the **number of wet marks**. Now give each mark a lamp that lights when the water reaches it.
>
> | On the pole | In probability |
> |---|---|
> | the flood height | the value `X`, such as the maximum |
> | mark number `t` | the event `X ≥ t` |
> | the lamp on mark `t` | its indicator |
> | number of lit lamps | `X` itself |
> | average height | sum of the chances of the marks |

**Where the picture breaks.** The pole measures whole numbers from 1 upwards. A quantity that can be negative, or a fraction, needs extra care. The picture also says nothing about which spinner caused the flood.

### The idea in plain words

A number that is a whole count of levels equals the number of levels it reaches. So its average is the sum, over levels, of the chance of reaching that level. For a maximum, "reaching level t" means "at least one spinner reaches t". That is easiest to find from its opposite: **every** spinner stays below t.

![Three trials with values 4, 2 and 5. Each column has one gold mark per level the value reaches, up to level 5.](img/03.svg)

### A tiny example by hand

Work out the three spinners level by level.

> [!pause] Predict
> What is the chance that the peak is at least 1? And at least 6?
>
> <details class="answer">
> <summary>Certain and one sixth</summary>
>
> Every spinner shows at least 1, so the first is 1. Only the 6-face spinner can reach 6, with chance 1/6 = 6/36.
>
> </details>

{{trace: PRB-02/03.trace.md}}

Each row asks one question and needs one multiplication. Adding the last column gives 135/36, which is 3.75. That is the fair price.

### The precise version

For a variable $X$ that takes whole values $0, 1, 2, \ldots$,

$$E[X] = \sum_{t \ge 1} P(X \ge t).$$

In words: add the chance of reaching each level.

**Maximum of independent values.** With $M = \max(X_1, \ldots, X_n)$,

$$P(M \ge t) = 1 - \prod_i P(X_i < t).$$

For a uniform spinner with $f$ faces, $P(X < t) = \min(t-1, f) / f$.

{{code: PRB-02/peak.hpp region=solve}}

**Minimum.** The minimum reaches `t` only when every value reaches `t`, so no subtraction from one is needed:

$$P(\min \ge t) = \prod_i P(X_i \ge t).$$

{{code: PRB-02/peak.hpp region=low}}

The minimum can never exceed the smallest number of faces, so its loop stops there.

### Why it works

> [!why] One value, many ones
> A whole number $X$ equals $1 + 1 + \cdots + 1$, with one term for each level up to $X$.

**Steps.** Write $X = \sum_{t \ge 1} I_{[X \ge t]}$. When $X = x$, exactly the indicators with $t \le x$ are 1, so there are $x$ of them. Take expected values and use linearity from [[PRB-02.01]]. Each term becomes $P(X \ge t)$. The number of terms is finite because $X$ is bounded here.

**Check on a die.** For one six-sided die the terms are 6/6, 5/6, 4/6, 3/6, 2/6 and 1/6. They add to 21/6 = 3.5, the usual mean.

This is the same swap as in [[PRB-02.02]]: a table of (outcome, level), added by levels instead of by outcomes.

### What it costs

The maximum loop runs for every level up to the largest face count, and for every spinner: O(n · top). With n = 1,000 and top = 1,000 that is 10^6 multiplications. Listing outcomes would take up to 1000^1000 steps.

If all spinners have the same `f` faces, the loop is O(f), using a fast power for $((t-1)/f)^n$. If the faces are huge and equal, a formula with a sum of powers may be needed, but that is rare.

### Two dice, and a useful check

For two six-sided dice the maximum has mean 161/36, about 4.47. The minimum has mean 91/36. Their sum is 252/36 = 7, the sum of the two die means.

That is no accident. For two numbers, $\max + \min = a + b$ on every outcome, so linearity gives $E[\max] + E[\min] = E[a] + E[b]$. This is a free test for your code.

**It stops at two.** For three dice the maximum has mean 119/24 and the minimum 49/24. Their sum is still 7, because the dice are symmetric around 3.5. The three-dice total averages 10.5. The middle die takes the other 3.5.

### Draws without replacement: a gap argument

Now draw `k` **different** numbers from 1 to `n`, all sets equally likely. What are the average smallest and largest?

Here the values are dependent, so the product formula no longer applies. Use a picture instead. Lay out the `n` numbers as cards in a row. Mark `k` of them. The `n − k` unmarked cards fall into `k + 1` gaps: before the first mark, between marks, and after the last.

By symmetry every gap has the same expected length, $(n-k)/(k+1)$. The smallest mark is one past the first gap:

$$E[\min] = 1 + \frac{n-k}{k+1} = \frac{n+1}{k+1}, \qquad E[\max] = \frac{k(n+1)}{k+1}.$$

In words: the marks split the range into `k + 1` equal average parts.

For 2 numbers from 1 to 6 this gives 7/3 and 14/3. With replacement, two dice give 91/36 and 161/36 instead. Read the statement to learn whether repeats are allowed.

**Why the gaps are equal.** Think of the cards on a circle with one extra marker card at the join, and cut at a random card. Every gap can be turned into every other gap by rotating, so none is special. This rotation argument is worth remembering.

### Example problem E1 · The auction of boxes

> Box `i` holds a random whole prize from 1 to `a[i]`, uniform and independent. You open all boxes and keep the best prize. Print its expected value. `n ≤ 1000`, `a[i] ≤ 1000`.

**Reading.** "Best prize" means maximum. The ranges differ, so there is no single power formula.

**Plan.** Sum over levels. For level `t`, multiply over boxes the chance of being below `t`, and subtract from one.

This is the spinner function, unchanged. For boxes of 2, 3 and 6 it prints 3.75. The program was checked against listing all outcomes on random small inputs.

**What if the prizes are not uniform?** Keep the same skeleton. Precompute, for each box, the chance of being below each level with a running total. Then the product per level is still a short loop.

**Larger of several, then add.** A problem may add the maxima of separate groups. Linearity lets you compute each group's maximum alone and add, even if you cannot compute the sum's distribution.

### The same gaps in disguise

The gap argument answers questions that do not mention a minimum at all.

**The first ace.** Shuffle a deck of `n` cards holding `k` aces. How many cards are turned until the first ace appears? The positions of the aces are a random set of `k` numbers from 1 to `n`. The first ace is at their minimum. So the answer is $(n+1)/(k+1)$. For 52 cards and 4 aces that is 10.6.

**The longest untouched end.** With the same setup, the cards after the last ace form one gap. Its expected size is $(n-k)/(k+1)$, for the same reason.

**The span.** The expected distance between smallest and largest is

$$E[\max] - E[\min] = \frac{(k-1)(n+1)}{k+1}.$$

In words: of the `k + 1` equal parts, `k − 1` lie between the two extreme marks.

### Choosing a method

| What is random | Tool for the maximum |
|---|---|
| independent values | product of "below t" chances |
| distinct draws from 1..n | gap formula |
| draws with replacement from a given list | (fraction of list at most v)^k |
| values built by a process | a DP whose state holds the current maximum |

For the third row, sort the list. The chance that the maximum is at most the `i`-th smallest value is $(i/n)^k$. Subtract neighbouring values to get the chance of landing exactly there. Practice task 03 asks you to write it.

For the smallest value, turn every "at most" into "at least" and use the same program.

### Where the picture breaks

The water mark shows how high the flood rose, not who caused it. Questions such as "which box wins" need the chance that box `i` is the largest, with a tie rule. That is a different sum over `t`. The pole also cannot handle a continuous value, such as uniform real numbers: there the sum becomes an integral. A contest problem at this level almost always uses whole values.

**Why maxima refuse linearity.** $E[\max(X, Y)] \ge \max(E[X], E[Y])$ always. Equality holds only if the same one is always largest. Our spinners give 3.75 against 3.5.

### Mistakes and misconceptions

> [!watch] Maximum of the averages
> For two dice it predicts 3.5 instead of 161/36. The average of a maximum is at least as large.

> [!watch] Starting the tail sum at t = 0
> $P(X \ge 0) = 1$ adds a spare 1. For the three spinners this gives 4.75 instead of 3.75.

> [!watch] Using below-or-equal instead of below
> $\min(t, f)/f$ is the chance of at most `t`. It gives $P(M > t)$, which shifts the whole sum by one level.

> [!watch] Multiplying chances when draws influence each other
> Two different numbers from 1 to 3: "both at most 2" has the chance `1/3`, since only one of three pairs fits. The product gives `2/3 · 2/3 = 4/9`. The product is right only if a drawn number is put back. Otherwise count the pairs.

> [!watch] Dividing whole numbers
> `(t - 1) / f` with `t = 4`, `f = 6` is 0 in C++, not 0.5. All chances become 0, and the expected maximum equals the number of levels, here 6. Write `(double)(t - 1) / f`.

> [!watch] Going beyond the smallest die
> A die with 4 faces and one with 6: the minimum is at most 4. For `t = 5` the factor is `4 − 5 + 1 = 0`, for `t = 6` it is −1, and the product may become positive again. End the loop at the smallest number of faces.

> [!watch] Using the rule for two dice with three
> For two values, larger plus smaller is the whole sum. With three dice 1, 4, 6 the sum is 11, but `6 + 1 = 7`: the middle one is missing. Compute the maximum by itself for three or more.

### Check yourself

**1. Compute.** One fair coin shows 1 or 2. What is the expected maximum of two such coins?

<details class="answer">
<summary>Two levels</summary>

$P(M \ge 1) = 1$ and $P(M \ge 2) = 1 - 1/4 = 3/4$. The sum is 1.75.

</details>

**2. Predict.** What does `expected_low` return for one spinner with 6 faces?

<details class="answer">
<summary>One value only</summary>

3.5. With one spinner the minimum is the value itself.

</details>

**3. True or false.** "If all values are equal to 5 with certainty, the maximum is 5."

<details class="answer">
<summary>No randomness</summary>

True, and the tail sum gives 1 five times. It is a good edge test.

</details>

**4. Work it out.** Draw 3 different numbers from 1 to 11. What is the expected largest?

<details class="answer">
<summary>Gap formula</summary>

$3 \cdot 12 / 4 = 9$.

</details>

**5. What changes?** You want the second largest of `n` uniform dice.

<details class="answer">
<summary>Count how many reach t</summary>

$P(\text{second} \ge t)$ is the chance that at least two dice reach `t`: one minus the chance of none or exactly one.

</details>

**6. Explain it back.** Why is the opposite event used for the maximum but not for the minimum?

<details class="answer">
<summary>"All" multiplies</summary>

"All below t" and "all at least t" are both products for independent values. "At least one" is not.

</details>

**Change one thing.** Replace the 6-face spinner with one that shows 4 faces. Predict whether the answer falls below 3, then run `peak.main.cpp` with faces `2 3 4`. The level sum gives it in four short rows.

### Book shelf for this lesson

[[book:MCS:890|MCS §19.5]] gives linearity and the hat-check count. [[book:CLRS:202|CLRS §5.4.3]] bounds a longest streak with exactly this kind of level sum, written over lengths. The next lesson, [[PRB-02.04]], replaces independent spins with a process that walks from state to state.
