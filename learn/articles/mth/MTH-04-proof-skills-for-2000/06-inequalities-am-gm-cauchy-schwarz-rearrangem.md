---
id: MTH-04.06
title: "Inequalities (AM–GM, Cauchy–Schwarz, rearrangement)"
level: L6
hard: true
prereqs: [MTH-04.05]
cues: ["maximise the product with a fixed sum", "minimise the sum of squares", "pair two arrays to minimise the sum of products", "lower bound on a sum", "AM-GM", "Cauchy-Schwarz", "rearrangement inequality", "balance two terms", "choose the block size"]
---

> [!story] The packets and the multiplier
> A game gives you $s$ energy points to split among $k$ engines, each getting at least 1. Power is the **product** of the shares. With $s = 100$ and $k = 3$, is it better to spread evenly or to starve two engines and feed one? And with $s = 10^{18}$, what then?
>
> You cannot try all splits. An inequality tells you the shape of the best one before you compute anything.

An inequality is a promise about **every** input. In contests it does three jobs: it names the best arrangement, it gives a bound that shows your answer cannot be beaten, and it tells you how fast a method really is.

### The picture: a fixed length of fence

> [!picture] The squarest field wins
> You have a fixed length of fence for a rectangular field. A long thin field encloses little. Making the two sides more equal, while their sum stays put, always gains area.
>
> | At the farm | In the algebra |
> |---|---|
> | the two side lengths | two numbers $x, y$ |
> | total fence fixed | $x + y$ fixed |
> | area | the product $xy$ |
> | squaring up the field | moving $x$ and $y$ together |

**Where the picture breaks.** The square is best for a **product** with a fixed sum. Other goals, such as a sum of squares, prefer the opposite extreme.

> [!picture] Big notes and big piles
> You may take notes of values 2, 5 and 9 in the quantities 1, 4 and 6, matching each value to one quantity. To collect the most, take the most of the biggest note.
>
> | At the counter | In the theorem |
> |---|---|
> | note values | sorted array $a$ |
> | quantities | array $b$, in any order |
> | total money | $\sum a_i b_{\sigma(i)}$ |
> | greedy hands | both sorted the same way |

**Where this picture breaks.** With negative values "most" is less obvious. The theorem still holds, but your intuition about money does not.

### The idea in plain words

A square is never negative. From that one fact come three tools. **AM–GM** says evening out numbers raises their product. **Cauchy–Schwarz** says a sum of products is limited by two sums of squares. **Rearrangement** says pairing big with big gives the largest total.

### A tiny example by hand

Prices `2 5 9`, counts `1 4 6`. Here are all six pairings.

> [!pause] Predict
> Which order of counts gives the largest total, and which the smallest?
>
> <details class="answer">
> <summary>Same order and opposite order</summary>
>
> `1 4 6` gives the largest, and `6 4 1` the smallest.
>
> </details>

{{trace: MTH-04/06.trace.md}}

The first row and the last row are the two extremes. Every other order sits between them.

![A curve of the product x times (10 minus x), highest in the middle, showing that equal halves maximise the product.](img/06.svg)

### The precise version

For numbers $x_1, \ldots, x_k \ge 0$ and real arrays $a, b$:

$$\frac{x_1 + \cdots + x_k}{k} \ge (x_1 x_2 \cdots x_k)^{1/k} \qquad \text{(AM–GM)}$$

The average is at least the geometric mean, with equality only when all are equal.

$$\Big(\sum a_i b_i\Big)^2 \le \Big(\sum a_i^2\Big)\Big(\sum b_i^2\Big) \qquad \text{(Cauchy–Schwarz)}$$

A squared dot product is at most the product of the squared lengths, with equality when one array is a multiple of the other.

**Rearrangement.** If $a$ is sorted upwards, $\sum a_i b_{\sigma(i)}$ is largest when $b_{\sigma}$ is sorted upwards and smallest when it is sorted downwards.

{{code: MTH-04/pairs.hpp region=pairing}}

