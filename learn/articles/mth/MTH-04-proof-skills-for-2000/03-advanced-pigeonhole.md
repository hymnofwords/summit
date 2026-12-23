---
id: MTH-04.03
title: "Advanced pigeonhole"
level: L6
hard: true
prereqs: [MTH-04.02]
cues: ["there must exist", "guaranteed to find two", "monotone subsequence", "Erdős–Szekeres", "multiple of n made of digits", "points in a square", "what are the boxes", "at least ceil N over k"]
---

> [!story] The number made of ones
> A display can show only one digit, repeated: `1`, `11`, `111`, and so on. A lock opens for a number divisible by 999,983. Does any display work, and how long would you wait to be sure that none does?
>
> Building the numbers is impossible after 19 digits, since they stop fitting in 64 bits. Waiting "for a while" is not a proof.

[[CMB-01.07]] taught the plain box rule with socks, and the multiple-of-$n$ stretch. The rule is one line. The skill at this level is choosing **what the pigeons are and what the boxes are**, when neither is written in the statement. That article promised harder boxes here: points in a square, long monotone runs, and pigeonhole used twice.

### The picture: two-part luggage tags

> [!picture] Socks become suitcases
> In the dark drawer each sock had one property, its colour. Now each suitcase carries a tag with **two** numbers. If no two suitcases can share a tag, and there are only 3 choices for the first number and 4 for the second, then at most 12 suitcases exist. A thirteenth forces one of the numbers to be larger.
>
> | At the baggage desk | In the proof |
> |---|---|
> | a suitcase | an element of the sequence |
> | first number on its tag | longest rising run ending there |
> | second number | longest falling run ending there |
> | no two tags alike | a fact you must prove |
> | more suitcases than tags | some number is bigger than promised |

**Where the picture breaks.** Real tags can be printed twice. Here uniqueness is a theorem about the numbers, and it fails when values repeat.

> [!picture] A clock that must strike again
> A second picture suits repeated remainders. A one-handed clock shows $n$ positions. Each tick the hand moves by a fixed rule that depends only on where it is. After $n + 1$ ticks some position has repeated, and from then on the same path repeats.
>
> | On the clock | In the program |
> |---|---|
> | hand position | remainder modulo $n$ |
> | the rule of one tick | $r \to (10r + d) \bmod n$ |
> | a repeated position | a cycle |

**Where this picture breaks.** The hand need not return to where it **started**. It may wander first and then loop.

### The idea in plain words

Decide what takes few values. That is your set of boxes. Then count the things that must fall into them. If there are more things than boxes, two share, and the sharing is what you wanted. If they cannot share, you have bounded how many things there can be.

### A tiny example by hand

Take `5 8 2 9 4 1 7`. For each position write the longest rising chain that ends there and the longest falling one.

> [!pause] Predict
> The value 9 is at position 3. What are its two numbers?
>
> <details class="answer">
> <summary>Look left of it</summary>
>
> Rising: `5 8 9`, so 3. Falling: nothing before it is larger, so 1.
>
> </details>

{{trace: MTH-04/03.trace.md}}

No two rows share both numbers. Look at why, on any pair.

![A grid of tag pairs: each value of the sequence occupies its own cell, so seven values cannot fit inside a two by three corner.](img/03.svg)

### The precise version

For a sequence of **distinct** values, let $L_i$ be the length of the longest increasing subsequence ending at position $i$, and $D_i$ the longest decreasing one. A subsequence keeps the order but may skip.

**Theorem (Erdős–Szekeres).** Any sequence of more than $(p-1)(q-1)$ distinct values has an increasing subsequence of length $p$ or a decreasing one of length $q$.

{{code: MTH-04/mono.hpp region=labels}}

The double loop is $O(n^2)$, enough to study the labels. Finding only the lengths can be done in $O(n \log n)$ with the method of longest increasing subsequences.

### Why it works

> [!why] The later of two positions always outgrows the earlier one in one label
> So no two labels can be equal, and distinct labels need room.

Take positions $i < j$. If $a_i < a_j$, extend the best rising chain ending at $i$ by $a_j$. So $L_j \ge L_i + 1$. If $a_i > a_j$, the same argument gives $D_j \ge D_i + 1$. Either way the pairs differ.

