---
id: ADH-09.01
title: "Designing a question strategy within the limit"
level: L5
hard: false
prereqs: [GR-03]
cues: ["designing a question strategy within the limit", "query limit design", "at most two breaks", "egg drop", "triangular step search", "two phones floors", "k drops", "second largest with few comparisons", "n plus log n minus 2 comparisons", "balance the worst case", "reuse earlier replies", "question budget", "interactive problem limit too small for brute force"]
---

> [!story] The phone testers
> A workshop must find the lowest floor of a 100-floor tower from which a new phone breaks. Every floor above it breaks the phone too. The workshop has two prototypes. A dropped phone that survives can be used again. A broken one is gone. The manager asks for a plan that needs as few drops as possible, even in the unluckiest case. One tester says "halve the floors, as usual". He drops from floor 50, the phone breaks, and now he has one phone and 49 unknown floors below. He has to walk them one by one. Another tester says "try floor 10, 20, 30, and so on". That is better, but the worst case is still long. There is a plan that needs only 14 drops, and it comes from thinking about the limit before the first drop.

The statement of an interactive problem gives you a budget of questions. Sometimes it is generous, and any sensible search fits. Often it is tight on purpose. Then the budget is a clue: it tells you which strategy the author had in mind. This lesson is about designing that strategy instead of guessing it.

You already know the two basic tools from [[ADH-05.03]] and [[ADH-05.04]]: counting outcomes, and halving. Here the replies are not free to use. Some replies cost something, some can be reused, and some can be worked out without asking. A good design makes the worst case of every branch about equally long.

### The picture: a shrinking staircase

> [!picture] A staircase whose steps get shorter
> Imagine a staircase you climb in big jumps with one foot and single steps with the other. A big jump is risky: if the floor gives way, you go back to the last firm step and walk. Every jump you have already spent leaves less time for walking. So the next jump must be shorter.
>
> | On the stairs | In the problem |
> |---|---|
> | a floor of the tower | a candidate answer |
> | a big jump | a drop with the first phone |
> | the floor giving way | the phone breaking |
> | the last firm step | the highest floor known to be safe |
> | walking one step at a time | drops with the second phone |
> | jumps getting shorter | equal worst case in every branch |
> | total effort allowed | the question budget |

![A number line from 0 to 100. The first phone is dropped at floors 14, 27, 39, 50, 60 and 69, with gaps of 14, 13, 12, 11, 10 and 9 floors. It breaks at 69. The second phone then tries floors 61 to 64 and breaks at 64.](img/01.svg)

The picture shows why the gaps shrink. When the first drop fails, you have spent one question and have 13 floors left to walk. When the second drop fails, you have spent two questions, so you can only afford to walk 12. Each earlier question takes one away from the gap you may leave.

### The idea in plain words

**Start from the budget and work backwards.** Suppose you are allowed `x` drops in all. What is the highest floor the first drop may use? If the phone breaks there, you must walk every floor below it with the single remaining phone, one drop per floor. You have `x - 1` drops left, so the first drop can be at floor `x` at most.

**The next drop may be higher by one less.** If the phone survives floor `x`, you have `x - 1` drops left. The same argument, on the floors above, gives a gap of `x - 1`. Then `x - 2`, and so on. The floors covered are `x + (x - 1) + ... + 1 = x(x + 1)/2`. You need that sum to reach `n`, the number of floors. For `n = 100`, the smallest such `x` is 14, since `14 · 15 / 2 = 105` and `13 · 14 / 2 = 91`.

**Balance is the whole point.** A fixed gap of 10 also walks up the tower. Its worst case is when the breaking floor is near the top. Then you pay all the big jumps and a full walk. The shrinking gap moves cost from the unlucky late cases to the early ones.

### A tiny example by hand

The table shows the whole run for 100 floors when the lowest breaking floor is 64. The program does not know that number. A "floors still possible" value of 101 means "maybe no floor breaks it".

{{trace: ADH-09/budget.trace.md}}

Six drops with the first phone, four with the second, ten in all. The budget was 14, so there were four drops to spare in this case. The worst case uses all 14.