### Why it works

> [!why] Each proof is one small improvement or one square

**Two numbers.** $(x - y)^2 \ge 0$ rearranges to $xy \le ((x+y)/2)^2$. 

**Many numbers, by smoothing.** Let $A$ be the average. If not all are equal, one is below $A$ and one above, say $p < A < q$. Replace them by $A$ and $p + q - A$. The sum is unchanged. The product of the pair grows, because $A(p+q-A) - pq = (A-p)(q-A) > 0$. One more number now equals $A$. After at most $k - 1$ steps all equal $A$, and the product is $A^k$. So it was at most $A^k$ from the start. (If some $x_i = 0$, the claim is immediate.)

**Cauchy–Schwarz.** The sum $\sum (a_i t - b_i)^2$ is never negative for any real $t$. It is a quadratic in $t$ with leading coefficient $\sum a_i^2$. A quadratic that never dips below zero has discriminant at most 0, which is the inequality. If all $a_i = 0$, both sides are 0.

**Rearrangement, by exchange.** Suppose $a_i < a_j$ but $b_i > b_j$ are paired. Swapping the two partners changes the total by $(a_j - a_i)(b_i - b_j) > 0$. So a best pairing has no such pair out of order.

> [!pause] Recap
> Smoothing and swapping share one shape. What is it?
>
> <details class="answer">
> <summary>Improve until you cannot</summary>
>
> Show a non-ideal arrangement can be changed to a better one. The ideal is what survives.
>
> </details>

### Example problem E1: the engines

> Split $s$ into $k$ positive whole parts to maximise the product, modulo $10^9 + 7$.

AM–GM says equal parts, but parts must be whole. Use the smoothing step on integers: if two parts differ by 2 or more, moving one unit from the large to the small raises the product, since $(p+1)(q-1) - pq = q - p - 1 > 0$. So all parts differ by at most 1. That fixes them: $s \bmod k$ parts of size $\lfloor s/k \rfloor + 1$ and the rest of size $\lfloor s/k \rfloor$.

{{code: MTH-04/split.hpp region=even}}

For $s = 100$, $k = 3$ the parts are 34, 33, 33, product 37026. The modulus is applied only to the final product. Comparing **remainders** to find the best split would be wrong, which is why the shape was proved first.

### Example problem E2: choosing a block size

> A method costs $n/B$ steps for jumping over blocks and $qB$ for working inside them. Which $B$?

AM–GM: $n/B + qB \ge 2\sqrt{nq}$, with equality when $n/B = qB$. So $B = \sqrt{n/q}$. The rule of thumb "balance the two terms" is AM–GM. It appears in square-root decomposition, [[DS-11.01]].

### Example problem E3: a bound from Cauchy–Schwarz

> A graph has $m$ edges on $n$ vertices. How small can the sum of squared degrees be?

Take $a_i = 1$ and $b_i = d_i$. Then $(\sum d_i)^2 \le n \sum d_i^2$. The degrees add to $2m$, so $\sum d_i^2 \ge 4m^2/n$. An algorithm that loops over pairs of neighbours of each vertex does at least about that much work. The bound needed no graph theory at all.

A related form is handy for fractions: $\sum x_i^2 / y_i \ge (\sum x_i)^2 / \sum y_i$ for positive $y_i$.

### Worked example: the fraction form at work

> For positive $a, b, c$, show $\dfrac{a^2}{b+c} + \dfrac{b^2}{c+a} + \dfrac{c^2}{a+b} \ge \dfrac{a+b+c}{2}$.

Start from Cauchy–Schwarz with the two rows $x_i/\sqrt{y_i}$ and $\sqrt{y_i}$. Their products are $x_i$, so $(\sum x_i)^2 \le (\sum x_i^2/y_i)(\sum y_i)$. That is the fraction form.

Now read off $x = (a, b, c)$ and $y = (b+c, c+a, a+b)$. The denominators add to $2(a+b+c)$. So the left side is at least $(a+b+c)^2 / (2(a+b+c))$, which is the right side. Equality needs $x_i/y_i$ to be the same for all three, which happens when $a = b = c$.

