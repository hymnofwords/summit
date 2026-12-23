---
id: PRB-02.06
title: "Variance and Markov/Chebyshev bounds"
level: L5
hard: false
prereqs: [PRB-02.05]
cues: ["variance", "standard deviation", "Markov inequality", "Chebyshev inequality", "probability of a large deviation", "expected value of the square"]
---

> [!story] Two dice games with the same average
> Game A pays 2 coins with chance 2/3 and takes 1 with chance 1/3. Game B pays 1002 with chance 2/3 and takes 2001 with chance 1/3. Both average exactly 1 coin per play. Would you play both with your whole savings?
>
> The average cannot tell them apart. Game A stays near 1. Game B swings by thousands.

You need a second number that says how far results wander from the average. That number is the **variance**. With it you can also say, with certainty, how rarely large wanderings happen.

### The picture: two archers

> [!picture] Same centre, different scatter
> Two archers both average the bull's-eye. One groups the arrows tightly. The other scatters them across the board and only the average lands in the centre.
>
> | On the range | In probability |
> |---|---|
> | one shot | one outcome |
> | the centre of the group | the expected value |
> | the distance of a shot from centre | the deviation `X − E[X]` |
> | average **squared** distance | the variance |
> | its square root, in the same units | the standard deviation |

**Where the picture breaks.** An archer's board is two-dimensional. A random variable is one number. And squaring punishes far shots much more than near ones, which a sense of "typical distance" does not.

![Two charts with the same average of 5: one bunched near 5, one split between 0 and 10.](img/06.svg)

### The idea in plain words

Square each deviation so that too high and too low both count. Average those squares. A small result means values stay near the mean. Two facts then turn a mean and a variance into guarantees. A value that is never negative cannot often be far above its average. Apply that to the squared deviation and you learn how rarely values stray.

### A tiny example by hand

Count the fixed points of a random permutation of 5 items: positions that hold their own value. The mean is 1, from [[PRB-02.01]].

> [!pause] Predict
> How spread out is the count? Guess the variance.
>
> <details class="answer">
> <summary>Exactly 1</summary>
>
> It is 1 for every n of at least 2.
>
> </details>

{{trace: PRB-02/06.trace.md}}

The truth for "3 or more" is 0.0917. Markov allows up to 0.3333 and Chebyshev up to 0.25. Both are honest upper limits, and neither is close. A bound never promises the value, only a ceiling.

### The precise version

$$\operatorname{Var}(X) = E\big[(X - E[X])^2\big] = E[X^2] - E[X]^2.$$

In words: the average square minus the square of the average. The second form follows by expanding the square and using linearity.

**Rules.**

| Change | Effect on variance |
|---|---|
| add a constant | unchanged |
| multiply by `a` | times `a²` |
| sum of independent variables | variances add |
| sum of any variables | variances plus twice every covariance |

The **covariance** of two variables is $E[XY] - E[X]E[Y]$. It is 0 for independent variables. For two indicators it is $P(\text{both}) - P(A)P(B)$. For a sum of indicators,

$$\operatorname{Var}\Big(\sum I_i\Big) = \sum_i p_i(1 - p_i) + 2 \sum_{i<j} \big(P(A_i A_j) - p_i p_j\big).$$

In words: each lamp's own spread, plus how each pair of lamps leans together.

**Markov's inequality.** If $X \ge 0$ and $a > 0$, then $P(X \ge a) \le E[X]/a$.

**Chebyshev's inequality.** For any $X$ and $a > 0$, $P(|X - E[X]| \ge a) \le \operatorname{Var}(X)/a^2$.

### Why it works

> [!why] A mean limits how much can sit far out
> If more than a tenth of people had ten times the average income, those alone would exceed the whole income.

**Markov.** Let $I$ be the indicator of $X \ge a$. On every outcome $aI \le X$: when $I = 1$, $X \ge a$; when $I = 0$, $X \ge 0$. Take averages: $a \cdot P(X \ge a) \le E[X]$. Divide by $a$.

**Chebyshev.** The value $(X - E[X])^2$ is never negative. The event $|X - E[X]| \ge a$ is the same as $(X - E[X])^2 \ge a^2$. Apply Markov with that variable and limit.

**Independent sums.** Shift each variable so its mean is 0, which leaves variances unchanged. Then $E[(X+Y)^2] = E[X^2] + 2E[XY] + E[Y^2]$. Independence gives $E[XY] = E[X]E[Y] = 0$. Only pairwise independence was used, so many independent items add their variances even if the group is not fully independent.

