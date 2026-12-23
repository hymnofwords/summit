---
id: ADH-13.03
title: "Randomised query strategies"
level: L8
hard: true
prereqs: [ADH-13.02]
cues: ["randomised query strategies", "random order", "shuffle before querying", "expected number of queries", "record breaking", "majority by comparisons", "random probe", "success probability"]
---

> [!story] Ten thousand sealed envelopes
> There are 10,000 envelopes, each holding a number up to a billion. You may ask only "is envelope i above y?". Find the largest number. Measuring one envelope costs about 30 questions. Measuring every envelope costs about 300,000. The limit is 12,000.

The natural plan keeps a record. For each envelope, ask one question: is it above the record? Only if so, spend 30 questions measuring it. That is cheap when the record rarely changes.

But suppose the numbers happen to increase along the row. Then every envelope is a new record, and you measure all of them: 310,000 questions. The judge could have arranged this because it knew your order.

The repair is a single line. Visit the envelopes in a **random** order. The data was fixed before your shuffle, so no arrangement can be hostile to it.

### The picture: tasting from a shuffled pile

> [!picture] A judge at a baking show
> A judge tastes cakes one by one and writes detailed notes only when a cake beats the best so far. If the bakers line cakes up from worst to best, the judge writes notes for every one. If the judge first shuffles the cakes, notes become rare.
>
> | At the show | In the problem |
> |---|---|
> | a cake | an envelope |
> | one bite | one question: above the record? |
> | writing full notes | measuring, about 30 questions |
> | shuffling the cakes | random query order |
> | the bakers' line-up | the hidden data, fixed in advance |

![Six values visited in the order 7, 12, 21, 40, 58, 33. Five are new records and need measuring.](img/03.svg)

**Where the picture breaks.** A judge can glance at all the cakes first. Your program sees nothing until it asks.

### The idea in plain words

Deterministic questions can be predicted, so a fixed secret can be chosen to punish them. A random order cannot be predicted. The cost then depends on your dice, not on the input, and you can work out its average.

### A tiny example by hand

Six values are 12, 40, 7, 33, 58 and 21. They are visited in the order 3, 1, 6, 2, 5, 4. Predict how many of the six get measured.

{{trace: ADH-13/record.trace.md}}

Five of the six were measured here, which is a poor draw. Over all 720 orders the average is about 19 questions, and the worst is 39. The last table is the point. Sorted data costs exactly 31 per item in index order. Shuffled, the average follows `n + 30 H(n)`, where `H(n) = 1 + 1/2 + ... + 1/n`.

> [!pause] The third envelope tested is the largest of the first three
> With what probability does this happen in a random order?
> <details class="answer">
> <summary>Symmetry among three</summary>
>
> One third. Each of the three is equally likely to be the largest of them.
>
> </details>

### The precise version

1. Shuffle the indices.
2. Keep `best = 0`, the largest measured value.
3. For each index `i` in order, ask "is `a_i > best`?".
4. If yes, binary search `a_i` in `(best, limit]`, and set `best` to it.
5. Report `best`.

{{code: ADH-13/record.hpp region=records}}

{{code: ADH-13/record.teach.cpp region=solve}}

The seed comes from the clock. A fixed seed can be read by someone who knows your code, and then the order is predictable again.

### Why it works

> [!why] One sentence
> The answer is always exact, and the k-th item visited is a new record with probability at most 1/k.

**Correctness.** `best` is always a value that exists, or 0. An item is skipped only when it is at most `best`. So at the end `best` is the maximum, whatever the order was. Randomness affects cost only. This kind of algorithm is called **Las Vegas**.

**Expected cost.** Look at the first `k` items of the random order. Each of them is equally likely to be the last. The `k`-th one needs measuring only if it beats the previous `k - 1`, so it is the strict maximum of the `k`. At most one item can be that, so the probability is at most `1/k`. By linearity of expectation, the expected number of measurements is at most `H(n) ≤ 1 + ln n`.

