---
id: PRB-03.03
title: "Failure probability"
level: L6
hard: true
prereqs: [PRB-03.02]
cues: ["probability of a wrong answer", "repeat to reduce error", "union bound", "check a matrix product quickly", "random contraction", "one-sided error"]
---

> [!story] The accountant with no time
> Someone hands you three $500 \times 500$ tables, $A$, $B$ and $C$, and says $C$ is the product $AB$. Multiplying them out takes $500^3 = 125$ million steps. You may have a thousand such claims. That is too slow.
>
> You could check a few random cells. If one cell is wrong out of 250,000, a random cell finds it with chance 0.0004 %. You need a test that catches even a single wrong cell, often.

There is such a test. It costs about $3n^2$ per try and catches any wrong product with chance at least one half. Then you need to know what "at least one half" means after many tries and many questions. This lesson is about that arithmetic.

### The picture: a customs check

> [!picture] One inspector, repeated independent looks
> A forged parcel slips past one inspector at least half the time. Send it past ten inspectors who do not talk to each other. To get through, it must fool every one of them.
>
> | At the border | In the program |
> |---|---|
> | an inspector | one independent random test |
> | the parcel is forged | the claimed answer is wrong |
> | an inspector rejects | the test returns "no", which is certain |
> | an inspector waves it through | the test returns "looks fine", which may be wrong |
> | ten inspectors | ten rounds with fresh random numbers |

**Where the picture breaks.** Ten real inspectors may share the same blind spot, such as a trick they were all taught. Then ten looks are no better than one. Repetition only multiplies the miss chances when the tries are **independent**: fresh random numbers each time.

> [!picture] A net with holes
> A second picture: a net with holes. A net with half-size holes catches a fish half the time. Three nets in a row, shaken separately, let it through only one time in eight.
>
> | With the nets | In the program |
> |---|---|
> | one net | one round |
> | the fish gets through | a false "looks fine" |
> | three nets | error $(1/2)^3$ |

**Where this picture breaks.** A net is judged by the size of its holes. A random test has no size: its error depends on the proof for that test.

### The idea in plain words

A test whose "no" is always right and whose "yes" is right more often than not can be made as reliable as you like. Run it again with new random numbers. Each round multiplies the chance of being fooled by at most the single-round chance. When many questions are asked, add up their chances.

### The test: multiply by a random vector

Instead of comparing $AB$ with $C$, pick a random vector $r$ of length $n$ and compare $A(Br)$ with $Cr$. Each side is two matrix-vector products at most, about $3n^2$ steps in total. If $AB = C$, the two sides are equal for every $r$. If $AB \ne C$, most choices of $r$ give different sides. This is **Freivalds' check**, described in [[book:CPH:242|CPH (p. 232)]].

#### A tiny example by hand

$A = \begin{pmatrix}1&2\\3&4\end{pmatrix}$ and $B = \begin{pmatrix}5&6\\7&8\end{pmatrix}$. The true product is $\begin{pmatrix}19&22\\43&50\end{pmatrix}$. The claim $C$ says the last cell is 51.

> [!pause] Predict
> Which of the four 0/1 vectors will notice the error?
>
> <details class="answer">
> <summary>Look at the second entry of r</summary>
>
> Only those with a 1 in the second place use the second column, where the wrong cell sits.
>
> </details>

{{trace: PRB-03/03.trace.md}}

Half of the vectors catch the error. Ten independent rounds leave about one chance in a thousand, and thirty leave less than one in a billion.

![Each independent round halves the fraction of wrong answers that survive.](img/03.svg)

### The precise version

Work modulo a prime $p$. Repeat $k$ times: draw $r$ with every entry uniform in $0 \ldots p-1$; if $A(Br) \ne Cr$, answer **no**. After $k$ passes, answer **yes**.

{{code: PRB-03/freivalds.hpp region=check}}

A **one-sided error** means only one of the two answers can be wrong. Here "no" is proof, because a concrete difference was found. "Yes" is a probably.

### Why it works

> [!why] A wrong row gives a non-trivial equation
> If $D = AB - C$ is not zero, some row of $D$ has a non-zero entry. The test passes only if $r$ solves that row's equation.

**What is being proved.** If $D \ne 0$ modulo $p$, then $P(Dr = 0) \le 1/p$.