Now suppose every $L_i \le p - 1$ and every $D_i \le q - 1$. Then there are only $(p-1)(q-1)$ possible pairs. More positions than that would force two equal pairs, which we just ruled out.

A consequence worth remembering: with $n$ distinct values, the longest rising length times the longest falling length is at least $n$. So at least one of them is at least $\lceil\sqrt n\rceil$. The bound is tight: `3 2 1 6 5 4 9 8 7` has both equal to 3.

**The equal case.** For `3 3` both labels are (1, 1). Strictly rising and strictly falling both fail, and the theorem as stated says nothing. Allow "never decreasing" for one side and it works again.

> [!pause] Recap
> The boxes were not in the statement. We made them from two computed numbers. What property made them useful?
>
> <details class="answer">
> <summary>They are injective</summary>
>
> Different positions get different pairs, so few possible pairs means few positions.
>
> </details>

### Example problem E1: the repeated digit

> Given $n$ up to $10^6$ and a digit $d$, how many copies of $d$ make the smallest multiple of $n$? Print -1 if none does.

**First attempt.** Build the number and test it. It overflows after 18 or 19 digits, while the answer for 999,983 and digit 9 is 999,982 digits.

**Observation.** Only the remainder matters: appending a digit maps $r \to (10r + d) \bmod n$. There are $n$ remainders. If none of the first $n$ is zero, two of those $n$ are equal, and from the first one the sequence cycles through non-zero values for ever.

{{code: MTH-04/repeat.hpp region=repunit}}

So the loop to $n$ is a complete search, not a guess with a generous limit. For $n = 2$, $d = 1$ it returns -1, since every such number is odd. For 17 and digit 1 the answer is 16.

### Example problem E2: five points in a square

> Five points lie in a square of side 2. Show that two are at most $\sqrt2$ apart.

Cut the square into four unit squares. Five points, four squares, so two share one. Two points in a unit square are at most its diagonal $\sqrt2$ apart. The boxes are regions, chosen so that **sharing a box means being close**. Design them backwards from the conclusion.

The same move with lattice points: among any five points with whole coordinates, two have a midpoint with whole coordinates. The boxes are the four parity pairs (even or odd, twice).

### Example problem E3: pigeonhole twice

> Six people meet. Any two are friends or strangers. Show there are three mutual friends or three mutual strangers.

Pick person P. Five others fall into two boxes, friend or stranger, so one box has at least three. Say three friends, A, B and C. Now look at the three pairs among them. If any pair are friends, that pair and P are three mutual friends. If none are, A, B and C are three mutual strangers. The first use of the rule shrank the problem, and the second finished it. This is the start of Ramsey theory.

### Worked example: fractions that come close

> Show that some whole $q$ from 1 to $N$ makes $q\sqrt2$ lie within $1/N$ of a whole number.

Here the pigeons are the $N + 1$ numbers $0, \sqrt2, 2\sqrt2, \ldots, N\sqrt2$. Only the part after the decimal point matters. Cut the range from 0 to 1 into $N$ equal slices: those are the boxes. Two of the numbers land in one slice, say $i\sqrt2$ and $j\sqrt2$ with $i < j$. Their difference $(j - i)\sqrt2$ is then within $1/N$ of a whole number, so $q = j - i$ works.

For $N = 10$ the first good value is $q = 5$, since $5\sqrt2 \approx 7.07$. This is **Dirichlet's approximation argument**, the origin of the box principle's other name.

Notice the move: nothing is equal here, yet two things are **close**. Choose boxes that are narrow regions, and sharing one means a small difference. The same idea finds two subset sums that nearly agree, or two points that nearly coincide.

### Averaging: the same rule for amounts

If numbers add to $S$ and there are $k$ of them, one is at least $S / k$ and one is at most $S / k$. With whole objects, $N$ items in $k$ boxes force a box with at least $\lceil N/k \rceil$. For "how many draws to be **sure** of $k$ of one kind", count the worst case: take $\min(c_i, k-1)$ from every colour $i$, then one more.

### What it costs

Pigeonhole arguments are free. Their algorithms cost the number of boxes: $O(n)$ time for remainders, with $O(1)$ memory if you only need the length. Remainders stay below $n \le 10^6$, so $10r + d$ fits in 32 bits, but `long long` costs nothing.

### Where the picture breaks

