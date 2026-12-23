---
id: GRD-01.06
title: "One-sentence swap proofs"
level: L2
hard: false
prereqs: [GRD-01.05]
cues: ["swap proof", "exchange argument", "exchange proof", "adjacent swap", "neighbouring swap", "never worse", "greedy is correct", "prove greedy", "adjacent inversion", "stays optimal", "bubble sort argument", "earliest deadline proof", "ratio proof", "one sentence proof", "local change"]
---

### How do you know the greedy rule is right?

A greedy rule that passes a sample is only a guess. You want to know it is right before you submit, without trying every input. There is a short, reliable way for the problems in this course: the **swap argument**, also called the exchange argument.

The idea fits in three lines. Take any order of the items that is not the greedy one. Somewhere in it, two **neighbours** are in the wrong order by the greedy rule. Swap those two. If the swap never makes the answer worse, then you can keep swapping until the order is the greedy order, and the greedy order is as good as the one you started with. Since you started with *any* order, including the best one, greedy is best.

The proof takes one sentence for each rule. This section shows the sentence for the three rules we have met, and a four-step template that you can copy for new ones.

> [!picture]
> **Everyday picture: two people swapping places in a queue.** At a counter, a queue of people waits to be served. Two neighbours, P and Q, consider swapping. Everyone **before** them is served at the same times as before. Everyone **after** them finishes at the same times too, because together P and Q take the same total time in either order. Only P and Q finish at different times. To judge the swap, you only compare those two.
>
> | In the queue | In the proof |
> |---|---|
> | people before the pair | jobs earlier in the order, unaffected |
> | people after the pair | jobs later in the order, unaffected |
> | P and Q standing next to each other | the pair that is out of greedy order |
> | the time the counter needs for P and Q together | `t_P + t_Q`, the same in both orders |
> | the moment each of them leaves | the two finishing times that change |
> | "the swap does not hurt" | an inequality about only those two |

![Two timelines. In the first, a block of earlier jobs from time 6 to 10 is followed by P (10 to 12), Q (12 to 18), then later jobs. In the second, earlier jobs are followed by Q (10 to 16), P (16 to 18), then later jobs. A note says the jobs before and after the pair finish at the same moments in both orders.](img/swap.svg)

### The idea in plain words

Four beats make every swap proof:

1. **Start with any order**, for example an optimal one.
2. **Find two neighbours** that are out of the greedy order.
3. **Swap them** and say what changes. The other items are untouched, so only the pair matters.
4. **Show the swap is not worse.** Then repeat. After enough swaps the order is the greedy order, with a cost no larger than the one you began with.

Why does "repeat" end? Each swap fixes one out-of-order pair, and no new one appears, so the number of out-of-order pairs falls by one each time. This is the same count of **inversions** as in sorting ([[SRT-01.01]]). It is at most `n(n − 1)/2`, so the process stops, and at the end no neighbours are out of order: the list is sorted by the greedy key.

The proof of "not worse" is where all the work is, and it is always an inequality between two or three numbers.

### The precise version

The proof for the weighted-waiting rule starts with a formula for the cost of two neighbours P and Q that start at time `s`.

{{code: GRD-01/swap.cpp region=swap-effect}}

If P goes first, P finishes at `s + t_P` and Q at `s + t_P + t_Q`. If Q goes first, Q finishes at `s + t_Q` and P at `s + t_Q + t_P`. The cost is the weight times the finishing time, summed over the two.

Subtract. All the `s` terms cancel, and `w_P t_P` and `w_Q t_Q` cancel. What is left is

> (Q then P) − (P then Q) = `w_P · t_Q − w_Q · t_P`.

If P goes first, we save `w_P t_Q − w_Q t_P` compared with putting Q first. For positive weights, this saving is non-negative exactly when `t_P / w_P ≤ t_Q / w_Q`. That is the ratio rule from [[GRD-01.05]]. For example, if P takes 2 minutes and Q takes 5 with both weights 1, putting P first saves `5 − 2 = 3` minutes of total finishing time.