The skill is choosing the rows. Put the thing you want to **bound** in one sum, and make the other sum something you already know.

### The chain of means

For positive numbers there are four averages, and they always come in this order:

$$\text{harmonic} \le \text{geometric} \le \text{arithmetic} \le \text{quadratic}.$$

| Name | Formula for two numbers | When it appears |
|---|---|---|
| harmonic | $2xy/(x+y)$ | average speed over equal distances |
| geometric | $\sqrt{xy}$ | average growth factor |
| arithmetic | $(x+y)/2$ | ordinary average |
| quadratic | $\sqrt{(x^2+y^2)/2}$ | size of a typical deviation |

All four are equal only when the numbers are. For 2 and 8 they are 3.2, 4, 5 and about 5.83. The right-hand step is Cauchy–Schwarz with a row of ones. The left-hand step is AM–GM applied to $1/x$ and $1/y$.

Use the chain when a statement averages in an unusual way. A lorry that goes out at speed 20 and returns at 80 averages the **harmonic** mean, 32, not 50. A program that averages the speeds is wrong before any code runs.

**Chebyshev's sum inequality** extends rearrangement. If $a$ and $b$ are sorted the same way, then $n \sum a_i b_i \ge (\sum a_i)(\sum b_i)$. The sorted pairing is at least as large as every shifted pairing, so it is at least as large as their average. Opposite orders reverse the sign.

### What it costs

Sorting for rearrangement costs $O(n \log n)$. The split costs $O(\log k)$. Products of two values up to $10^6$ summed $2 \cdot 10^5$ times reach $2 \cdot 10^{17}$, inside 64 bits. With values up to $10^9$ a sum can reach $2 \cdot 10^{23}$ and needs `__int128`.

### How to recognise which one

| You see | Try |
|---|---|
| fixed sum, largest product | AM–GM, or smoothing |
| two costs, one rising and one falling in $B$ | AM–GM to balance |
| a sum of products against sums of squares | Cauchy–Schwarz |
| "assign these to those" with a product cost | rearrangement |
| symmetric expression, unknown best | test all-equal and all-on-one-side |

The last row is a habit, not a proof. It tells you which direction to prove.

### Worked example: who is served first?

Three customers need 3, 1 and 2 minutes. In which order do they wait the least in total, if each waits until they are finished?

If the times in the chosen order are $t_1, t_2, t_3$, then the first counts for all three, the second for two, the last for one: $3 t_1 + 2 t_2 + 1 t_3$. This is a sum of products with the fixed numbers $3, 2, 1$. The rearrangement inequality says: it is smallest if the times run in the **opposite** direction. So $1, 2, 3$, with $3 + 4 + 3 = 10$. The reverse order gives $9 + 4 + 1 = 14$.

This is the proof of the rule "shortest job first", without any exchange argument. Whenever a cost has the form "position times value", you may use it directly.

### Worked example: when equality cannot be reached

For $x > 0$ is $x + 10/x \ge 2\sqrt{10} \approx 6.32$. If $x$ must be a whole number, the bound is never reached, because $\sqrt{10}$ is not whole. Test the two neighbours: $x = 3$ gives $6.33$, $x = 4$ gives $6.5$. So 3.

That is allowed because the function first falls and then rises. In general, inequalities give a **bound** and the place of equality. For a program you must also ask whether this place is permitted. If not, look at the permitted places nearest to it, and give a reason why no others can be better.

### Worked example: a bound that ends a search

The sum of the squares of 4 numbers is 100. How large can their sum be? By Cauchy–Schwarz: $(\sum a_i)^2 \le 4 \cdot 100$, so at most 20, with equality for $5, 5, 5, 5$.

In a search with "sum of squares" and "sum" as two conditions, this ends hopeless branches early. If the remaining 4 numbers still have to reach a sum of 21 with squares of 100, stop.

### Where the picture breaks

