---
id: PRB-03.02
title: "Random pivots and random order"
level: L6
hard: true
prereqs: [PRB-03.01]
cues: ["k-th smallest without sorting", "quickselect", "random pivot", "shuffle the input", "random insertion order", "adversarial order breaks my solution"]
---

> [!story] The median of a long queue
> You have 100,000 heights and want the middle one. Sorting works. It also does far more than you asked: it places every person, when you only need one.
>
> A natural shortcut is to pick one height, split the others into shorter and taller, and follow the side that holds your answer. Pick badly and you peel off one person at a time. That is $100{,}000 \cdot 100{,}000 / 2$ looks, five thousand million.

The fix is one line: pick the splitting height **at random**. This lesson shows why that line is enough, and then uses the same trick on a whole input order.

### The picture: asking a random person in the queue

> [!picture] Cut the queue at a random person
> Ask a random person how tall they are. Everyone shorter stands to the left and everyone taller to the right. Count the left group. Now you know which group holds the middle height, and you send the others home.
>
> | In the queue | In the program |
> |---|---|
> | the person you ask | the **pivot** |
> | shorter, equal, taller groups | the three-way split |
> | sending a group home | dropping part of the array |
> | the position you are looking for | the index `k` |

**Where the picture breaks.** A queue master could cheat by putting the shortest person where you always look. A random draw has no habit to cheat against. A fixed habit, such as always asking the first person, can be exploited.

### The idea in plain words

A random element is, at least half the time, neither very small nor very large among the elements left. When that happens, at least a quarter of them go home. Good draws come often enough that the total work stays proportional to the array size.

### A tiny example by hand

Nine values: `31 8 47 12 25 3 40 19 36`. You want the value at index 4 once sorted, the median.

> [!pause] Predict
> The first pivot drawn is 8. Which side holds index 4, and how much is thrown away?
>
> <details class="answer">
> <summary>Count the smaller values</summary>
>
> Only 3 is smaller than 8, so 8 lands at index 1. Index 4 is to the right, and only two values go home. A poor draw.
>
> </details>

{{trace: PRB-03/02.trace.md}}

The first round kept 7 of 9 values. That is bad luck, and it costs one extra pass. The third round found the answer. No round can hurt correctness: every split is true whichever pivot is chosen.

![One scan splits the live values into smaller, equal, unread and larger blocks.](img/02.svg)

### The precise version

Keep a **live range** `[lo, hi]` that contains the wanted index `k`. Repeat:

1. Choose a pivot value uniformly at random from the live range.
2. Rearrange the range into three blocks: smaller than the pivot, equal to it, larger.
3. If `k` lies in the smaller block, set `hi` to its end. If it lies in the larger block, set `lo` to its start. Otherwise return the pivot.

{{code: PRB-03/select.hpp region=select}}

Step 2 is called the **Dutch national flag** split. The variables `less`, `i` and `greater` mark four blocks. Everything before `less` is smaller. From `less` to `i - 1` is equal. Past `greater` is larger. When the scan swaps a large value to the back, `i` does not move, because the value that came back has not been looked at yet.

Why three blocks and not two? Suppose all values are equal. A two-way split that sends equal values to one side removes only the pivot each round. On 1,000 copies of the same number it made 499,500 comparisons. On 2,000 copies it made 1,999,000, four times as many. The three-way split finishes in one pass, because the whole array is the equal block.

### Why it works

> [!why] Correct for every pivot, fast on average
> Correctness never uses the randomness. Only the running time does.

**Correctness.** The claim kept true is: the value of sorted index `k` lies in the live range, and everything outside the range is on the correct side of it. After a split the three blocks are in their final sorted places as blocks. Keeping the block that contains index `k` preserves the claim. The range shrinks every round, since the pivot's block is removed or returned, so the loop ends.

**Cost.** Say a live range has $s$ values, all different. Call a pivot **central** when at least a quarter of the values are smaller and at least a quarter larger. Half of the values are central, so a random draw is central with probability one half.

A central pivot leaves at most $\tfrac{3}{4} s$ values. So group the rounds into **phases**: phase $j$ runs while the live size is in $\left(n(3/4)^{j+1},\ n(3/4)^{j}\right]$. A phase ends at the first central draw, at the latest. The expected number of draws until a central one is $1 / (1/2) = 2$, as [[PRB-01.02]] showed for repeated tries.

Each round in phase $j$ costs at most $c \cdot n (3/4)^j$. So, using linearity of expectation,