The same idea works for deadlines. Here is the earliest-deadline rule from the previous section:

{{code: GRD-01/keys.cpp region=earliest-deadline}}

The one-sentence proof for it: *if P comes before Q but P's deadline is later, swapping them makes Q finish earlier and P finish exactly when Q used to, and P's new lateness `s + t_P + t_Q − d_P` is below Q's old lateness `s + t_P + t_Q − d_Q` because `d_P > d_Q`, so the worst lateness cannot rise.*

The trace shows the formula on numbers, and then a check of 20,000 random pairs:

{{trace: GRD-01/swap.trace.md}}

The first table has P = (time 2, weight 3) and Q = (time 6, weight 2) starting at time 10. P then Q costs `3·12 + 2·18 = 72`. Q then P costs `2·16 + 3·18 = 86`. The difference is 14. Check it with the formula: `w_P t_Q − w_Q t_P = 3·6 − 2·2 = 14`. The second table counts, over 20,000 random pairs, what happened when a swap followed the ratio rule and when a swap followed the wrong idea "put the longer job first". Fixing an out-of-order pair lowered the cost in 9,660 pairs and raised it in none. The wrong swap lowered it in 1,898 pairs and raised it in 6,848. A rule that sometimes helps and sometimes hurts is not a rule.

### Example 1 · The ratio rule

Take P = (2, 3) and Q = (6, 2) starting at time 10, as in the trace. The ratio of P is `2/3`, and the ratio of Q is `3`. P has the smaller ratio, so P should go first.

- P then Q: P leaves at 12 (cost `3 · 12 = 36`), Q leaves at 18 (cost `2 · 18 = 36`). Total 72.
- Q then P: Q leaves at 16 (cost `2 · 16 = 32`), P leaves at 18 (cost `3 · 18 = 54`). Total 86.

The first order is better by 14, which matches the formula. The pair of jobs before P and Q, and the jobs after, are unaffected. So an order that has Q directly before P is improved by swapping them.

Start with any order. If the ratios are unsorted, some adjacent Q, P have `t_Q / w_Q > t_P / w_P`. Swap them. The cost falls, and exactly one inversion disappears because every other task is still on the same side of both jobs. After finitely many swaps the ratios are sorted. Equal ratios give zero saving, so every tie order has the same cost. The sorted order therefore costs no more than any starting order.

### Example 2 · Earliest deadline first

Each job has a time and a deadline. Lateness is `finish − deadline`. We want the **largest** lateness to be as small as possible.

Take neighbours P then Q with `d_P > d_Q`. Call the start time `s`.

- Before the swap, Q finishes at `s + t_P + t_Q`, so its lateness is `s + t_P + t_Q − d_Q`. P's lateness is `s + t_P − d_P`, smaller.
- After the swap, P finishes at `s + t_P + t_Q`, with lateness `s + t_P + t_Q − d_P`. Because `d_P > d_Q`, this is **less** than Q's old lateness. Q now finishes at `s + t_Q`, which is earlier than before, so its lateness is also smaller than before.

Both new latenesses are at most the old worst of the two. The other jobs are unaffected, so the worst lateness cannot rise. Repeat until deadlines are in order: earliest deadline first.

The code from [[GRD-01.05]] checks it. On the jobs `(4,9) (2,3) (3,5) (5,14)` the deadline order finishes at `2, 5, 9, 14`, all on time, so the worst lateness is 0.

### Example 3 · Fitting the template to rules you already know

The swap view also explains the matching rules of the earlier sections, with a small change: instead of two neighbours, you swap the *partners* of two items.

- **Smallest dog, smallest fitting kennel** ([[GRD-01.03]]): if `d` sits in `k'` and `e` sits in `k`, swap them. We showed `e` still fits.
- **Largest with smallest** ([[GRD-01.04]]): change `(s, x), (L, y)` into `(s, L), (x, y)`. Both new sums are at most the old `L + y`.
- **Farthest hut** ([[GRD-01.02]]): replace the stop `h` by the farther stop `f`. Every plan that continued from `h` can continue from `f`.

