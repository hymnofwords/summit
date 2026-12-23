---
id: CMB-05.03
title: "The ballot problem and the reflection trick"
level: L6
hard: true
prereqs: [CMB-05.02, CMB-02.02, CMB-04.03]
cues: ["ballot problem", "always ahead", "path never below a line", "walk between two walls", "reflection principle", "count walks with a floor and a ceiling"]
---

> [!story] The count on the night
> Ada gets 4 votes and Ben gets 2. The slips are read out one by one in a random order. In how many of the $\binom{6}{2} = 15$ orders is Ada **strictly** ahead the whole time?
>
> With a few thousand votes you cannot list orders. You want a formula, and you want to know why it holds.

[[CMB-02.02]] counted balanced brackets by mirroring the bad walk. [[CMB-04.03]] used the same mirror from a starting height. This lesson pushes the mirror further: a floor at any height, then a floor **and** a ceiling at once.

### The picture: the same walker, now with two walls

> [!picture] A walker in a hall of mirrors
> Picture the walker of [[CMB-02.02]] again. Up means a vote for Ada, down a vote for Ben. A floor is a height the walker must not touch. A mirror at that height turns each bad walk into a walk from a mirrored starting point. With a floor and a ceiling, the mirrors face each other and make a row of images.
>
> | On the hill | In the count |
> |---|---|
> | height | Ada's lead |
> | the forbidden height below | the first lead that breaks the rule |
> | the first touch of that height | the moment the order goes wrong |
> | the mirrored start | a free walk from a different height |
> | images in two mirrors | terms of an alternating sum |

![A walk that dips to level minus one, with its start mirrored to a walk from level minus two.](img/03.svg)

**Where the picture breaks.** The mirror works because each step goes up or down by exactly one, so a walk cannot jump over the forbidden line. A step of $+2$ could skip it, and then there is no first touch.

### The idea in plain words

Count all walks, then remove the bad ones. A bad walk has a first moment on the forbidden height. Flip every step before that moment. The result is a walk from the mirrored start to the same end. The flip can be undone, so bad walks and mirrored walks are equally many. Counting walks with no rules is one binomial.

### A tiny example by hand

For Ada 4 and Ben 2, Ada must be strictly ahead. So the first slip is Ada's, and after that her lead must never fall to 0.

> [!pause] Predict
> How many of the 15 orders keep Ada strictly ahead?
>
> <details class="answer">
> <summary>Fix the first slip</summary>
>
> Five: AAAABB, AAABAB, AAABBA, AABAAB and AABABA. Every other order ties or falls behind somewhere.
>
> </details>

Check the formula. Among 15 orders, 9 keep Ada never behind. Of those, 5 keep her strictly ahead. The other 4 reach a tie at some point.

### The precise version

Let $a$ be Ada's votes and $b$ Ben's, and let a **lead** be Ada's count minus Ben's so far.

**Weakly ahead** (lead never below 0, $a \ge b$):

$$\binom{a+b}{b} - \binom{a+b}{b-1}.$$

**Lead never below $-t$** (Ben may be up to $t$ ahead):

$$\binom{a+b}{b} - \binom{a+b}{b-t-1}.$$

In words: all orders, minus the orders that would count if Ada had started $2(t+1)$ lower. The formula needs $a - b \ge -t$. Otherwise the final lead already breaks the rule and the answer is 0.

**Strictly ahead** (lead always positive, $a > b$): the first slip is Ada's, and the rest is weakly ahead with one Ada vote fewer. This gives the **ballot theorem**

$$\frac{a-b}{a+b}\binom{a+b}{a}.$$

In words: a random order keeps Ada ahead with probability $(a-b)/(a+b)$. For 4 and 2 that is $2/6$ of 15, which is 5.

{{code: CMB-05/walls.hpp region=ballot}}

### A second proof you can carry in your head

Put the $a + b$ slips around a circle. Read them starting from any of the $a+b$ places. Claim: exactly $a - b$ of these starting places keep Ada strictly ahead all the way round.

**Why.** Cancel a neighbouring pair "Ada, Ben" in the circle. A start at either of these two slips is bad: starting at Ben fails at once, and starting at Ada ties after two. Removing the pair changes no other start's fate, because it adds zero to every lead that passes over it. Repeat until only Ada's $a - b$ slips are left, and each of them is a good start. So the fraction of good starts is $(a-b)/(a+b)$, for every circle. Averaging over all circles gives the theorem.

This is called the **cycle lemma**. It explains why the answer is such a clean fraction, which the mirror does not.