$$E[\text{work}] \le \sum_{j \ge 0} 2 c n (3/4)^j = 8 c n.$$

In words: two rounds per phase, and the phases shrink like a geometric series that adds up to four.

This is the argument of [[book:KT:754|KT §13.5 (p. 728)]]. CLRS states the same bound as a theorem for distinct values. With repeated values, the three-way split only removes more, so the bound still holds.

**Check on the example.** Nine values give phases at sizes above 6.75, above 5.06, and so on. The first draw kept 7 values, so phase 0 did not end. The second kept 6. The third found the answer.

The worst case is still $O(n^2)$, if every draw is the smallest value. With 100,000 values, the chance of even a dozen non-central draws in a row is $2^{-12}$, about one in four thousand, and each such run costs a few passes, not the whole $n^2$.

### Quicksort uses the same draw

Quicksort keeps **both** sides instead of one. Its expected comparisons are about $2 n \ln n$. The argument is a lovely use of indicators: the two values ranked $i$ and $j$ are compared exactly when one of them is the first pivot drawn from ranks $i$ to $j$, so with chance $2/(j - i + 1)$. Sum that over all pairs. You will not write quicksort in contests, because `std::sort` exists, but `std::nth_element` is its selection cousin and uses the same idea.

### What it costs

Expected $O(n)$ time and $O(1)$ extra memory when the array is moved in place. The code above takes a copy of the input, so it uses $O(n)$ memory and leaves your data alone.

### Shuffling: making every order equally likely

A random pivot and a random input order solve the same problem. If you shuffle the array first, then "take the first element" is a random pivot. So a shuffle is the cheapest way to defend any algorithm whose speed depends on the order of its input.

{{code: PRB-03/select.hpp region=shuffle}}

This is the **Fisher-Yates** shuffle. At step $i$, position $i$ receives a uniform choice among positions $0 \ldots i$, and is then never touched again. There are $n \cdot (n-1) \cdots 2 = n!$ possible runs, and each gives a different order. So every order has chance $1/n!$.

A tempting variant swaps each position with **any** position. It has $3^3 = 27$ equally likely runs on three items. But 27 is not divisible by 6, so the six orders cannot be equally likely. The table printed by the program shows it.

The counts are 4, 5, 5, 5, 4, 4 out of 27, against exactly 1 each out of 6. Use `std::shuffle` with a good generator, or the loop above.

### Example problem E1: the closest two stalls

> A market has $n \le 200{,}000$ stalls at integer points. Print the smallest squared distance between two of them.

**First attempt.** Compare every pair: $2 \cdot 10^{10}$ distances. Too slow. Divide and conquer gives $O(n \log n)$ with careful merging.

**Observation.** Add the stalls in **random order** and keep the best distance so far, $d$ (squared). Lay a grid with side $s = \lceil\sqrt{d}\,\rceil$. A new stall that beats $d$ lies within $s$ of the stall it pairs with, so that stall is in one of the nine cells around it.

Why are there few stalls in each cell? All stalls seen so far are at least $\sqrt d$ apart. A cell has integer coordinates spanning $s - 1$, and $s - 1 < \sqrt d$. Cut it into four quarters. Two points in one quarter are less than $\sqrt d$ apart, so each quarter holds at most one. A cell holds at most four stalls, and one query inspects at most 36.

{{code: PRB-03/closest.hpp region=closest}}

When a closer pair appears, the grid is rebuilt with the smaller side. That costs $i$ inserts at step $i$.

**Why the rebuilds are cheap.** Fix the first $i$ stalls as a set. The last one of them in the random order improves the distance only if it belongs to the closest pair among those $i$. Since each of the $i$ is equally likely to be last, that chance is at most $2/i$. So the expected rebuild work at step $i$ is at most $i \cdot 2/i = 2$. Over all steps, the expected number of inserts is at most $3n$.

This is called **backwards analysis**: look at the set after step $i$ and ask which element could have arrived last. It appears again in incremental geometry, such as the smallest enclosing circle.

> [!pause] Recap
> Random order makes "the last element matters" rare. In the grid, how likely is it that stall 1,000 changes the answer?
>
> <details class="answer">
> <summary>At most two in a thousand</summary>
>
> It must be one of the closest pair among the first 1,000, so at most $2/1000$.
>
> </details>

The grid uses a hash map, so its guarantee also depends on the hash behaving well. [[PRB-03.07]] gives that a proof.

### A second picture: interviewing in a shuffled order

