---
id: PRB-01.04
title: "The law of total probability"
level: L4
hard: false
prereqs: [PRB-01.03]
cues: ["split into cases", "total probability", "Bayes rule", "which machine", "posterior", "overall defect rate", "condition on the first step"]
---

> [!story] Two machines, one bin
> A factory has two machines. A makes 60 percent of the parts and 1 in 100 of its parts is faulty. B makes the rest and 3 in 100 are faulty. All parts drop into one bin. You take one out. How likely is it to be faulty? And if it is, which machine should you blame?
>
> The first question splits by machine and adds. The second turns the split around.

Most probability calculations do not come in one piece. You split the world into cases that cannot overlap and cover everything, solve each case, and combine the answers with the weights of the cases.

### The picture: water through pipes

> [!picture] A tank feeding pipes
> Water flows from one tank into several pipes. Each pipe takes a fixed share and has its own leak rate. The total leak is the sum of share times rate. Finding a puddle, you ask which pipe it came from: each pipe's part of the total leak.
>
> | With the pipes | In probability |
> |---|---|
> | the share a pipe takes | `P(case)` |
> | its leak rate | `P(event given case)` |
> | share times rate | `P(case and event)` |
> | sum over pipes | `P(event)` |
> | one pipe's part of the leak | `P(case given event)` |

![A flow of 10000 items: 6000 to machine A with 60 defective and 4000 to machine B with 120 defective. Of 180 defective items two thirds come from B.](img/split.svg)

### The idea in plain words

**Split, weigh, add.** `P(E) = P(C1) P(E given C1) + P(C2) P(E given C2) + ...`, where the cases `C1, C2, ...` are disjoint and cover everything.

**Reverse by dividing.** The chance of case `i` after seeing `E` is its term divided by the whole sum. That is **Bayes' rule**.

### A tiny example by hand

> [!pause] Before the table: predict
> B makes fewer parts than A. Is a faulty part more likely from A or from B?

{{trace: PRB-01/factory.trace.md}}

Of 180 faulty parts, 120 come from B. So `P(faulty) = 180/10000 = 9/500`, and `P(B given faulty) = 2/3`. B makes fewer parts but most of the faults.

### The precise version

**Law of total probability.** If `C1..Ck` are disjoint and together cover the space, then `P(E) = sum of P(Ci) x P(E given Ci)`.

**Bayes' rule.** `P(Cj given E) = P(Cj) x P(E given Cj) / P(E)`, when `P(E) > 0`.

With shares `w_i` and fault percentages `d_i`, work in whole numbers: the branch weight is `w_i x d_i`, in hundredths of a share.

{{code: PRB-01/factory.teach.cpp region=solve}}

### Why it works

**In one breath.** The event is cut into disjoint pieces, one per case, and weights of disjoint pieces add.

**Proof.** `E` is the union of the sets `E and Ci`. These are disjoint because the cases are. So `P(E) = sum of P(E and Ci)`. The product rule turns each term into `P(Ci) x P(E given Ci)`. Bayes' rule is the definition `P(Cj given E) = P(Cj and E) / P(E)` with the same substitution.

**Why the cases must cover.** Leave one out and its share of `E` is missing. Let two overlap and the shared part is counted twice.

**Check on the tiny example.** `0.6 x 0.01 + 0.4 x 0.03 = 0.006 + 0.012 = 0.018`. ✓

**Simpson's paradox.** Clinic A cures 9 of 10 easy cases and 30 of 90 hard ones. Clinic B cures 72 of 90 easy and 2 of 10 hard. A is better for easy cases (90 against 80 percent) and for hard ones (33 against 20). Overall A cures 39 of 100 and B cures 74. The totals use different case weights: A mostly takes hard cases. Compare within cases, or with the same weights.

### What it costs

One pass over the cases. With `k` machines it is `O(k)`, and whole numbers keep the fractions exact while `sum of w_i x d_i` stays within 64 bits.

### Example problem E1: blame the machine