**Check on the archers.** Game A has deviations 1 and −2, so its variance is $\frac{2}{3} \cdot 1 + \frac{1}{3} \cdot 4 = 2$. Game B has variance above two million.

### What it costs

For a sum of independent or nearly independent indicators, one pass is enough. In general the pair sum is O(n²). Look for which pairs have zero covariance: that usually cuts the work to O(n).

### Example problem E1 · How jumpy are the lantern blocks?

> The lanterns of [[PRB-02.01]] return. Print the mean and variance of the number of blocks, `n ≤ 2·10^5`.

**Indicators.** $X_i$ means "a block starts at position $i$", with chance $q_i = p_i (1 - p_{i-1})$. The mean is $\sum q_i$.

**Which pairs are linked?** $X_i$ depends on lanterns $i-1$ and $i$. Two starts that are two or more apart use different lanterns, so they are independent. Neighbouring starts $X_i$ and $X_{i+1}$ share lantern $i$. They can never both happen: the first needs it lit, the second needs it dark. So their covariance is $-q_i q_{i+1}$.

$$\operatorname{Var} = \sum_i q_i(1 - q_i) - 2 \sum_{i} q_i q_{i+1}.$$

In words: own spreads, minus twice the product for each neighbouring pair.

{{code: PRB-02/spreadvar.hpp region=solve}}

**Check.** For three fair lanterns the chances are 1/2, 1/4, 1/4. The own spreads add to 5/8 and the neighbour terms take off 3/8. The variance is 1/4. The trace in [[PRB-02.01]] shows block counts 0, 1 and 2 in 1, 6 and 1 patterns, which gives the same 1/4.

Adding only the own spreads gives 5/8, too high by the negative links. Negative links shrink the spread; positive links widen it.

### Example problem E2 · How many shared birthdays?

> There are `n` people and `d` days, and each birthday is uniform and independent. Print the mean and variance of the number of **pairs** that share a day.

**Lamps.** One lamp per pair, lit when the two birthdays match. Each has chance $1/d$, so the mean is $\binom{n}{2}/d$.

**Do the lamps lean together?** The pairs (Ana, Ben) and (Cy, Dee) use different people, so they are independent. The pairs (Ana, Ben) and (Ana, Cy) share Ana. Both match exactly when Ben and Cy have Ana's day, with chance $1/d^2$. That equals the product of the two chances. So the covariance is 0 again.

Every two lamps have zero covariance, although three of them can be linked: if Ana matches Ben and Ana matches Cy, then Ben matches Cy. Variance only looks at pairs of lamps. So the variance is the sum of the single spreads.

{{code: PRB-02/spreadvar.hpp region=pairs}}

With 95 people and 365 days the mean is about 12.23 and the variance about 12.20. Chebyshev with $a = 7$ gives at most $12.2/49$, under one quarter. So with chance above three quarters the number of matching pairs lies between 6 and 19. The same numbers appear in [[book:MCS:935|MCS §20.3.5 (p. 927 printed)]].

### Standard deviation as a yardstick

The variance has squared units: coins squared, or blocks squared. Its square root $\sigma$ is the **standard deviation**, in the same units as the value. Chebyshev then reads more naturally: for any $c > 0$,

$$P(|X - E[X]| \ge c\,\sigma) \le \frac{1}{c^2}.$$

In words: at most one quarter of the chance lies two or more standard deviations out, and at most one ninth lies three or more out.

This holds for every shape of distribution. For that reason it is weak for well-behaved ones. A sum of many fair coins is bell shaped, and far less than a quarter of it lies beyond two standard deviations.

**Why averaging many samples works.** Take `m` independent copies with variance $v$. Their sum has variance $mv$. Their average is the sum divided by `m`, so its variance is $mv/m^2 = v/m$. The standard deviation shrinks like $1/\sqrt{m}$. To halve the typical error you need four times the samples. This one line is behind every sampling estimate.

### Using the bounds in a solution

Bounds appear when you want to know a **randomised** method is safe. Suppose you pick 100 random positions and report the fraction of odd numbers. The number of odd picks is a sum of 100 independent indicators, with variance at most 25. Chebyshev gives $P(|\text{fraction} - p| \ge 0.2) \le 25/400 = 1/16$. With 400 samples the variance is at most 100 and the bound is 1/64. Four times the samples gives a quarter of the failure bound. Note that the size of the whole array never appears.

This bound is weak but free. Stronger, exponentially small bounds exist for independent sums (the Chernoff bound, a later probability article on randomised techniques, PRB-03).