> [!picture] Interviewing in a shuffled order
> Candidates arrive one by one, and you hire whenever someone is better than all before. In the worst order you hire every time. In a shuffled order, the $i$-th person is the best so far with chance $1/i$, so the expected number of hires is $1 + 1/2 + \cdots + 1/n$, about $\ln n$. This is the hiring problem of CLRS chapter 5. The shuffle turns a promise about lucky inputs into a promise that holds for **every** input.
>
> | In the hiring office | In a program |
> |---|---|
> | candidates in arrival order | the input order |
> | a new best so far | a new running maximum |
> | shuffling the list before interviewing | randomising the order |

**Where this picture breaks.** A real company cannot reorder candidates who arrive live. An algorithm can reorder only input it has in full. If input arrives one item at a time and must be processed at once, shuffling is not available.

### Where the picture breaks

The queue picture suggests that a random pivot is always "about the middle". It is only true **half** the time. The proof works because the bad half costs only extra passes, never a wrong answer. A random pivot also does not fix a quadratic algorithm whose cost does not depend on order, such as comparing every pair.

### Mistakes and misconceptions

> [!watch] A split into two parts with many equal values
> For 100,000 equal numbers, "smaller" is empty and "the rest" holds all but the pivot. Each round removes one element, and the time is quadratic, whatever the random numbers are. Split into smaller, equal and larger. Then the first round finishes.

> [!watch] Moving on after a swap from the back
> `3 9 8`, pivot 5: the 9 is exchanged with the 8 from the end. If `i` moves on now, nobody has looked at the 8, and it stays on the small side. Advance `i` only if the element at `i` was small or equal.

> [!watch] A pivot from outside the current range
> The search is limited to places 0 to 9, and the pivot comes from place 500. All ten elements are smaller, so nothing is removed, and the round was useless. Draw between `lo` and `hi`.

> [!watch] Swapping each place with any place
> For three cards this shuffle has 27 equally likely courses. They cannot be shared equally among 6 orders, since 27 is not divisible by 6. Some orders come more often. At step `i` draw only from the places `0` to `i`.

> [!watch] `rand() % n` on a large array
> Where `rand()` stops at 32767, positions past that are never chosen. Use `std::mt19937`, as [[PRB-03.06]] explains.

> [!watch] Believing that there is no slow case left
> "Expected linear" does not mean "always linear". With bad luck, each pivot is the smallest element, and `n²/2` steps are needed. For 100,000 elements that never happens in practice. But only your dice decide it, no longer the input.

> [!watch] Shuffling what must stay in order
> For "the largest sum of neighbours" the order **is** the task. After shuffling, the answer belongs to another array. You may shuffle only when the question is about the set, for example "the k-th smallest" or "the smallest circle around all points".

### Check yourself

**1. Compute.** How many of the three orders of `1 2 3` leave the first element as the largest?

<details class="answer">
<summary>Count permutations</summary>

Two of the six orders start with 3, so the chance is one third.

</details>

**2. Predict.** What does quickselect do on an array of one million equal values?

<details class="answer">
<summary>Look at the equal block</summary>

One pass. The equal block is the whole range, so index `k` is in it.

</details>

**3. Explain.** Why is a central pivot enough, rather than the exact median?

<details class="answer">
<summary>Look at the geometric series</summary>

Shrinking by any fixed factor, here three quarters, gives a convergent series and a linear total.

</details>

**4. Find the bug.** `std::uniform_int_distribution<int>(0, hi)` picks the pivot.

<details class="answer">
<summary>Check the lower end</summary>

The draw must be from `lo` to `hi`. A pivot left of `lo` is smaller than everything in the range, so nothing is removed, and the loop may never end.

</details>

**5. Compute.** In the grid algorithm, at most how much rebuild work is expected at step $i = 500$?

<details class="answer">
<summary>Multiply cost by chance</summary>

Cost 500 times chance at most $2/500$ gives at most 2 inserts.

</details>

**6. What changes if** you need the three smallest values only?

<details class="answer">
<summary>Selection is overkill</summary>

One pass that keeps the three best is simpler and deterministic. A heap of size `k` handles larger `k`.

</details>

**7. True or false.** A randomised quickselect can return the wrong value with small probability.

<details class="answer">
<summary>Ask what randomness affects</summary>

False. The answer is always correct; only the running time varies.

</details>

### Change one thing

Keep the random pivot but choose the **middle of three** random values. The chance of a central pivot rises from $1/2$ to $11/16$, at the price of two extra looks per round. Sort out what changes in the proof: only the number of expected draws per phase, from 2 to $16/11$.