> **Problem.** Machine `i` makes a share `w_i` of the parts, with `d_i` percent faulty. Print the chance that a random part is faulty, and the chance that a faulty part came from machine `j`, or `-1` if no part can be faulty.
>
> Limits: `1 ≤ k ≤ 10^5`, `1 ≤ w_i ≤ 1000`, `0 ≤ d_i ≤ 100`.
>
> Example: the two machines above, `j = 2`, print `9/500 2/3`.

**Plan.** Add the branch weights; divide.

**Testing.** The program was compared with a brute force that writes out every part one by one and counts.

**Contest version.**

{{code: PRB-01/factory.contest.cpp region=snippet}}

**Conditioning on the first step.** The same law solves processes. In the game "flip until heads, players alternate", let `p` be the first player's chance. Split on the first flip: heads wins at once; tails hands the first move to the other player. So `p = 1/2 x 1 + 1/2 x (1 - p)`, giving `p = 2/3`.

### Worked example: a second test

One person in 1,000 has a rare illness. A test finds 99 percent of the ill, but also reports 5 percent of the healthy. It is positive. How likely is the illness?

Think of 100,000 people: 100 are ill and 99 of them test positive. Of the 99,900 healthy ones, 4,995 test positive. So `99 / 5,094`, about 1.9 percent.

With **odds** you can go on easily. Before the test they are `1 : 999`. Each positive test multiplies them by `0.99 / 0.05 = 19.8`. After one test: `19.8 : 999`. After two: `392 : 999`, or 28 percent. After three it is 89 percent. This holds only if the tests err independently. Asking the same faulty machine again proves nothing.

Two independent tests are worth far more than one that is a little better.

### Where the picture breaks

> [!picture] Where the pipes stop
> Pipes are fixed before the water flows. Cases in a problem may be harder.
>
> | The picture says | What to remember |
> |---|---|
> | the shares are known | in real questions the prior shares are often guesses |
> | pipes are separate | cases must be disjoint; check the borders |
> | a finite set of pipes | the first-step split of a game refers back to itself and becomes an equation |
> | one split | you may need to split again inside a case |

### Mistakes and misconceptions

> [!watch] Averaging the rates without weights
> `(1% + 3%) / 2 = 2%` is wrong here. The true rate is `1.8%`, because A makes more parts.

> [!watch] Blaming the machine with the higher rate only
> Shares matter as well. If B made 10 percent of parts, `P(B given faulty)` would be `0.3/1.2 = 1/4`.

> [!watch] Cases that overlap
> "First die even" and "first die above 3" are not a split. Faces 4 and 6 are in both.

> [!watch] Dividing by zero
> No machine makes faulty parts, and the question is "which machine made the faulty part?". The total chance of a fault is 0, and the program prints `nan`. Test the total first, and give the answer the statement wants for this case.

> [!watch] Dividing percentages too early
> In whole numbers `3 / 100` is 0, and the chance of a faulty part vanishes. Keep all weights as whole numbers, `6000 · 1 + 4000 · 3 = 18000`, and divide once at the end.

> [!watch] Cases that do not cover everything
> The machines A and B make 90 of 100 parts, and the rest comes from an old machine that nobody mentions. If you add only two terms, the 10 % count as faultless. The shares must add up to 1. If they do not, find the missing case.

> [!watch] Using the old shares after the news
> A faulty part was found, and the next one comes from the **same** machine. Its chance to be faulty is no longer 1.8 %. After the news, A has the weight 1/3 and B 2/3, so the chance is `1/3 · 1 % + 2/3 · 3 %`, about 2.3 %. After each piece of news go on with the new weights.

### Check yourself

**1. Predict.** Two coins in a bag, one fair and one with two heads. Pick one and flip: heads. Chance it is the two-headed coin?

<details class="answer">
<summary>Weigh each case</summary>

Fair: `1/2 x 1/2`. Two-headed: `1/2 x 1`. The share is `1/2 / (3/4) = 2/3`.

</details>

**2. True or false.** `P(E)` always lies between the smallest and largest `P(E given Ci)`.

<details class="answer">
<summary>It is a weighted average</summary>

True, since the weights are not negative and add to 1.

</details>

**3. Find the bug.** A program prints `d_j / sum of d_i` as the posterior.

<details class="answer">
<summary>Where did the shares go?</summary>