Equality conditions matter. AM–GM reaches its bound only when all numbers can be equal. Under whole-number or capacity limits the bound may not be reached, and you must round with an argument. Also, AM–GM needs **non-negative** numbers: $(-4) \cdot (-4) = 16$ while the average is $-4$.

### Mistakes and misconceptions

> [!watch] Sorting both lists the same way for a minimum
> For `1 2 3` and `4 5 6`, small with small gives `4 + 10 + 18 = 32`, the **largest** total. The smallest is `6 + 10 + 12 = 28`, small with large. Turn one of the lists round.

> [!watch] Rounding the average for every part
> $s = 10$, $k = 3$ with parts 3, 3, 3 loses a unit. The best is 4, 3, 3 with product 36.

> [!watch] Comparing values after taking the remainder
> Modulo 7, the product 8 becomes 1 and the product 5 stays 5. By remainders 5 looks larger. Decide first, by the rule or with exact numbers, which split is best. Compute the remainder only of the winner.

> [!watch] AM–GM with negative numbers
> Three numbers with the sum 3 have, if none is negative, a product of at most 1. But -10, -10 and 23 have the same sum and the product 2300. The statement needs numbers that are at least 0. Look at the limits of the input first.

> [!watch] Not asking whether equality is possible
> Split 7 into two whole numbers: AM–GM gives the bound 12.25. As an answer that is wrong, because equality needs 3.5 twice. The best whole split is `3 · 4 = 12`. After each bound, look for a case that reaches it.

> [!watch] Overflow in the sum of products
> One product of two numbers near 10^9 is 10^18, and it fits. From the tenth on, the sum passes 9.2 · 10^18 and turns negative. For long lists use `__int128`, or the remainder if the task asks for it.

> [!watch] Sorting although some pairs are forbidden
> The sorted pairing gives the best sum, but the second person must not work on the second task. The theorem speaks only about free choice. With forbidden pairs, try the exchanges that are left, or solve it as a matching.

### Check yourself

**1. Compute.** Smallest value of $x + 16/x$ for $x > 0$?

<details class="answer">
<summary>Balance the terms</summary>

8, at $x = 4$.

</details>

**2. Pair.** Minimise the dot product of `1 2 3` with a permutation of `4 5 6`.

<details class="answer">
<summary>Opposite order</summary>

$1\cdot6 + 2\cdot5 + 3\cdot4 = 28$.

</details>

**3. Split.** Best product for $s = 8$, $k = 3$?

<details class="answer">
<summary>Differ by at most one</summary>

3, 3, 2, product 18.

</details>

**4. Bound.** $a^2 + b^2 + c^2$ with $a + b + c = 12$?

<details class="answer">
<summary>Cauchy–Schwarz with ones</summary>

At least $144/3 = 48$, at 4, 4, 4.

</details>

**5. True or false.** $a^2+b^2+c^2 \ge ab+bc+ca$ for all reals.

<details class="answer">
<summary>Three squares</summary>

True. The difference is half of $(a-b)^2 + (b-c)^2 + (c-a)^2$.

</details>

**6. Explain.** Why does smoothing terminate?

<details class="answer">
<summary>Count the numbers equal to A</summary>

Each step raises that count by at least one, and it is at most $k$.

</details>

**7. What changes if** $k$ is also free?

<details class="answer">
<summary>Compare part sizes</summary>

Parts of 3 win, with a 2 or a pair of 2s for the remainder, since $3 \cdot 3 > 2 \cdot 2 \cdot 2$ for the same sum 6.

</details>

### Change one thing

Minimise the **largest** $a_i + b_{\sigma(i)}$ instead of a sum of products. Sorting in opposite order again wins, and the proof is again one swap: show that swapping a misordered pair never raises the maximum. Try writing that line yourself. Zeitz develops these inequalities from [[book:ZTZ:190|ZTZ p. 174]], and Engel from [[book:ENG:175|ENG p. 161]]. The swap argument becomes a whole method in [[MTH-04.07]].
