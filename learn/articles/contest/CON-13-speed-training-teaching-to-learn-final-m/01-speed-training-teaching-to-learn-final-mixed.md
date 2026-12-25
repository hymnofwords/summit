---
id: CON-13.01
title: "Speed, teaching and mixed practice"
level: L8
hard: true
prereqs: [ALG-04]
cues: ["speed training", "virtual contest", "teaching to learn", "mixed practice without tags", "contest problem order"]
---

> [!story] The last twenty minutes
> Someone can solve five of the six problems, and finishes three. The first half hour went into the hardest of the five, because it looked interesting. Then the easy ones had to be done in a hurry. Two careless mistakes, and the time was over.
>
> Nothing was missing in knowledge. What was missing were order, pace, and the ability to recognise a method without a label. This last section trains exactly that. It begins with a small, clean problem: **in which order should you work?**

### The picture: a shelf of minutes

> [!picture] Short ones first
> A contest is a shelf of fixed length. Many short things fit on it, or a few long ones.
>
> | In the contest | In the problem |
> |---|---|
> | the length of the contest | the limit |
> | a problem that you can solve | a job with a duration |
> | the minute in which it is accepted | its finishing time |
> | number of solved problems | counts first |
> | sum of the finishing minutes | the penalty, counts second |

![Short jobs delay the others least.](img/order.svg)

### The idea in plain words

If all problems are worth the same, take the **shortest first**. That way most of them fit. And each long one that stands at the front would make all later ones wait.

### A tiny example by hand

The limit is 10 minutes, and the problems need 7, 2 and 3.

{{trace: CON-13/order.trace.md}}

Two problems, finished at 2 and 5: penalty 7.

> [!pause] Predict first
> And if you begin with the 7?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Then 2 still fits (finished at 9), but 3 does not. Also two problems, but a penalty of `7 + 9 = 16`.
>
> </details>

### The precise version

Sort the durations in rising order. Take them as long as the running sum stays within the limit. The penalty is the sum of the running sums.

{{code: CON-13/order.teach.cpp region=solve}}

### Why it works

**The number.** Suppose some `k` problems fit. Replace each of them by one of the `k` shortest: the total does not grow. So the `k` shortest fit as well.

**The penalty.** Suppose a longer job stands directly before a shorter one. Exchange the two. Both together end at the same minute as before, so nothing changes for the others. But the first of the two is finished earlier. The sum falls. Repeat until everything is sorted ([[GRD-03]]).

**In one breath.** Short ones first: nobody waits longer than necessary.

**Check on the tiny example.** 2, then `2 + 3 = 5`, then `5 + 7 = 12 > 10` ✓.

### What it costs

`O(n·log n)` for sorting. In a contest, it costs about five minutes: the time to read all the problems and to estimate them.

### Example problem E1: the plan for the contest

> **Problem.** Given the minutes each problem needs and the contest length, print how many can be solved and the least penalty.
>
> Limits: `n ≤ 7`, limit `≤ 40` in the tests.
>
> Example: limit 10, needs 7 2 3 gives `2 7`.

**From first reading to a plan.** Two goals in a fixed order: first the number, then the penalty. Sort, then add up.

**Testing.** Compared with every order of the problems.

{{code: CON-13/order.contest.cpp region=snippet}}

### When points melt away

In some contests, each problem loses points with every minute, and at a different rate. Suppose you will solve all of them. In which order?

Compare two neighbours `A` and `B`. If `A` goes first, `B` waits for `time_A` and loses `time_A · rate_B` more. If `B` goes first, `A` loses `time_B · rate_A` more. So `A` goes first if

`time_A · rate_B < time_B · rate_A`.

In other words: sort by time divided by rate, but compare without dividing.

{{trace: CON-13/ratio.trace.md}}

{{code: CON-13/ratio.teach.cpp region=solve}}

**Two problems, two rules.** In the first, all problems are worth the same, and only time counts. In the second, the rate counts as well. If in addition each problem has its own value and not all fit, no sorting helps any more: that is a knapsack ([[DP-04]]).

In a real contest, your times are estimates, and some problems you will not solve at all. So the rule is a guide and not a law. What remains of it: **read everything, begin with the safe and short ones, and do not let a long one block the front.**

### Speed: where does the time go?

A timed solution has five parts: reading, idea, writing, testing, searching for mistakes. Each is trained differently. So measure first. For eight to ten problems, note the minute at which each part ends.