It assumes that all machines make equally many parts. Weight each rate with the machine's share: `w_j d_j / sum of w_i d_i`.

</details>

**4. What changes if...** the part is found to be good?

<details class="answer">
<summary>Use the complementary rates</summary>

Branch weights become `w_i x (100 - d_i)`. For the two machines, A gets `5940/9820`.

</details>

**5. Compute by hand.** Shares equal, rates 2 and 8 percent. Posterior of the second machine?

<details class="answer">
<summary>Equal shares cancel</summary>

`8 / (2 + 8) = 4/5`.

</details>

**6. Explain it back.** How can A be better in every group and worse in total?

<details class="answer">
<summary>Look at the weights</summary>

Each total is a weighted average of the group rates, and the two clinics use very different weights.

</details>

### Worked example: three machines

Shares are 50, 30 and 20 percent, fault rates 2, 3 and 5 percent. Branch weights are `100, 90, 100`, adding to `290`. So a random part is faulty with chance `290/10000`, and a faulty part came from the machines with chances `10/29, 9/29, 10/29`. The smallest machine is blamed as often as the largest, because its rate is higher by the same factor that its share is lower.

A table is the safest layout for this kind of question:

| case | share | rate | share x rate | posterior |
|:---:|:---:|:---:|:---:|:---:|
| A | 50 | 2 | 100 | 10/29 |
| B | 30 | 3 | 90 | 9/29 |
| C | 20 | 5 | 100 | 10/29 |

Fill the columns left to right, add the fourth, and divide. Every Bayes question with finitely many cases is this table.

### Worked example: the walk to ruin

You have `i` coins and bet one at a time on a fair flip, stopping at `0` or at `N`. Let `w(i)` be the chance of reaching `N`. Split on the first flip: `w(i) = (w(i-1) + w(i+1)) / 2`, with `w(0) = 0` and `w(N) = 1`. The equation says each value is the average of its neighbours, so the values lie on a straight line: `w(i) = i/N`.

No path was counted, although paths can be arbitrarily long. The law of total probability turned an infinite tree into a few equations.

### Choosing what to split on

A good case variable has two properties: you know the chance of each value, and the question is easy once you know it. The first move in a game, the position of the largest element, the colour of the first ball and the parity of a count are common choices. If the cases are still hard, split again inside them. If the same case appears repeatedly, store its answer.

### Worked example: a noisy wire

A bit is 1 with chance `0.7`. The wire flips it with chance `0.1`. A 1 arrives. Cases are what was sent. Sent 1 and arrived 1: `0.7 x 0.9 = 0.63`. Sent 0 and arrived 1: `0.3 x 0.1 = 0.03`. So a 1 arrives with chance `0.66`, and it was sent as 1 with chance `0.63/0.66 = 21/22`.

Now a 0 arrives. The branches are `0.07` and `0.27`, so it was sent as 1 with chance `7/34`. The same wire and the same prior give very different certainty for the two readings, because 1 was more common to begin with.

### The same law for averages

If each case has its own expected value, weigh those. A courier takes route A with chance `1/4`, averaging 20 minutes, and route B otherwise, averaging 32. The overall average is `0.25 x 20 + 0.75 x 32 = 29`.

This is the engine of expected-value DP in [[PRB-01.07]]: the cases are the possible next states, their weights are the transition chances, and their expected values are already in the table.

### Change one thing

Make both machines equally faulty. Predict the posterior. Equal rates cancel, so `P(B given faulty)` equals B's share, `0.4`. A fault then carries no information about the machine.

### Variants and extensions

- **Repeated evidence.** Multiply each case weight by the chance of every observation, then normalise once.
- **First-step analysis** gives equations for games and Markov chains.
- **Expectations** split the same way: `E[X] = sum of P(Ci) E[X given Ci]`.
- **DP over states** is total probability applied again and again.

### What to practise next

- Solve the flip-until-heads game with three players.
- Invent your own Simpson example.
- Continue with random variables.

### Quick recap

- Split into disjoint cases covering all.
- Weigh each case and add.
- Bayes: one term over the sum.
- Do not average rates without weights.
