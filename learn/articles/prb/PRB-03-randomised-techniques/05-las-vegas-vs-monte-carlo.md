---
id: PRB-03.05
title: "Las Vegas vs Monte Carlo"
level: L6
hard: true
prereqs: [PRB-03.04]
cues: ["Las Vegas algorithm", "Monte Carlo algorithm", "retry until it works", "generate and test", "rejection sampling", "Fermat test", "expected number of attempts"]
---

> [!story] Two contractors
> Contractor A promises the job will be right. The visit might take an hour or a day. Contractor B promises to leave at five o'clock sharp. The job is almost always right.
>
> Which you hire depends on what you can check. If you can inspect the finished wall yourself, A's promise comes free, because B plus your inspection is A. If you cannot inspect it, you need B to be wrong very rarely.

These two contracts have names. This lesson tells them apart, turns one into the other, and shows the two shapes that solutions take.

### The picture: a lock and a bunch of keys

> [!picture] Try keys until the door opens
> You have many keys, a good share of which open the door. You pick one at random and try it. The door tells you the truth every time. You will get in, and how long it takes is luck.
>
> | At the door | In a Las Vegas method |
> |---|---|
> | picking a random key | a random attempt |
> | the lock | a checker that is always right |
> | the door opening | a verified answer |
> | the number of tries | the running time, a random number |

**Where the picture breaks.** A real bunch has few keys, so trying at random without replacement guarantees success. A random attempt in a program usually repeats choices, and has no limit on the number of tries.

> [!picture] A taste test
> A second picture is a taste test. You sip one spoon from a large pot and say whether it needs salt.
>
> | At the stove | In a Monte Carlo method |
> |---|---|
> | one spoon | a random sample |
> | your verdict | the answer |
> | the pot may be uneven | a small chance of being wrong |
> | one minute, always | a fixed running time |

**Where this picture breaks.** A cook can stir the pot to even it out. A program cannot make its input more uniform. It can only choose the spoon at random.

### The idea in plain words

A **Las Vegas** algorithm is always right, and its running time is random. A **Monte Carlo** algorithm has a fixed running time, and its answer may be wrong. The names are a joke about casinos: one of them risks your time, the other your answer.

| | Answer | Time |
|---|---|---|
| Las Vegas | always correct | random |
| Monte Carlo | correct with high probability | bounded |

Quickselect in [[PRB-03.02]] is Las Vegas. Freivalds' check in [[PRB-03.03]] is Monte Carlo. The hashing of [[PRB-03.01]] is Monte Carlo: it never verifies the match it reports.

![Las Vegas runs have different lengths and always succeed; Monte Carlo runs have equal length and are sometimes wrong.](img/05.svg)

### A tiny example by hand: half the roads

A ring of five towns has five roads. Paint each town red or blue so that at least half the roads, three or more, join different colours.

> [!pause] Predict
> If each town is painted by a coin flip, how many roads join two colours on average?
>
> <details class="answer">
> <summary>Two and a half</summary>
>
> Each road differs with chance one half, and there are five roads.
>
> </details>

{{trace: PRB-03/05.trace.md}}

The first table counts every one of the $2^5$ colourings. Only 10 are good, so one random painting succeeds with chance $10/32$. The Las Vegas method is: paint at random, count, repeat if fewer than three. It needs 3.2 paintings on average and never returns a bad one.

### The precise version

For any graph with $m$ edges, colour each vertex 0 or 1 at random. Each edge joins different colours with chance $1/2$. By linearity, the expected number of such edges is $m/2$. Some colouring must therefore reach at least $m/2$.

{{code: PRB-03/lasvegas.hpp region=cut}}

The loop returns only after counting. So a returned colouring is always valid. That is the Las Vegas contract.

### Why it works

> [!why] An average forces some success, and a little success often
> The average is $m/2$, so values at or above it exist and are not too rare.

**What is being proved.** The success chance per attempt is at least $1/(m + 1)$, so the expected number of attempts is at most $m + 1$.

**Steps.** Let $X$ be the number of good edges, a whole number from 0 to $m$. Let $p = P(X \ge m/2)$. When $X$ fails, $X \le \lceil m/2 \rceil - 1 \le (m-1)/2$. Then

$$\frac{m}{2} = E[X] \le (1-p)\frac{m-1}{2} + p\,m.$$

In words: split the average by success or failure and use the largest value each can have. Rearranging gives $p \ge 1/(m+1)$. The number of attempts is geometric with chance $p$, so its mean is $1/p \le m + 1$.

**Check on the ring.** $m = 5$ promises $p \ge 1/6$. The true value is $10/32$, better than promised.

[[book:KT:751|KT §13.4 (p. 725)]] uses the same two steps to find an assignment that satisfies seven eighths of a 3-SAT formula's clauses, in expected $8k$ tries for $k$ clauses.