> [!pause] After drop 6 the first phone is gone
> Which floors are still possible, and why must the second phone go upwards one floor at a time?
> <details class="answer">
> <summary>Answer</summary>
>
> Floors 61 to 69. With one phone, a break gives you no second chance. If you skipped floor 61 and broke the phone at 65, you could not tell whether 61, 62, 63, 64 or 65 is the lowest breaking floor.
>
> </details>

### The precise version

**Setting.** Floors are `1..n`. There is an unknown lowest breaking floor `p` in `1..n + 1`, where `n + 1` means no floor breaks the phone. A question `? f` is answered `break` when `f ≥ p` and `safe` otherwise. At most two replies may be `break`, and at most `x` questions may be asked, where `x` is the smallest integer with `x(x + 1)/2 ≥ n`.

**Method.**

1. Compute `x` with integers.
2. Set `lastSafe = 0` and `step = x`.
3. Drop from `min(n, lastSafe + step)`. On `safe`, move `lastSafe` there and reduce `step` by one. Repeat while `lastSafe < n`.
4. On the first `break`, walk from `lastSafe + 1` upwards, one floor at a time, until a floor breaks or the last one below the broken floor has survived.
5. The answer is the floor that broke, or the floor after the last safe one.

{{code: ADH-09/phones.teach.cpp region=solve}}

The variable `firstBreak` starts at `n + 1`. That makes "nothing broke" a normal case rather than a special one. Stress tests ran this program on a thousand random towers and on the hand-made cases. The pretend judge fails a run when a third phone is broken or when more than `x` drops are made.

A shorter form for contests:

{{code: ADH-09/phones.contest.cpp region=snippet}}

### Why it works

**In one breath.** After `j` safe big jumps, the gap still to walk is at most `x - j - 1` floors, so the total stays at most `x`.

**The argument.** Number the big jumps 1, 2, 3, and so on. Jump `j` moves up by `x - j + 1` floors. If it breaks at jump `j`, then `j` drops have been made. The floors that are still open below the broken floor number at most `x - j`, one less than the jump. The second phone needs at most that many drops, so the total is at most `j + (x - j) = x`. If no jump ever breaks, the jumps cover at least `n` floors because `x(x + 1)/2 ≥ n`. There are at most `x` of them. A jump cut off at `n` only makes the last gap smaller.

**Why this is the fewest.** Let `R(t)` be the most floors that `t` drops with two phones can settle. The first drop splits the problem. If it breaks, one phone and `t - 1` drops remain, which settle `t - 1` floors below. If it survives, two phones and `t - 1` drops settle `R(t - 1)` floors above. So `R(t) = (t - 1) + 1 + R(t - 1) = t + R(t - 1)`, which is `t(t + 1)/2`. Nothing can settle more, so for 100 floors, 14 drops are needed and 13 are not enough.

### What it costs

At most `x` questions, and `x` is about `√(2n)`. For 100 floors it is 14. For 5000 floors it is 100. For a million floors it is 1414, so this is a square-root method, not a logarithmic one. Time and memory are `O(x)` and `O(1)`.

### Example problem E1: more phones

> **Problem (interactive).** `n` floors, `k` phones. The judge prints `n` and `k`. You may ask `? f`, and the reply is `break` or `safe`. At most `k` replies may be `break`. Find the lowest breaking floor `p` (`n + 1` if none) using the fewest drops that always suffice.
>
> Limits: `1 ≤ n ≤ 100000`, `1 ≤ k ≤ 20`.

**What to try first.** Two phones gave a formula. Three phones do not give an obvious one. So compute the reach instead. Let `R(t, e)` be the number of floors that `t` drops with `e` phones can settle. The first drop again splits the problem, and the two sides add up:

`R(t, e) = R(t - 1, e - 1) + 1 + R(t - 1, e)`, with `R(0, e) = 0` and `R(t, 0) = 0`.

The three terms are the floors below the dropped floor, the dropped floor itself, and the floors above it. The smallest `t` with `R(t, k) ≥ n` is the budget. The table is computed, not typed:

{{trace: ADH-09/optimal.trace.md}}