**An example.** The averages after a week: reading 3 minutes, idea 14, writing 9, testing and searching for mistakes 17. The person had wanted to learn more methods. The numbers say something else: the largest block is the last one. So a list of all mistakes is kept for a week: wrong border, wrong type, forgotten case, wrong formula. Half of them turn out to be borders in binary searches. The remedy: every morning one binary search from an empty file, always with the same invariant ([[SRC-01]]). Ten minutes a day, and the largest block shrinks.

The remedy is different for everybody. The way there is always the same: **measure, find the largest block, change one thing, measure again.**

| The largest block | What helps |
|---|---|
| reading | say the task in one sentence; limits and output format first, then the story |
| idea | many problems slightly **below** your limit, against the clock; hard ones separately, without a clock |
| writing | write standard parts from an empty file: DSU, segment tree, Dijkstra, power modulo `p` |
| testing | one own border case before every submission; prepare the frame for the stress test ([[CON-08]]) |
| searching for mistakes | after ten minutes, no more staring: brute force and small random inputs |

**The virtual contest.** An old contest, with the real length, without a pause, and with the statements unread before. Single problems do not train what matters here: the order, and the decision to leave a problem.

**When to leave a problem?** Fix the rule beforehand, while you are calm. For example: "If I have had no new thought for ten minutes, and there is an unread or shorter problem, I change." Leaving is not giving up. The notes stay on the paper, and with a second look one often finds the way in at once. What the rule prevents is the hour in which you stay only because you have already spent forty minutes.

> [!pause] Quick check
> A solver needs 4 minutes for reading, 6 for the idea, 25 for writing. Should they learn more methods?
>
> <details class="answer">
> <summary>Answer</summary>
>
> No. The largest block is writing: standard parts from an empty file, and a shorter plan on paper before typing.
>
> </details>

### Teaching in order to learn

Whoever explains a solution finds the holes in it. Say or write four things, in this order:

1. The task in your own words.
2. Why the obvious way is too slow.
3. The one observation, and **why it is true**.
4. The code, with the meaning of each variable.

Where you hesitate, your understanding ends. That is no disaster but a find: now you know what to look up.

**An example of the difference.** Weak: "You sort and then take them as long as it fits." Strong: "All problems are worth the same. If some `k` fit, the `k` shortest fit as well, since exchanging never makes the sum larger. So one only has to look at sorted prefixes." The second version contains the reason. It can be carried over to the next problem, while the first one cannot.

**How to do it.**

- Explain to somebody who does not know the method. If nobody is there, write.
- Begin with a tiny example, and only then the general rule.
- Let the other person attack: "And if two are equal? And with zero?"
- Write the explanation again after a week, without looking, and compare.
- Answer questions in forums, but only those which you can justify.

For everyday use, three lines per problem are enough: **the signal** in the statement, **the observation**, **the trap**.

### Mixed practice: without a label

If you practise ten problems on segment trees, you know before reading: segment tree. In the contest nobody tells you. The hardest step is missing in such practice: recognising **what it is**. So mix the topics and hide the labels. It feels harder, and you solve fewer. That is the point: what you practise now is the choice.

A good session: one problem from each of four or five areas, and never two of the same area in a row.

And this rule is once more a problem in itself. Given the letters of the topics, arrange them so that no two equal ones stand side by side, and as early in the alphabet as possible.

{{trace: CON-13/mix.trace.md}}

Why does this begin with `b` and not with `a`? With `a` first, `abbb` would be left over for four places. Three equal ones do not fit into four places without neighbours: at most two do. So the rule is: go through the letters in order, and take the first one for which the rest **can still be done**. The test: no letter may occur more often than half of the remaining places, rounded up. For the letter used last it is rounded down, since it cannot stand at the front.

{{code: CON-13/mix.teach.cpp region=solve}}

**Why is the test exact?** Between two equal letters there must be a gap, so more than `⌈m/2⌉` are impossible in `m` places. If no letter exceeds this, put the letters, sorted by frequency, first into the places 1, 3, 5, … and then into 2, 4, 6, …: equal ones never come to stand side by side. This scheme, "smallest solution, place by place, with a test of the rest", fits many problems.

### It goes on

After the last topic, the path does not end. A week that works:

| When | What |
|---|---|
| one day | a virtual or real contest |
| the day after | solve the first problem you did not manage, and write three lines |
| two days | mixed practice, 60 to 90 minutes |
| one day | one hard problem without a clock |
| each day, ten minutes | one standard part from an empty file, or an old mistake |
| one day | nothing at all |

Repeat failed problems after two weeks and after two months. If the rating stands still for a long time, first read the journal, and only then change the plan. It usually says whether ideas, pace or care are missing.