### Turning one into the other

**Monte Carlo into Las Vegas.** If you can check the answer exactly, repeat until the check passes. The result is always right. If one attempt succeeds with chance $p$, you expect $1/p$ attempts.

**Las Vegas into Monte Carlo.** Give the method a time budget of $k$ times its expected time, and output anything if it runs out. By Markov's inequality, [[PRB-02.06]], it exceeds the budget with chance at most $1/k$. Now the time is fixed and the error chance is at most $1/k$.

The first direction needs a checker. The second needs only a clock.

> [!pause] Recap
> Las Vegas plus a clock is Monte Carlo. Monte Carlo plus a checker is Las Vegas. Which conversion applies to Freivalds' check?
>
> <details class="answer">
> <summary>Neither directly</summary>
>
> Checking a claimed product exactly costs $O(n^3)$, which defeats the point.
>
> </details>

### Example problem E1: a fair die from a coin

> A judge gives you `bit()`, which returns 0 or 1 with equal chance. Return a uniform whole number in $[0, m)$.

**First attempt.** Read three bits as a number from 0 to 7 and take it modulo 6. The values 0 and 1 then arise from two bit strings each, while 2 to 5 arise from one. Not uniform.

**Observation.** Read enough bits to cover $m$, and throw away values that are too large. Start again when that happens.

{{code: PRB-03/lasvegas.hpp region=uniform}}

The second table of the trace lists the eight strings for $m = 6$. Six give a die face and two restart. Each face has one string, so each face is equally likely.

**Why it is uniform.** In one round each value below $m$ has exactly one string, so all have chance $2^{-\ell}$ for $\ell$ bits. Rounds are independent. The chance of ending at value $v$ is $2^{-\ell}$ times the sum of the chances of reaching each round, which is the same for every $v$.

**Cost.** A round succeeds with chance $m / 2^\ell > 1/2$, so fewer than 2 rounds are expected. It is Las Vegas: always uniform, sometimes slow. No program that stops after a fixed number of bits can be exactly uniform unless $m$ is a power of two. Forcing a bound gives a small error instead, the Monte Carlo choice. This is Algorithm RN of [[book:SHP:303|SHP §9.2 (p. 285)]].

### Example problem E2: is it prime?

> Decide whether a number $n$ is prime, when trial division is too slow.

Fermat's little theorem says that for a prime $n$ and $1 \le a < n$, $a^{n-1} \equiv 1 \pmod n$. Pick random $a$. If the result is not 1, then $n$ is **certainly** composite. If it is 1, $n$ is probably prime. So this is a one-sided Monte Carlo test.

Probably is not enough for every composite. For $n = 561 = 3 \cdot 11 \cdot 17$, all 320 bases that share no factor with 561 give 1. Among all 560 bases, the only ones that expose it share a factor, for example $3^{560} \bmod 561 = 375$. Such numbers are called **Carmichael numbers**. Skiena describes this test in [[book:ADM:205|ADM §6.8 (p. 190)]]. The stronger Miller-Rabin test fixes it, and contest code uses that one. It has no liars that fool every base.

The lesson for design: before trusting repetition, prove that **each** bad input has a decent share of revealing choices. Repetition cannot rescue a test whose share is zero.

### Example problem E3: generate and test

> Find a $k$-bit prime.

Draw random odd $k$-bit numbers until one passes a primality test. Primes of that size have density about $2/\ln(2^k)$ among odd numbers, so about $0.35 k$ draws are expected: roughly 11 for 32-bit primes. The outer loop is Las Vegas in form, but its test is Monte Carlo, so the whole program inherits the test's small error.

The general rule, [[book:SHP:305|SHP §9.3 (p. 287)]]: if each attempt succeeds with chance $p$ and costs $T$, you expect $1/p$ attempts and time $T/p$. The output is distributed like one attempt, given that it succeeded.

### Example problem E4: a random number together with its factors

You want a random number `x` from 1 to `m`, each equally likely, **and** its prime factors. For testing a program with numbers near `10¹⁸`, drawing first and factorising afterwards is slow. Generate and test does better:

1. Start with `m`. Draw a number from 1 to the last one, again and again, until you get 1.
2. Keep only the primes among the drawn numbers, with repeats. Multiply them: that is `x`. (No primes: `x = 1`.)
3. If `x > m`, start again. Otherwise accept `x` with probability `x/m`, else start again.

**Why it is fair.** In the falling list, the number `j` occurs `e` times with probability `(1/j)^e · (1 − 1/j)`, independent of all others. So step 2 gives `x = ∏ p^e` with probability `G/x`, where `G` is the product of `1 − 1/p` over all primes up to `m`. Step 3 multiplies this by `x/m`. What remains is `G/m`, the same for each `x`.