**Total.** `n` cheap questions plus at most `30 H(n)` expensive ones. For `n = 10^4`, `H(n)` is about 9.79, so the total is about 10,294, which agrees with the table.

Nothing here assumes distinct values. Ties only make records rarer. The method needs a **non-adaptive** judge. One that picks values after seeing your shuffle can still force 31 per item, the point of [[ADH-09.03]].

> [!pause] How large is H(10^6) roughly?
> <details class="answer">
> <summary>Natural log plus 0.58</summary>
>
> About 14.4. A million items cost about 430 extra questions.
>
> </details>

### The second picture: asking strangers for the common coat

> [!picture] A cloakroom with one popular colour
> More than half of the coats are the same colour, and you cannot see colours. You may ask whether two coats match. Grab a random coat and compare it with all the others.
>
> | In the cloakroom | In the problem |
> |---|---|
> | a coat | an item |
> | "do these match?" | one query |
> | grabbing a random coat | a random guess |
> | counting its matches | checking the guess |
> | more than half match | accept and stop |

**Where the picture breaks.** In a real cloakroom you would remember which coats failed. The simple method does not, and repeats may happen.

### Example problem E1: a majority item

> **Problem (interactive).** `n ≤ 10^5` items, more than half of one kind. `? i j` says `same` or `different`. Name one item of the majority kind.

A random guess is in the majority with probability above 1/2. Checking it costs `n - 1` questions. The number of guesses is then geometric with mean below 2, so the expected cost is below `2n`.

{{code: ADH-13/major.teach.cpp region=solve}}

The answer is checked before it is printed, so it is never wrong. Only the running time is random. A deterministic method also exists: the Boyer–Moore vote followed by a check, costing at most `2n` questions in the worst case. Prefer it when a limit is a hard worst case. The random version is shorter and its expected cost is about the same.

### Example problem E2: any good item

> **Problem.** At least a quarter of 1000 items are good. `? i` says whether item `i` is good. Find one.

A fixed order can be forced to make 751 questions, because the judge puts the good items last. A random probe succeeds with probability at least 1/4, whatever the arrangement.

{{trace: ADH-13/sample.trace.md}}

With 40 probes, the chance of total failure is about `10^-5`. With 100 probes it is below `10^-12`. State the failure chance when you use this, and cap the probes at a number that fits the limit.

### Example problem E3: how many probes for one million games?

> **Problem.** A judge runs 100 test files and each needs one success. Each probe succeeds with probability 1/2. You want every file to pass with probability at least 0.999.

One file fails after `k` probes with probability `2^-k`. By the union bound, 100 files fail somewhere with probability at most `100 · 2^-k`. Ask for this to be at most 0.001: `2^k ≥ 10^5`, so `k = 17`.

### What it costs

Record search: `O(n + 30 log n)` questions on average, `O(n)` time. A Las Vegas method always answers correctly and has a random cost. A **Monte Carlo** method has a fixed cost and a small chance of being wrong. In E2 with a cap it is Monte Carlo.

### How bad can one run be?

An average is comfortable. A limit is not an average. Return to the envelopes, with `n = 10^4` and a limit of 12,000. The cheap questions use 10,000, so 2,000 remain. Each record costs at most 30 more. The run fails only if there are more than 66 records.

The number of records is a sum of independent events with chances `1, 1/2, 1/3, …`. That makes its distribution easy to compute exactly, one `k` at a time. The mean is about 9.8. The chance of more than 20 records is about 0.0005. The chance of more than 66 is around `10^-38`. So the limit is safe, and you can say why.

Try the same sum with a limit of 10,300. Now only 10 records fit, and the plan fails in a large share of runs. A limit close to the mean means the intended method is something else.

Two habits follow. First, compare the limit with the mean **and** with a generous multiple of it. Second, if a judge runs many test files, multiply the single-run failure chance by the number of files.

### Randomness that only rearranges