### Where the picture breaks

> [!picture] Where the shelf differs
> On a shelf, you know the size of each box. In a contest, you do not.
>
> | The picture suggests | What is true |
> |---|---|
> | the durations are known | they are estimates, and often too low |
> | all problems are worth the same | not in every contest; look at the points |
> | each one that is begun gets finished | some do not; then its time is lost |
> | the order is fixed at the beginning | with every new reading, it may be revised |
> | wrong attempts cost nothing | they cost a penalty, and calm |

### Mistakes and misconceptions

> [!watch] Durations added instead of finishing times
> The penalty for 2 and 3 minutes is `2 + 5 = 7` and not 5.

> [!watch] Practising only by topics
> In "graph week" you solve every graph problem. In the contest a graph problem comes without a label, and you do not see it. You have learned the methods, but not how to choose one. Mix the topics on at least one day a week, and write down your guess before you begin.

> [!watch] Looking at the solution after ten minutes
> The solution seems easy, and you feel you have learned it. A week later you cannot find the idea again, because you trained reading and not finding. Try honestly first, and write down what you tried. Then open only the first hint, close it, and go on yourself.

> [!watch] Copying a library part that you could not write yourself
> Your copied segment tree adds a value to a range. The problem wants "set the range to a value", and you do not know which line to change. The minutes go by, and the clock wins. Write each part once from memory, and change it once, before it goes into the library.

> [!watch] Training speed on problems that are far too hard
> You are rated 1500 and take a problem of 2200 with a clock of 30 minutes. After 30 minutes there is nothing, and the clock has taught you nothing: the idea was missing, not the speed. Train speed on problems that you would solve anyway, a little below your rating.

> [!watch] Explaining by reading the code aloud
> "Then I add one to `i`" tells the listener only what they can see. Say why: "everything left of `i` is finished, so I never look at it again". If you cannot give the reason, you have found the place that you do not understand yet yourself.

> [!watch] Changing everything after one bad contest
> One bad round may come from a hard problem set or from little sleep. If you change the plan, the language and the library at once, you never learn what helped. Look at the last five contests, find the mistake that appears most often, and change **one** thing.

### Check yourself

**1. Compute by hand.** Limit 6, needs 1, 2, 3.

<details class="answer">
<summary>Answer</summary>

All three: finished at 1, 3 and 6. The penalty is `1 + 3 + 6 = 10`.

</details>

**2. Compute by hand.** `A` needs 5 minutes and loses 2 points per minute, `B` needs 3 and loses 1. Who goes first?

<details class="answer">
<summary>Answer</summary>

`5·1 = 5 < 3·2 = 6`: `A`. Loss: `5·2 + 8·1 = 18`; the other way round `3·1 + 8·2 = 19`.

</details>

**3. Predict.** The letters aaabb: which arrangement comes out?

<details class="answer">
<summary>Answer</summary>

`ababa`. The three a's must stand at the first, third and fifth place.

</details>

**4. True or false.** Whoever begins with the longest can sometimes solve more problems.

<details class="answer">
<summary>Answer</summary>

False. If `k` fit in any order, the `k` shortest fit.

</details>

**5. Find the bug.** A program sorts in falling order and skips with `continue` what does not fit.

<details class="answer">
<summary>Answer</summary>

For the limit 10 and 9, 5, 4 it takes the 9 and then nothing more: one in place of two.

</details>

**6. What changes if.** each problem has a value of its own and nothing melts away?

<details class="answer">
<summary>Answer</summary>

A knapsack with the minutes as capacity. Sorting by value per minute is only an approximation.

</details>

**7. Explain it back.** Why is mixed practice better, although one solves fewer problems?

<details class="answer">
<summary>Answer</summary>

It trains choosing the method, and this step is missing if the topic is known beforehand.

</details>

### Change one thing

Each problem has a **deadline** by which it must be finished, and you want as many as possible. Predict whether "shortest first" is still right.

No. Sort by deadline, and take each one. If a deadline is missed, throw out the **longest** one taken so far. This needs a priority queue ([[GRD-03]]). The thought behind it is still the same: the fewer minutes used, the better for all later ones.

### Quick recap

- Equal values: shortest first; it gives the most problems and the least penalty.
- Melting points: compare `time_A·rate_B` with `time_B·rate_A`.
- Measure the five parts, and train the largest block.
- Explain with the reason, not with the code.
- Mix topics, so that recognising is trained too.
- Rules for leaving a problem are made before the contest.