The first table shows that two phones give the triangular numbers, and that unlimited phones give `2^t - 1`, the halving case. Three phones sit in between. The second table shows the price of having few phones: 1000 floors need only 10 drops with no limit, but 45 with two phones.

**The strategy is read off the table.** With `t` drops and `e` phones left, the next drop goes `R(t - 1, e - 1)` floors above the lowest open floor. That leaves below only what a break can still handle.

{{code: ADH-09/drops.teach.cpp region=solve}}

The table is small. It has at most as many rows as the budget, and every entry is capped at `n`, so nothing overflows. For one phone the number of rows is `n` itself, which is fine for `n ≤ 100000`.

**A version without the table.** `R(t, e)` also equals `C(t, 1) + C(t, 2) + ... + C(t, e)`, the number of ways to choose at most `e` of the `t` drops to be the breaking ones. The contest code computes that sum directly.

{{code: ADH-09/drops.contest.cpp region=snippet}}

**The check.** The pretend judge finds the budget independently from the binomial sum and fails a run that uses one drop more. The random inputs had `n` up to 3000 and `k` from 1 to 6.

### Example problem E2: the champion and the runner-up

> **Problem (interactive).** `n` players have different hidden strengths. You may ask `? i j`, and the reply is `>` if player `i` is stronger than player `j`, else `<`. Name the strongest and the second strongest with at most `n + ⌈log₂ n⌉ - 2` questions. `2 ≤ n ≤ 1000`.

**Naive plan.** Find the maximum with `n - 1` questions, remove it, and find the maximum again with `n - 2`. That is `2n - 3`. For `n = 1000` it is 1997, far above the limit of 1008.

**The observation.** Who can be second? Only someone who lost directly to the champion. Anyone else lost to a weaker player, so two people are stronger than them. A knockout cup where every match is between winners gives the champion only about `log₂ n` matches. So remember the list of each winner's victims, and run a second contest among the champion's victims.

{{trace: ADH-09/runnerup.trace.md}}

{{code: ADH-09/runnerup.teach.cpp region=solve}}

The first phase uses exactly `n - 1` questions. Every match eliminates one player, and one survivor remains. The champion plays at most `⌈log₂ n⌉` matches, so the second phase uses at most `⌈log₂ n⌉ - 1`. The total matches the limit. The contest version uses a queue, which keeps the matches balanced:

{{code: ADH-09/runnerup.contest.cpp region=snippet}}

**The lesson to carry.** A reply you have already paid for is information. The second phase costs little because the first phase recorded who beat whom. Questions you can answer from records are questions you never send.

### A design checklist

When a new problem gives a tight budget, work through these five questions in order.

1. **What is the information bound?** Count the answers that are still possible and the values a reply can take. See [[ADH-09.04]].
2. **How big is the budget compared with** `n`**?** About `log n` means halving. About `√n` means steps of size `√n` or a limited number of costly replies. About `n` means one question per item. About `n + log n` means a tournament with records.
3. **Which replies are expensive?** Sometimes only one kind of reply counts, such as a break. Then spend the cheap reply freely and the expensive one carefully.
4. **What can be deduced?** A sum, a count or a total often fixes the answer for one half.
5. **Is every branch equally long?** Write down the worst case of each reply. If one branch is much longer, shift the split.

> [!booknote]
> CP4 Book 2, section 9.31, treats interactive problems briefly and points at binary search and at a randomised first choice against a hostile host. Its footnote also reminds you to flush every line, which [[ADH-05.02]] covers. The designs above are our own examples.

### Where the picture breaks

> [!picture] Where the staircase stops helping
> The staircase shows the balancing, and nothing else.
>
> | The staircase suggests | What is true |
> |---|---|
> | you climb one step at a time | with many phones the split is found by a table, not by walking |
> | the budget is a feeling of effort | the judge counts it exactly, and one extra question fails |
> | a fall costs only time | a `break` removes a phone for good |
> | the floor sizes are all alike | in some problems questions have different costs, and then the split is weighted |

Where the picture breaks most is with many phones. There is no single staircase any more. Each drop splits the problem into two smaller games with different resources, and the table decides where.

### Mistakes and misconceptions