**How long it takes.** A round draws about `ln m` numbers and tests each for primality. A round succeeds with probability `G ≈ 0.56/ln m`. For `m = 10¹⁸` that is about 74 rounds with 42 draws each: 3,100 prime tests, a small part of a second. The method is described in [[book:SHP:316|Shoup, PDF pages 316–320]].

### Which should you write?

| Situation | Choose |
|---|---|
| Answer is cheap to verify | Las Vegas: retry until verified |
| Verification costs more than the answer | Monte Carlo with a tiny error |
| The judge compares exact outputs | error small enough for every test |
| Time limit is tight and tries vary | cap the tries, output a best guess |

In a contest, the judge never sees your randomness. A wrong answer from bad luck counts as wrong. So "high probability" should mean one in a million or less across all tests.

A program may belong to both classes at once. Stop a Las Vegas search after a fixed time and return the best result so far, and you have a Monte Carlo program with a known chance of failure.

### Where the picture breaks

The lock picture assumes the lock is honest. A Las Vegas loop whose checker has a bug loops forever or returns wrong answers. The checker must be exact, simple and tested by itself.

### Mistakes and misconceptions

> [!watch] Returning a guess without checking it
> The method draws a value and returns it as the majority. In a list with 60 percent equal values, four of ten runs are wrong. Count how often the value occurs before you return it. Only this check makes the answer certain.

> [!watch] Looping although there is no solution
> "Draw until a value with more than half of the votes is found": for `1 2 3 4` there is none, and the loop never ends. Prove first that a solution exists, or stop after a fixed number of tries and report "none".

> [!watch] Making a range with `%`
> A generator with the values 0 to 7 and `% 6`: 0 and 1 arise from two values each, 2 to 5 from one. So 0 comes twice as often as 5. With 64 bits the difference is tiny, with small generators it is not. Use `uniform_int_distribution`.

> [!watch] Calling a hash comparison certain
> Equal hashes mean "very probably equal": this is Monte Carlo, with a small chance of error. If you compare the two texts themselves at each match, the answer is always right, and only the time depends on chance: Las Vegas.

> [!watch] Trusting one Fermat round
> `561 = 3 · 11 · 17` is not prime, but `a^560 = 1` for every `a` that shares no factor with it. More rounds do not help against such numbers. Use Miller–Rabin, which also tests the square roots of 1.

> [!watch] Taking an expected time for a limit
> Two tries on average, and your loop stops after two. But each try fails with the chance 1/2, so a quarter of all runs ends without a result. Let the loop run on; more than 40 tries practically never happen.

> [!watch] Repeating until the first "no" when both answers may be wrong
> The test errs with 10 percent in both directions. For a true "yes", 20 repeats without a "no" have only the chance `0.9^20`, about 12 percent. You nearly always say "no". Take the **majority** of the answers.

### Check yourself

**1. Classify.** A program shuffles its input and then runs a correct sorting algorithm.

<details class="answer">
<summary>Las Vegas</summary>

The answer is always sorted; only time varies with the shuffle.

</details>

**2. Compute.** An attempt succeeds with chance $1/8$. How many attempts are expected?

<details class="answer">
<summary>Take the reciprocal</summary>

8 on average: the expected number is `1 / (1/8)`.

</details>

**3. True or false.** A Las Vegas algorithm with expected time $T$ exceeds $10T$ with chance at most $1/10$.

<details class="answer">
<summary>Markov</summary>

True by Markov's inequality, since a running time is never negative.

</details>

**4. Explain.** Why is rejection sampling uniform?

<details class="answer">
<summary>Count strings</summary>

Each accepted value has the same number of bit strings, and rejected rounds restart independently.

</details>

**5. What changes if** you use `y % m` after one round?

<details class="answer">
<summary>Small values get extra strings</summary>

For $m = 6$ with three bits, 0 and 1 have two strings each, others one.

</details>

**6. Find the bug.** A loop keeps the best of 100 random colourings and reports it as at least $m/2$.

<details class="answer">
<summary>Verify the claim</summary>

100 tries make success likely, not certain. Check the best count against $m/2$ before claiming it.

</details>

**7. Predict.** A test says "composite" for 10. Can it be wrong?

<details class="answer">
<summary>One-sided</summary>

No. For a prime `n`, Fermat's theorem gives `a^(n−1) = 1` for every such base. A base with another result proves that `n` is not prime. Only "probably prime" can be wrong.

</details>

### Change one thing

Demand a colouring with **more** than half the edges, $m/2 + 1$ or better. The average argument no longer promises that one exists. A triangle-free graph may have far better cuts, but the complete graph on 4 vertices has $m = 6$ and its best cut is 4, which is exactly $m/2 + 1$. On a complete graph of 100 vertices the best cut is 2,500 against $m = 4{,}950$, barely above half. The loop must then be capped.