You can also shuffle **labels**. A hidden permutation problem may be hard only for special arrangements, such as a sorted one. Choose a random relabelling `π`, run your method on the labels `π(i)`, and translate the answer back. To the method, the input now looks random. This costs no extra questions.

It works for the same reason as before: the secret was fixed before `π` was drawn. It does nothing for a problem whose cost is the same for every arrangement.

### Where the picture breaks

> [!picture] Limits of shuffling
> | The story suggests | What is true |
> |---|---|
> | shuffling defeats the judge | only a judge that fixed its data first |
> | an average is a guarantee | one unlucky run can use far more |
> | any random seed will do | a predictable seed can be attacked |

The expected value says nothing about one run. In the 720 orders, the worst cost 39 questions against an average of 19. For a hard limit, check the tail or keep a deterministic fallback.

### Mistakes and misconceptions

> [!watch] Keeping index order
> Sorted data makes every item a record. The table shows 310,000 questions where 10,293 were expected.

> [!watch] `rand() % n` with a fixed start
> The same order appears in every run. Somebody who knows your code can place the maximum so that every measurement is a new record, and you need `n` questions instead of about `ln n`. Use `mt19937` with a start from the clock.

> [!watch] Randomness against an adaptive judge
> The judge answers after your choice. Halving wins; guessing does not. See [[ADH-09.03]].

> [!watch] Leaving out the check at the end
> The coat you guessed is believed to be the majority. If you do not count it, a list with 51 of 100 equal coats gives a wrong guess in 49 of 100 runs. Count first; if it fails, draw again.

> [!watch] Taking the average for the largest cost
> On average 14.4 questions are needed for a million values, and you allow 15. Then nearly every second run breaks the limit. Leave room, for example three times the average, or compute how rarely a run gets that long.

> [!watch] Asking "is a greater than or equal to best"
> Ties then count as records and cost 30 questions each. With all values equal, this measures every item. Use strictly greater.

> [!watch] Drawing the same place twice
> 100 draws from 100 places reach only about 63 different ones. For the estimate that does not matter. But if the judge forbids repeated questions, the second one ends the program. Walk through a shuffled list instead.

### Check yourself

**1.** True or false: shuffling can change the reported maximum.

<details class="answer">
<summary>Look at correctness</summary>

False. It changes only how many questions are needed until the maximum is found.

</details>

**2.** Compute `H(4)` as a fraction.

<details class="answer">
<summary>Add four terms</summary>

`1 + 1/2 + 1/3 + 1/4 = 25/12`.

</details>

**3.** A method succeeds with probability 0.3 per try. What is the chance of 20 failures?

<details class="answer">
<summary>0.7 to the power 20</summary>

About 0.0008, because all 20 tries must fail: `0.7^20`.

</details>

**4.** Find the bug: `best = a_i` without measuring, after a yes reply.

<details class="answer">
<summary>Do you know a_i?</summary>

You know only that it is above `best`. You must binary search before storing it.

</details>

**5.** What changes if the values are all equal?

<details class="answer">
<summary>Count records</summary>

The first is measured, and the rest are skipped with one question each.

</details>

**6.** Which is this: a fixed 40 random probes that may report "none"?

<details class="answer">
<summary>Fixed cost, possible error</summary>

Monte Carlo: the number of probes is fixed, and the answer may be wrong.

</details>

**7.** Why does the analysis say "at most" `1/k` rather than equal?

<details class="answer">
<summary>Think of ties</summary>

With ties there may be no strict maximum among the first `k`, so the probability can be smaller.

</details>

### Variants and extensions

Change one thing: measuring costs only 1 question. Then shuffling saves nothing, because the expensive step vanished. Random order pays when some items are **costly** and most are **cheap to reject**. The same plan appears in the smallest enclosing circle and in random incremental linear programming.

### Quick recap

- Random order protects against data fixed in advance.
- The k-th item is a record with probability at most 1/k.
- Las Vegas is always right; Monte Carlo may be wrong.
- Keep a check, a seed from the clock and a margin.