### Two walls

Now the walker starts at height $s$, ends at $e$, takes $n$ steps of $\pm 1$, and must stay within $[lo, hi]$. The first forbidden heights are $lo - 1$ and $hi + 1$. Let $W = hi - lo + 2$, the distance between them.

A bad walk touches one of the two walls first. Removing "touches the floor" and "touches the ceiling" subtracts walks that touch both twice. Adding them back overshoots walks that touch three times, and so on. Each round is one more reflection. The end points that appear are

$$e + 2kW \quad\text{(added)}, \qquad 2(lo-1) - e + 2kW \quad\text{(subtracted)},$$

for every integer $k$. A walk of $n$ steps from $s$ to a target $t$ uses $(n+t-s)/2$ up-steps, so each image is one binomial. The terms fade to zero once $k$ is large.

{{code: CMB-05/walls.hpp region=walls}}

### A tiny example with two walls

Ten steps, start and end at 0, heights kept in $[0, 2]$. Here $W = 4$.

{{trace: CMB-05/03.trace.md}}

The answer is 16. You can see why by hand: from height 0 you must go to 1, and from 1 you choose 0 or 2 each time you return there. That is $2^4 = 16$ for ten steps.

> [!pause] Recap
> One wall needs one mirrored term. Two walls need a whole row of them. How many terms are non-zero for ten steps?
>
> <details class="answer">
> <summary>Read the table</summary>
>
> Six of the ten entries. The others have up-step counts outside $0 \ldots 10$.
>
> </details>

### Why it works

> [!why] Mirroring is a matching
> Each bad walk is paired with exactly one walk from the mirrored start, and the pairing can be undone.

**What is being proved.** For one wall at height $f = lo - 1$ below the start and end, the number of walks from $s$ to $e$ that touch $f$ equals the number of walks from $2f - s$ to $e$.

**Step 1.** Take a walk from $s$ to $e$ that touches $f$. Let $T$ be the first time it is on $f$. Reflect the part before $T$ across $f$. It now starts at $2f - s$ and still is at $f$ at time $T$, so the two parts join.

**Step 2.** Any walk from $2f - s$ to $e$ starts below the floor, ends above it and moves in unit steps. So it must be on $f$ at some time. Reflecting its part before the **first** such time recovers a bad walk from $s$.

**Step 3.** Applying the flip twice gives the original, because the first touch time is unchanged. So it is a matching, and both sets have equal size.

**Two walls.** Write down which walls a walk touches, in order, merging immediate repeats. A walk might give "floor, ceiling, floor". Let $N(P)$ count walks whose list contains the pattern $P$ in order. Then the bad walks number

$$N(F) + N(C) - N(FC) - N(CF) + N(FCF) + N(CFC) - \cdots$$

In words: patterns of length one are added, length two subtracted, and so on. Take a walk whose list has length $m$. It contains both alternating patterns of each length below $m$, and one pattern of length $m$. So its total is $2 - 2 + 2 - \cdots$, ending in a single $\pm 1$, which always comes to exactly 1. Walks that touch nothing are never counted. Each $N(P)$ is found by reflecting once per letter of $P$, which gives one image endpoint.

**Check on the example.** With one mirrored term per wall you get $252 - 210 - 45 = -3$. A negative count shows that the walks touching both walls were subtracted twice.

### Act it out by folding paper

> [!picture] A walk drawn on graph paper
> Draw a walk on squared paper, one diagonal per vote. Rule the forbidden line. Crease the paper along that line, and trace the part before the first touch onto the other side.
>
> | On the paper | In the count |
> |---|---|
> | the crease | the forbidden height |
> | the traced part | the flipped steps |
> | unfolding again | flipping back |
> | two creases | the two walls, with images of images |
>
> **Where the picture breaks:** you must trace only the part **before** the first touch. Folding the whole sheet would mirror the end as well.

Do it for the six-step walk in the figure above. The traced start begins two levels down, and it meets the original exactly on the crease. After that point the two walks are one.

### What it costs

One wall is $O(1)$ after factorials. Two walls sum about $2n/W + 4$ terms, so $O(n/W)$. That beats a DP over heights, which costs $O(nW)$. The narrow-strip case $W = 2$ is the worst, at $O(n)$ terms, and still fast for $n = 10^6$. Binomials modulo $10^9 + 7$ need factorials up to $n$, built once in $O(n)$.

### Example problem E1: the tightrope act

> A performer's height starts at 0. Each of 10 moves raises or lowers it by one. It must stay between 0 and 3, and end at 0. How many routines exist?