**Steps.** Pick a row $i$ with $D_{ij} \ne 0$ for some $j$. $Dr = 0$ forces $\sum_k D_{ik} r_k = 0$. Draw every $r_k$ except $r_j$ first, and call that part of the sum $R$. We need $D_{ij} r_j = -R \pmod p$. Because $p$ is prime and $D_{ij} \ne 0$, there is exactly one such $r_j$. The chance is $1/p$. With $p = 2^{31} - 1$, one round errs with chance below $5 \cdot 10^{-10}$.

With entries only 0 and 1, the same argument gives at most $1/2$, since at most one of the two values of $r_j$ can work. That is what the trace shows.

**Why random vectors and not a fixed one.** Take $r = (1, 1)$, which only adds up each row. Let $C$ have a $+1$ in one cell and a $-1$ in the next cell of the same row. The row sums still match, so the fixed vector is fooled every time. A random vector is fooled only rarely.

**Check on the example.** $D = \begin{pmatrix}0&0\\0&-1\end{pmatrix}$, and $Dr = 0$ exactly when the second entry of $r$ is 0. That is the two "looks equal" rows.

### What it costs

One round: $3n^2$ multiplications, 750,000 for $n = 500$. A thousand claims cost 750 million per round, which is why one round with a big prime beats thirty rounds with 0/1 vectors.

### Adding up failures: the union bound

Suppose one solution makes $q$ random tests, and each fails with chance at most $\varepsilon$. The chance that **at least one** fails is at most $q \varepsilon$. No independence is needed. It is the plain fact that the area covered by overlapping shapes is at most the sum of their areas.

A judge may run your program on 100 test files, and you want all of them to pass. So the number to keep small is

$$(\text{error per test}) \times (\text{tests per file}) \times (\text{files}).$$

In words: every opportunity to fail counts. With $\varepsilon = 2^{-31}$, $q = 1000$ and 100 files, the total is about $5 \cdot 10^{-5}$.

**A useful target.** Aim for a total below about $10^{-6}$. That is rarer than most hardware mishaps, and it costs little, because the error shrinks by a factor per round while the cost only adds.

> [!pause] Recap
> One round errs with chance $\varepsilon$; $k$ independent rounds err with $\varepsilon^k$; $q$ questions add to $q\varepsilon^k$. For $\varepsilon = 1/2$ and $q = 1{,}000$, how many rounds bring the total below $10^{-6}$?
>
> <details class="answer">
> <summary>Solve 1000 · 2^-k ≤ 10^-6</summary>
>
> You need $2^k \ge 10^9$, so $k = 30$.
>
> </details>

### Example problem E1: the fragile network

> Towns are joined by cables, possibly several between a pair. Find the fewest cables whose removal splits the towns into two groups. $n \le 8$ in the original example.

This is the **global minimum cut**. Flow gives a deterministic answer. Karger's randomised method is much shorter: pick a random cable and merge its two towns into one, throwing away cables that now join a town to itself. Stop at two groups. The cables between them form a cut.

{{code: PRB-03/mincut.hpp region=contract}}

Picking cables in a shuffled order and merging with union-find does exactly this. A single run is often wrong. But it has a **guaranteed** chance of being right.

**Why.** Fix a smallest cut with $k$ cables. Every town touches at least $k$ cables, or that town alone would be a smaller cut. So with $s$ groups there are at least $ks/2$ cables, and a random one lies in the cut with chance at most $k / (ks/2) = 2/s$. The cut survives all merges with chance at least

$$\frac{n-2}{n} \cdot \frac{n-3}{n-1} \cdots \frac{1}{3} = \frac{2}{n(n-1)}.$$

In words: the fractions telescope, leaving two over $n(n-1)$. So run it $f \cdot n(n-1)/2$ times and keep the best. The chance of always missing is at most $(1 - 2/(n(n-1)))^{f n(n-1)/2} \le e^{-f}$, using $1 - x \le e^{-x}$.

{{code: PRB-03/mincut.hpp region=repeat}}

For $n = 8$ and $f = 30$, that is 840 short runs. The failure chance is below $e^{-30}$, about $10^{-13}$. A side result: since each smallest cut survives with chance $2/(n(n-1))$, there are at most $n(n-1)/2$ of them. The method is in [[book:KT:740|KT §13.2 (p. 714)]].

### Example problem E2: is there a majority here?

> A segment of an array has $m$ items. Does some value fill at least **half** of it?

Pick a random position in the segment, then count how often its value occurs in the segment, for example with sorted position lists and binary search. If such a value exists, a random position holds it with chance at least $1/2$. After $k$ tries, all miss with chance at most $2^{-k}$. A "yes" is certain, because the count was checked. A "no" is probable. With $k = 40$ and $200{,}000$ questions, the total failure is below $2 \cdot 10^{-7}$.