Each proof is: *take a best solution, change it locally so it agrees with greedy at one more place, show the quality did not drop.*

When does the template fail? On a rule that is wrong. Try "largest coin first" with coins `1 3 4` and amount 6. A best solution is `3 + 3` and holds no 4. To make it agree with greedy you would put a 4 in and take out coins worth exactly 4, but no coins from `{3, 3}` add up to 4. The leftover 2 must be paid with `1 + 1`, so two coins become three. The local change makes the solution worse, and the proof breaks at the step where it should work. A failed exchange is a signal that greedy is wrong, and a good starting point for finding a counterexample ([[GRD-01.07]]).

> [!why]
> **Why only neighbours.** A swap of two items far apart changes many finishing times between them, and the cost of the change is hard to state. Swapping neighbours changes only two, so the change fits in one line. Any order can be turned into the sorted order by neighbour swaps alone, exactly the moves of bubble sort ([[SRT-01.01]]). So proving the neighbour swap is enough.

### What it costs

The proof costs nothing at run time. It costs a few minutes of thinking, and it replaces hours of doubt.

| Method | Effort | What you learn |
|---|---|---|
| swap proof | one paragraph | the rule is right for all inputs |
| brute-force comparison | 20 lines of code | the rule agrees on small inputs |
| submitting and hoping | none | only whether the judge's tests catch it |

The best routine uses both: write the swap sentence, and also run the brute force ([[SRC-01.07]]). The sentence may hide a slip in the algebra, and the test may miss a rare case. Together they cover each other.

A practical point on the algebra: when weights or times can be zero, a ratio is undefined, and the cross-multiplied inequality may be an equality. Handle zero cases by reading the statement. Most contest statements keep both positive.

### Where the picture breaks

- **The queue has no deadlines or weights.** The picture shows why only two people change. It does not show what to compare for a given goal. That comes from the formula.
- **Swapping neighbours is enough only for orders.** When the solution is a set of chosen items, or a matching, the local change is a replacement, not a swap, and you must say exactly what it replaces.
- **A swap proof shows a rule is correct for one goal.** Change the goal, for example to "minimise the largest finishing time of one job", and the key may change.
- **The picture suggests any rule works.** A rule with a failing swap is wrong, however sensible it looks.
- **People can refuse to swap.** In a program there are extra constraints, such as "job A must come before job B". Then a swap of those two is not allowed, and the proof needs more care.

### Common mistakes

> [!watch]
> **Proving only that the greedy order is good.** Symptom: an argument that never mentions an arbitrary other order. Cause: checking greedy against itself. Fix: start from *any* order and show it can be changed to greedy without loss.

> [!watch]
> **Swapping items that are not neighbours.** Symptom: an inequality that has extra terms and no clear sign. Cause: the swap moves other items. Fix: restrict to neighbours and use bubble sort to reach the full order.

> [!watch]
> **Forgetting that the other items are unaffected.** Symptom: algebra with terms for the whole queue. Cause: the argument did not use "same total time for the pair". Fix: state which finishing times do not change and why.

> [!watch]
> **Getting the direction of the inequality wrong.** Symptom: a proof that favours the wrong key. Cause: a sign slip when subtracting. Fix: test the formula on two jobs with numbers, as the trace does.

> [!watch]
> **Ignoring ties.** Symptom: somebody asks "and if both keys are equal?", and the proof stops. Cause: the proof says "the first is smaller, so the swap helps", but for 4 and 4 nothing is smaller. Fix: add one sentence. For equal keys the swap changes nothing, so it does no harm either.

> [!watch]
> **Trusting the proof without a test.** Symptom: a proof that looks right and a wrong answer. Cause: a small algebra slip. Fix: also run a brute force on small inputs.

> [!watch]
> **A swap that is not allowed.** Symptom: the proof is short, and the greedy still fails when jobs have an earliest start. Cause: after swapping, a job would begin before it is available. Fix: write one sentence that the new order still keeps **all** rules of the task. If it does not, the swap proves nothing.