> [!watch] Halving with two phones
> Halve while two phones remain, then walk. On 100 floors the worst case is 51 drops, when the lowest breaking floor is 50. The first break at floor 50 leaves 49 floors for one phone.

> [!watch] A fixed step of √n
> Steps of 10 on 100 floors look sensible. The worst case is 19 drops, when the lowest breaking floor is 99, because the last walk is as long as the first.

> [!watch] Computing the budget with floating point
> For very large `n`, a `double` cannot hold `8n + 1` exactly, so a square-root formula can be off by one. Use the loop `while (x * (x + 1) / 2 < n) ++x;` with `long long` when `n` is large.

> [!watch] Forgetting the answer "no floor breaks it"
> The range of answers is `1..n + 1`. A program that assumes a break will happen prints a wrong number or walks past floor `n`.

> [!watch] Jumping past the top
> The jump `lastSafe + step` can exceed `n`. Cap it with `min(n, lastSafe + step)`. Asking floor 101 of a 100-floor tower is an illegal question, and a real judge answers it with `-1`.

> [!watch] Throwing away the records
> A second tournament among all players costs `n - 2` questions. Among the champion's victims it costs at most `⌈log₂ n⌉ - 1`. The records are what make the budget.

> [!watch] Designing for the average case
> The limit is a worst-case promise. A strategy that is fast on average but needs 51 drops in one case fails on that case, and a hostile judge will find it.

### Check yourself

**1. What is the two-phone budget for 36 floors, and for 37?**

<details class="answer">
<summary>Answer</summary>

8 and 9. `8 · 9 / 2 = 36` covers 36 floors exactly. One more floor needs `x = 9`.

</details>

**2. Where is the first drop for 36 floors, and the second if it survives?**

<details class="answer">
<summary>Answer</summary>

At floor 8, and then at floor 15. The budget is 8, and the step gets smaller by one each time.

</details>

**3. The drop at floor 15 breaks. How many drops can the walk need?**

<details class="answer">
<summary>Answer</summary>

Floors 9 to 14 are open, six of them. Two drops are spent, six more make 8 in all.

</details>

**4. Why does the runner-up search only look at the champion's victims?**

<details class="answer">
<summary>Answer</summary>

A player who lost to someone other than the champion has two stronger players: the one who beat them, and the champion. So they cannot be second.

</details>

**5. How many questions does the runner-up method use for 1024 players?**

<details class="answer">
<summary>Answer</summary>

At most 1032: 1023 matches for the winner, and 9 more among the ten who lost to them.

</details>

**6. With three phones and 10 drops, how many floors can be settled?**

<details class="answer">
<summary>Answer</summary>

175. That is `10 + 45 + 120`, the number of ways to choose one, two or three of the ten drops.

</details>

**7. A judge allows 45 drops for 1000 floors. What does that hint?**

<details class="answer">
<summary>Answer</summary>

45 is the two-phone budget, since `44 · 45 / 2 = 990` is too small and `45 · 46 / 2 = 1035` is enough. It hints at a square-root method with at most two expensive replies.

</details>

### Variants and extensions

- **Only one kind of reply costs.** A problem may allow many `safe` replies but few `break` replies, as here. It may also count only the questions with a particular answer in a game. The reach table with one extra index handles it.
- **Costs that differ by question.** If a question about floor `f` costs `f`, the split is no longer even. A small DP over intervals finds the best split.
- **The best champion with the minimum.** The largest and the smallest together need about `3n/2` comparisons, discussed in [[ADH-09.04]].
- In some tasks your own program is run twice and must pass itself a message: [[ADH-13.08]].

### What to practise next

- Solve the two-phone task for `n = 55` on paper, and check every branch against the budget.
- Change the rule so that a `safe` reply also wears a phone out after three of them. Which state must your reach table now keep?

### Quick recap

- Read the budget as a clue to the method.
- Make every branch equally long. For two phones that gives shrinking gaps `x, x - 1, ...`.
- Compute reach tables with `R(t, e) = R(t - 1, e - 1) + 1 + R(t - 1, e)`.
- Keep records so later questions are cheaper.
- Count the worst case, never the average.