The pattern to notice: **random guess, deterministic check**. The check removes false alarms, and repetition handles misses.

### Example problem E3: how many rounds do you need?

> Each run of a test misses a wrong answer with chance at most $2/3$. How many runs bring the miss chance below $10^{-9}$?

Solve $(2/3)^k \le 10^{-9}$. Taking logarithms, $k \ge 9 \ln 10 / \ln 1.5 \approx 51.1$, so 52 runs. A weaker test costs more rounds, but only logarithmically more in the target.

### Waiting for everyone: another use of the bound

Take $n$ workers that each try to use one machine, each step, with chance $1/n$. A step succeeds for a given worker with chance about $1/(en)$. After $t$ steps that worker has missed with chance about $e^{-t/(en)}$. For all $n$ workers at once, multiply by $n$. So $t = 2en \ln n$ steps suffice for everyone with chance at least $1 - 1/n$. This is the first example of [[book:KT:734|KT §13.1 (p. 708)]]. The structure is always the same: bound one bad event, then add over all bad events.

### Where the picture breaks

The inspector picture works for one-sided error. If both answers can be wrong, a single "no" proves nothing. Then you take a **majority vote** of many runs, and you need the sharper bounds of [[PRB-03.09]].

### Mistakes and misconceptions

> [!watch] Using the same random numbers again
> If the first vector misses an error, it misses it the second time as well. Ten rounds with one vector are one round. The product of the chances holds only for **new** random numbers in each round.

> [!watch] A fixed vector of ones
> Suppose that one entry of the product is too large by 1 and the next in the same row too small by 1. With the vector of ones the errors cancel, and the wrong matrix passes every time. A random vector catches it in at least half of the rounds.

> [!watch] Forgetting the number of questions
> A per-question error of $10^{-4}$ fails on average 20 times in 200,000 questions. Multiply by $q$.

> [!watch] Taking "probably prime" for "prime"
> A test with one base says "yes" for 341 with the base 2, although `341 = 11 · 31`. Only its "no" is certain. Decide how often the test may be wrong, and compute the number of rounds from that.

> [!watch] Claiming small error from a small modulus
> Modulo 101, one round errs with chance about one in a hundred. The error bound is $1/p$.

> [!watch] Letting the input writer see your randomness
> If $r$ is derived from a fixed seed, someone can build $C$ that fools it. Seed from the clock.

> [!watch] Merging down to a single group
> The number of edges in the cut is read when **two** groups are left. If you merge once more, no edge is left between groups, and every run reports 0. Stop the loop at two.

### Check yourself

**1. Compute.** One round misses with chance $1/4$. What is the miss chance after 5 rounds?

<details class="answer">
<summary>Multiply</summary>

$4^{-5} = 1/1024$.

</details>

**2. True or false.** The union bound needs independent events.

<details class="answer">
<summary>Think of overlapping shapes</summary>

False. The chance that at least one of them happens is never above the sum of the chances, whether they depend on each other or not.

</details>

**3. Find the bug.** A Freivalds check computes `(A*B)*r`.

<details class="answer">
<summary>Count the work</summary>

It multiplies the matrices first, at $O(n^3)$. Compute $B r$, then $A$ times that.

</details>

**4. Explain.** Why does a smallest cut survive the first merge with chance at least $1 - 2/n$?

<details class="answer">
<summary>Degrees</summary>

There are at least $kn/2$ cables and only $k$ belong to the cut.

</details>

**5. Predict.** A network is a single ring of 5 towns. What is its smallest cut?

<details class="answer">
<summary>Cut a ring</summary>

Two cables. Every pair of cables splits it, giving 10 smallest cuts, which is $n(n-1)/2$.

</details>

**6. What changes if** a test can err in both directions?

<details class="answer">
<summary>Vote</summary>

Repeat the test and take the answer of the majority. A single "no" proves nothing now. The Chernoff bound shows that the error still falls exponentially.

</details>

**7. Compute.** 100 test files, 10,000 tests each, error $2^{-61}$ each. Is the total tiny?

<details class="answer">
<summary>Multiply</summary>

$10^6 \cdot 2^{-61} \approx 4 \cdot 10^{-13}$. Yes.

</details>

### Change one thing

Change the entries of $r$ from uniform modulo $p$ to the same single random value raised to powers, $r_k = x^k$. The test becomes "is this row polynomial zero at $x$?", with error at most $(n-1)/p$ instead of $1/p$, since a non-zero polynomial of degree $n-1$ has at most that many roots. You save random numbers and pay in error.