### Check yourself

1. **Q1:** What are the four beats of a swap proof?

<details class="answer">
<summary>Show answer</summary>

Start with any order. Find two neighbours out of greedy order. Swap them and say what changes. Show the swap is not worse, then repeat until the order is the greedy order.

</details>

2. **Q2:** Why is the number of repeats of the swap finite?

<details class="answer">
<summary>Show answer</summary>

Each swap removes one out-of-order pair and creates none. There are at most `n(n − 1)/2` out-of-order pairs, so after at most that many swaps none remain.

</details>

3. **Q3:** P = (time 3, weight 1) and Q = (time 1, weight 1) start at time 0. Compute the cost of both orders and compare with `w_P t_Q − w_Q t_P`.

<details class="answer">
<summary>Show answer</summary>

P then Q: finishes at 3 and 4, cost `3 + 4 = 7`. Q then P: finishes at 1 and 4, cost `1 + 4 = 5`. The difference (Q then P) − (P then Q) is `−2`. The formula gives `1·1 − 1·3 = −2`. Q then P is better, which matches the ratios `3` and `1`.

</details>

4. **Q4:** Why can the proof of earliest deadline first ignore all the other jobs?

<details class="answer">
<summary>Show answer</summary>

The pair P, Q uses the same stretch of time in either order, so every job before the pair and every job after the pair finishes at the same moment as before. Only P and Q change.

</details>

5. **Q5:** Where does the template fail for "largest coin first" with coins `1 3 4`?

<details class="answer">
<summary>Show answer</summary>

The best solution for 6 is `3 + 3`, with no 4 in it. To agree with greedy you would add a 4 and remove coins worth exactly 4, and `{3, 3}` has no such coins. The rest must be paid with `1 + 1`, so the change makes the solution worse. The exchange fails, and the rule is wrong.

</details>

6. **Q6:** Why is it enough to look at two neighbouring items in the wrong order?

<details class="answer">
<summary>Answer</summary>

If any order differs from the greedy one, somewhere two neighbours stand in the wrong order. Swapping them does not make the cost worse. Repeat this, as in bubble sort, until the greedy order is reached.

</details>

### Variants and extensions

- **Maximise instead of minimise.** The same proof works with the inequality turned around.
- **Choose events by earliest finish.** Replace the first chosen event in any best plan by the one that finishes earliest. The rest still fits, because it starts later than the replaced event ended.
- **Replacement proofs for sets.** To show a choice is safe in a selection problem, take a best set and replace one of its items by the greedy item.
- **Staying ahead.** Another style: show that after every step the greedy partial solution is at least as good as any other.
- **Proof by a lower bound.** Sometimes you show a number the answer cannot beat, and that greedy reaches it, as with the average load in [[GRD-01.04]].
- **When no swap works.** If every local change can hurt, the problem may need dynamic programming.

### What to practise next

- **Drill 1:** write out the swap formula for jobs where cost is `weight × finish` and verify it on P = (4, 1), Q = (2, 5) starting at time 7.
- **Drill 2:** for the largest-with-smallest rule, write the exchange in four lines and check it on `(1, 5), (2, 9)`.
- **Drill 3:** take a rule you think is right, such as "sort by time" when weights exist, and use the swap formula to find the smallest pair of jobs where it is wrong.

### Quick recap

- A swap (exchange) proof starts from any order, swaps an out-of-order pair of neighbours, and shows the cost does not rise.
- Only the two swapped items change, so the whole proof is an inequality about two items.
- Repeating the swap sorts the order, one inversion at a time, as in bubble sort.
- For weighted finishing times, moving P ahead of its neighbour Q saves `w_P t_Q − w_Q t_P`. Sort by increasing `t / w`. For maximum lateness, sort by increasing deadline.
- A swap that can make things worse is a sign that the rule is wrong.
- Back every proof with a brute-force check on small inputs.