**First attempt.** Use only the floor formula: $252 - 210 = 42$. That counts routines that climb above 3.

**Observation.** A ceiling is a second mirror, so use both walls with $W = 5$. The program gives 34.

**Check.** A four-state DP gives the same 34. With the ceiling at 2 the answer was 16, so raising the ceiling added 18 routines.

### When the steps are not plus or minus one

A grid path from $(0,0)$ to $(n,m)$ with right and up steps is the same as a ballot: right is Ada, up is Ben. "Stay weakly below the diagonal" is "lead never negative". "Stay between two diagonals" is the two-wall count. But a step of length two, or a diagonal step, may jump across the line. Then use a DP, or find a weight that restores the matching.

### Where the picture breaks

Mirrors need a symmetric step set. If up-steps and down-steps have different weights, the mirrored walk has a different weight. Then each image is multiplied by a fixed factor, the weight ratio raised to the number of flipped steps. For plain counting you do not notice this, but for probability you must.

### Mistakes and misconceptions

> [!watch] Using the strict formula for weak leads
> For 3 and 3 votes, ties allowed gives 5 orders. Strictness up to the last slip gives only 2.

> [!watch] Forgetting to test the final lead
> For 2 and 4 votes, $\binom{6}{4} - \binom{6}{3} = -5$. The count must be 0.

> [!watch] Off by one in the mirror
> With $t = 1$ and 3 votes each, subtract $\binom{6}{1}$ to get 14. Using $\binom{6}{2}$ gives 5.

> [!watch] Mirroring at the last allowed height
> The walk may touch `lo`, but not `lo - 1`. If you mirror at `lo`, you also remove walks that only touch the allowed height, and the count is too small. The mirror stands at the first **forbidden** height.

> [!watch] One correction for each wall
> With two walls some walks touch the lower one and then the upper one. They were subtracted twice. With only two corrections the example gives -3 instead of 16. You need the whole row of mirror images, with alternating signs.

> [!watch] Ignoring the parity
> In 5 steps of size 1 you cannot go from 0 to 2, because the height changes its parity each time. `(5 + 2) / 2` is rounded to 3, and the binomial gives 10 walks that do not exist. If `n + e - s` is odd, the answer is 0.

> [!watch] A remainder that becomes negative
> The terms alternate, so the running sum can fall below 0. `%` keeps the minus sign in C++, and the last line prints a negative number. Add `MOD` after each subtraction.

### Check yourself

**1. Compute.** Ada 3, Ben 1: orders where she is strictly ahead?

<details class="answer">
<summary>Two over four</summary>

$(3-1)/4 \cdot \binom{4}{1} = 2$: AAAB and AABA.

</details>

**2. Predict.** Ada 5, Ben 5, strictly ahead throughout?

<details class="answer">
<summary>Look at the end</summary>

0. The final lead is 0, which is not strictly ahead.

</details>

**3. Explain.** Why is reflecting at the first touch and not the last?

<details class="answer">
<summary>It can be undone</summary>

The first touch is the same before and after the flip, so the flip is its own inverse from that moment.

</details>

**4. Find the bug.** A solution uses `width = hi - lo` for the two-wall sum.

<details class="answer">
<summary>Distance between forbidden heights</summary>

The walls are at $lo - 1$ and $hi + 1$, so the width is $hi - lo + 2$.

</details>

**5. What changes if** the walk must touch the ceiling at least once?

<details class="answer">
<summary>Subtract two counts</summary>

Count the walks that stay at or below `hi`, and subtract those that stay at or below `hi − 1`. What is left stays below `hi + 1` and reaches `hi` at least once.

</details>

**6. Which technique?** "Count bracket strings of length 1,000,000 whose depth never exceeds 5."

<details class="answer">
<summary>Narrow strip</summary>

A DP over six depths is simple and fast. The reflection sum also works, with about $n/7$ terms.

</details>

**7. Explain it back.** Why does the cycle lemma give the same answer for every circle?

<details class="answer">
<summary>Cancel pairs</summary>

Every circle cancels down to exactly $a - b$ Ada slips, whatever the arrangement.

</details>

**Change one thing.** Raise the ceiling of the ten-step walk from 2 to 3. Predict the direction of the change. The count rises from 16 to 34.

### Book shelf for this lesson

The forerunners of this lesson are [[CMB-02.02]] and [[CMB-04.03]]. The generating-function view of such counts starts in [[CMB-05.08]], with background in [[book:MCS:743|MCS ch. 16 (p. 735)]].