**The second moment trick.** To show something usually happens at all, let $X$ count the ways it can happen. Then $P(X = 0) \le \operatorname{Var}(X)/E[X]^2$, from Chebyshev with $a = E[X]$. If the variance is much smaller than the squared mean, zero is rare.

### Worked example: a hundred throws of a die

One throw has mean 3.5 and variance `35/12`, about 2.92. For the total of 100 throws both are multiplied by 100: mean 350, variance 292, standard deviation 17.1.

Chebyshev then says: the total lies outside `350 ± 51` (three deviations) with chance at most `1/9`. In truth it is about 0.3 percent. The bound is rough because it must hold for every distribution. But it needs nothing except the variance, and for a proof that is often enough.

Notice the square root. A hundred times as many throws give only ten times the deviation. So the **average** of the throws comes closer to 3.5, while the total itself strays further and further from its mean.

### Where the picture breaks

A variance is one number; it does not show the shape. Two charts can share mean and variance and still look different. A variable with a rare huge value may have an enormous or infinite variance, where Chebyshev says nothing useful. And for values that can be negative, Markov does not apply at all.

### Mistakes and misconceptions

> [!watch] Markov on a negative variable
> If $X$ is +1 or −1 equally, $E[X] = 0$, but $P(X \ge 1) = \frac{1}{2}$. Markov needs $X \ge 0$.

> [!watch] Adding variances of things that depend on each other
> For one flip X (0 or 1) the variance is 1/4. For `X + X = 2X` it is 1, not 1/2. If two values rise together, the spread grows faster than the sum. You may add only for independent ones, or you add twice the covariance.

> [!watch] Forgetting the square of a factor
> If all lengths are measured in millimetres instead of centimetres, each value is 10 times as large. The variance is then 100 times as large, the standard deviation 10 times. With the factor 10 for the variance, a bound from Chebyshev is wrong by a factor of 10.

> [!watch] Reading a bound as the answer
> Chebyshev's 1/4 is a ceiling. The real chance of 3 or more fixed points is 11/120.

> [!watch] Using E[X²] = E[X]²
> That makes every variance 0. A fair coin has $E[X^2] = \frac{1}{2}$ and $E[X]^2 = \frac{1}{4}$.

> [!watch] Halving the bound for one side
> "At most 1/4 lie 2 standard deviations away, so at most 1/8 above." That is not proved: all of them may lie above. The bound holds for both sides **together**. For one side use 1/4, or the special one-sided bound 1/5.

> [!watch] Losing digits in the subtraction
> The values are 10^9 and 10^9 + 1. The squares are near 10^18, and a `double` rounds them to multiples of 128. The difference should be 0.25 and comes out as 0 or 128. Subtract the mean first, and square the small deviations.

### Check yourself

**1. Compute.** Variance of one fair die.

<details class="answer">
<summary>Square the average</summary>

$E[X^2] = 91/6$ and $E[X]^2 = 49/4$, so $35/12$.

</details>

**2. Compute.** Variance of 10 fair coin heads.

<details class="answer">
<summary>Independent sum</summary>

$10 \cdot \frac{1}{4} = 2.5$.

</details>

**3. Predict.** The average time to finish a job is 5 minutes. At most what fraction of jobs can take 50 minutes or more?

<details class="answer">
<summary>Markov</summary>

At most 1/10. If more than a tenth took 50 minutes, these alone would give an average above 5. This needs times that are never negative.

</details>

**4. Find the bug.** A code computes the block variance as `var += start * (1 - start)` only.

<details class="answer">
<summary>Linked neighbours</summary>

It drops the covariance $-q_i q_{i+1}$. On three fair lanterns it prints 0.625 instead of 0.25.

</details>

**5. What changes?** Two events can happen together with chance larger than the product.

<details class="answer">
<summary>Positive covariance</summary>

The covariance is positive, so the variance of the sum grows.

</details>

**6. Explain it back.** Why is Chebyshev only Markov in disguise?

<details class="answer">
<summary>Square first</summary>

The squared deviation is non-negative, and "far from the mean" means "squared deviation large".

</details>

**Change one thing.** Make the lanterns depend on a shared fuse: with chance 1/2 all are lit, else all dark. Predict the variance of the block count. It is $\frac{1}{4}$: the count is 1 or 0 with equal chance. The formula above no longer applies, because it assumed independence.

### Book shelf for this lesson

[[book:MCS:923|MCS ch. 20 (pp. 915–942 printed)]] proves both inequalities and adds sampling sizes and the Chernoff bound. [[book:CM:400|Concrete Mathematics §8.2 (p. 387 printed)]] derives variance rules and estimates a variance from samples.