The box rule proves existence. It does not say **which** box, and it does not find the pair by itself. When boxes are astronomically many, such as subset sums modulo $2^{40}$, a collision exists yet may be slow to find. [[PRB-03.04]] shows that random guessing finds one near the square root of the number of boxes.

It also gives no help when the count of things is **not** larger than the count of boxes. Then there may be a collision or not.

### Mistakes and misconceptions

> [!watch] Building the large number itself
> `11…1` with 20 ones no longer fits into a signed 64-bit number. From there on the remainders are nonsense, and the loop may never find 0. You need only the remainder: `r = (r * 10 + 1) % n`.

> [!watch] A random loop limit
> Stopping the search at 1,000 steps returns -1 for 999,983 with digit 9, where the answer is 999,982.

> [!watch] One object too few
> Whole-number points fall into four parity boxes. The points (0,0), (0,1), (1,0), (1,1) lie one in each, and no midpoint has whole coordinates. Only with **five** points must two share a box. With `b` boxes you need `b + 1` things.

> [!watch] Using the theorem with equal values
> `3 3` has no strictly rising or falling pair, although $2 > 1 \cdot 1$.

> [!watch] Looking for a block instead of a subsequence
> The theorem promises monotone members **somewhere** in the sequence, not side by side. In `1 5 2 6 3 7` no three neighbours rise, but `1 2 3 7` does. If the task speaks of a contiguous part, this theorem does not help.

> [!watch] Boxes that do not imply the goal
> Splitting a square into two triangles of side 2 leaves points in one box as far as $2\sqrt2$ apart.

> [!watch] Believing that the ring begins at the first value
> The remainders of 1, 11, 111, … modulo 6 are 1, 5, 3, 1, 5, 3: here the ring contains the start. Modulo 12 they are 1, 11, 3, 7, 11, 3, 7: the 1 never returns. Certain is only that **some** value repeats. Ask whether 0 appears, not whether the start comes back.

### Check yourself

**1. Compute.** How long a distinct sequence forces a rising 4 or a falling 3?

<details class="answer">
<summary>One more than the grid</summary>

$(4-1)(3-1) + 1 = 7$.

</details>

**2. Draws.** A bag holds 5 red, 2 blue and 9 green balls. How many draws guarantee 4 of one colour?

<details class="answer">
<summary>Worst case first</summary>

$\min(5,3) + \min(2,3) + \min(9,3) + 1 = 3 + 2 + 3 + 1 = 9$.

</details>

**3. True or false.** Among any 11 whole numbers, two differ by a multiple of 10.

<details class="answer">
<summary>Ten remainders</summary>

True. There are only 10 possible remainders, so two of the 11 numbers share one.

</details>

**4. Explain.** Why is -1 certain after $n$ steps without a zero?

<details class="answer">
<summary>A repeat among non-zero values</summary>

$n$ values from the $n-1$ non-zero remainders must repeat, and the rule then repeats the same stretch for ever.

</details>

**5. Predict.** The labels of `1 2 3`?

<details class="answer">
<summary>Rising chain grows</summary>

(1,1), (2,1), (3,1). Each number extends the rising chain, and no falling chain gets longer than 1.

</details>

**6. Find the boxes.** Show that of $n + 1$ numbers from $1 \ldots 2n$, one divides another.

<details class="answer">
<summary>Strip the factors of two</summary>

Box each number by its odd part. There are $n$ odd parts, and two numbers with the same odd part differ by a power of two.

</details>

**7. What changes if** you need $d$ copies followed by zeros, rather than copies only?

<details class="answer">
<summary>Subtract two run lengths</summary>

Two runs with equal remainders differ by digits $d$ followed by zeros. So such a multiple always exists, within $n + 1$ runs.

</details>

### Change one thing

Ask for a non-empty **subset** of $n$ numbers whose sum is divisible by $n$. The $n$ prefix sums give a stretch at once, which is a subset. But ask for two different subsets of 100 numbers below $10^{25}$ with equal sums: there are $2^{100}$ subsets and fewer than $10^{28}$ sums, so they exist, and no quick way to find them is known from this argument alone.

Engel's chapter on the box principle is [[book:ENG:73|ENG ch.4, from p. 59]]. Zeitz's section on the same tactic starts at [[book:ZTZ:96|ZTZ p. 80]]. Next, colour the board to see what cannot fit, in [[MTH-04.04]].
