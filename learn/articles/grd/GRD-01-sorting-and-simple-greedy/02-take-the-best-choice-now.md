---
id: GRD-01.02
title: "Take the best choice now"
level: L2
hard: false
prereqs: [GRD-01.01]
cues: ["greedy", "greedy algorithm", "take the best choice now", "locally best", "never undo", "largest coin first", "best value per kilo", "fractional knapsack", "farthest reachable", "fewest refuels", "jump game", "greedy choice", "safe choice", "no backtracking", "one pass after sorting"]
---

### Choose the best-looking option, once, and move on

Many problems ask for the *best* way to do something: the fewest coins, the most value, the fewest stops. A complete search ([[SRC-01]]) tries every way and compares. A **greedy** method does something much cheaper. At each step it looks at what is available, takes the choice that looks best **right now**, and never goes back to change it.

That sounds reckless, and sometimes it is. A greedy rule is only right when the problem has a special property, and the property has to be argued, not hoped for. But when it holds, the payoff is large: the solution is a sort and a loop, often a dozen lines, and it runs in `n log n`.

This section shows the pattern on three problems where the greedy rule is correct: making change with ordinary coins, filling a bag with items you can cut, and walking along a trail with huts. The later sections explain *why* such rules work ([[GRD-01.06]]) and how to find out when they do not ([[GRD-01.07]]).

> [!picture]
> **Everyday picture: a hiker choosing where to sleep.** A trail is 140 kilometres long, with huts at some places. You can walk 40 kilometres in a day. Each evening you must sleep at a hut, or finish the trail. Your rule: *walk as far as you can today, and sleep at the farthest hut within reach.* You never reconsider yesterday's hut, and you never sleep at a nearer hut when a farther one is in reach.
>
> | On the trail | In the program |
> |---|---|
> | the day's walking limit, 40 km | `range` |
> | huts at known places | the `stations` array, sorted |
> | "the farthest hut within reach" | the **greedy choice** |
> | the hut you sleep at | the new `position` |
> | a night in a hut | one refuel, `count += 1` |
> | no hut ahead within reach | the answer is `-1` |

![A trail from 0 to 140 with huts at 10, 25, 40, 60, 70, 85 and 100. Arrows show day one reaching hut 40, day two reaching hut 70, day three reaching hut 100, and day four reaching the end at 140.](img/huts.svg)

### The idea in plain words

A greedy solution has three parts.

1. **Order the candidates** so the best-looking one comes first. This is usually a sort ([[GRD-01.01]]).
2. **Take a candidate if it is allowed.** Allowed means it fits the rules and the choices made so far.
3. **Never undo.** Once taken, a choice stays.

There is a fourth thing that is not code: **a reason** why the choice is safe. For the hiker, the reason is that any plan that sleeps at a nearer hut could sleep at the farther one instead and still be able to follow the rest of the plan, because from the farther hut you can reach at least as far. A rule with no such reason is a guess.

It helps to ask the question in the form: *after I take this choice, is what remains a smaller problem of the same kind?* For coins, after taking a coin you need to make a smaller amount. For the hiker, after sleeping at a hut you need to finish a shorter trail from there. When the remaining problem is the same kind and the choice was safe, a loop finishes the job.

### The precise version

The first helper gives change for `target` using the largest coin that still fits.

{{code: GRD-01/greedy.cpp region=fewest-coins}}

`coins` must be sorted from largest to smallest. For each coin the loop takes `target / coin` of it, which is as many as fit, and keeps the remainder. If `target` ends at 0 the answer is the number of coins. If not, the coins cannot make the amount, and the helper returns `-1`.

The second helper fills a bag that holds `capacity` kilos with items that can be **cut**. Each item has a weight and a value.

{{code: GRD-01/greedy.cpp region=fractional-bag}}

The sort puts items by **value per kilo**, highest first. The comparison `a.value * b.kilos > b.value * a.kilos` is the same as `a.value / a.kilos > b.value / b.kilos` but avoids division ([[GRD-01.05]] explains this trick). The loop takes all of an item, or the part that fits, until the bag is full.

The third helper is the hiker. It returns the fewest refuels, or `-1` if the trail cannot be done.

{{code: GRD-01/greedy.cpp region=fuel-stops}}

The outer loop runs while the end is out of reach: `position + range < road`. Inside, the pointer `i` walks over the sorted stations that are within reach, and `best` remembers the last one, which is the farthest. Each station is looked at once, so the whole loop is `n` steps after the sort. If the farthest station in reach is not beyond the current position, the hiker is stuck.

Here are the three helpers on small inputs, together with a check against slower methods:

{{trace: GRD-01/greedy.trace.md}}

The first table compares greedy with a table-based best answer for the coins `25 10 5 1`, and the sentence below it says they agree for **every** amount from 1 to 100. The second shows the bag with items `(10 kilos, value 60)`, `(20, 100)`, `(30, 120)` and room for 50 kilos: the order is by value per kilo `6, 5, 4`, the bag takes 10 + 20 + 20 kilos and the best value is `240`. The third shows the hiker: sleeping at 40, then 70, then 100, then walking out to 140, three refuels. The last line says the hut rule matched a search over all subsets of stations on 400 random roads.

### Example 1 · Making change

You owe 41 cents. The coins are `25 10 5 1`. The rule takes a 25 (16 left), then a 10 (6 left), then a 5 (1 left), then a 1. That is four coins, and no way of paying 41 uses fewer.

For `1, 5, 10, 25`, an optimal payment uses at most four pennies, one nickel and two dimes. Five pennies or two nickels can be exchanged for one coin, and three dimes can be replaced by a quarter and a nickel. Two dimes plus a nickel can also become one quarter. So coins smaller than a quarter total at most 24 cents. This forces as many quarters as possible. The same argument with pennies and nickels forces the remaining choices.

**Warning:** the rule is *not* right for every set of coins. With coins `1 3 4` and the amount 6, the rule takes `4 + 1 + 1`, three coins, while `3 + 3` uses two. [[SRC-01.07]] met this failure, and [[GRD-01.07]] shows how to find such cases quickly. For ordinary currencies the rule works. For an arbitrary coin set, check it, or use dynamic programming.

### Example 2 · A bag where items can be cut

A bag holds 50 kilos. The items are:

| item | kilos | value | value per kilo |
|---|---:|---:|---:|
| A | 10 | 60 | 6 |
| B | 20 | 100 | 5 |
| C | 30 | 120 | 4 |

Take A whole (10 kilos used, value 60), then B whole (30 kilos, value 160), then 20 kilos of C, which is two thirds of it (value 80). The total is 240.

The reason it is safe: every kilo of the bag holds some value. If a plan puts a kilo of C in the bag while some of A or B is left out, swap that kilo for a kilo of the leftover. The value rises or stays the same, because A and B are worth at least as much per kilo. Repeat until no better swap exists, and the bag is what greedy built.

**This depends on being allowed to cut items.** If the items must be taken whole, the same rule can fail badly, and [[GRD-01.07]] shows an example. The sentence "items can be cut" is what makes the greedy rule correct, so look for it in the statement.

### Example 3 · The hut walk

The trail has length 140, the range is 40, and the huts are at `10 25 40 60 70 85 100`. The hiker starts at 0, with a full day's walk.

- Day 1: huts within 40 are at 10, 25 and 40. The farthest is 40. Sleep there (1).
- Day 2: from 40, reach is 80. Huts at 60 and 70 are in reach. The farthest is 70. Sleep there (2).
- Day 3: from 70, reach is 110. Huts at 85 and 100. The farthest is 100. Sleep there (3).
- Day 4: from 100, reach is 140, which is the end. Finish.

The answer is three nights. A rule that stopped at every hut would use seven nights. A rule that stopped at the nearest hut each time would do the same. Only the farthest hut in reach uses the range fully.

Why the farthest hut is safe: suppose some plan sleeps at a hut `h` that is nearer than the farthest hut `f` in reach. Replace `h` by `f` in that plan. The next night's walk starts from `f`, which is further along, so the hiker can still reach every place the old plan reached. The number of nights has not changed. So there is a best plan that uses `f`, and greedy never loses anything by taking it.

If at some point no hut lies beyond the current position within reach, the hiker is stuck for good. No later choice can fix it, because every plan has to pass through that stretch. That is why returning `-1` there is correct.

> [!why]
> **Why a greedy rule can be correct.** A greedy rule is correct when two things hold. First, a **safe first choice**: there is always a best solution that contains the greedy choice. Second, **same-shaped remainder**: after the choice, what is left is a smaller problem of the same kind, so the argument can repeat. The first property is proved by an *exchange*: take any best solution, change it step by step until it contains the greedy choice, and show the quality did not get worse. Section [[GRD-01.06]] gives a one-sentence template for this proof.

### What it costs

Greedy solutions are fast because they do little work per choice.

| Problem | Work | Time |
|---|---|---|
| coins, `k` kinds | one division per coin | `k` after sorting |
| cuttable bag | one sort, one scan | `n log n` |
| hut walk | one sort, one scan with a moving pointer | `n log n` |

Details to watch:

- The bag value is a real number. Use `double` for a value like `240.5`, or keep fractions as two integers if the answer must be exact. The comparison key should still use integer multiplication.
- In the hut walk the sums `position + range` can reach twice the trail length. Use `long long` if the trail is up to `10⁹` or more ([[LNG-04.03]]).
- The sort is the main cost. After it, each loop touches each item once.
- Memory is the input plus a few variables.

### Where the picture breaks

The hiker is a good picture for the hut walk, but it hides several things:

- **The picture suggests greedy always wins.** It does not. The hiker's problem has a lucky property: farther is never worse. Other problems with an tempting best-now choice lack it.
- **A hiker sees the whole trail.** The program is told the huts in advance. If huts appeared only as you walked, the best rule might change.
- **The hiker's goal is one number, nights.** Many problems have two goals at once (cost and time). Then "best now" is not even defined.
- **The picture does not show the proof.** A good-looking rule must still be checked with an exchange argument or against a slow program.

### Common mistakes

> [!watch]
> **Believing the rule is right because it works on the sample.** Symptom: wrong answers on hidden tests, although the sample passes. Cause: samples are small and kind. Fix: compare the rule with a brute force on thousands of small random inputs ([[SRC-01.07]]).

> [!watch]
> **Using largest-first without a proof.** With `1, 3, 4`, greedy pays 6 with three coins while `3 + 3` uses two. Small tests can disprove the rule. To justify it for all amounts, prove the exchanges or use the bound in [[GRD-02.06]].

> [!watch]
> **Forgetting to sort before taking.** Symptom: the answer depends on the input order. Cause: the greedy rule takes "the best next item" but the array is not ordered by that measure. Fix: sort by the greedy key first.

> [!watch]
> **Walking to the nearest hut instead of the farthest.** Symptom: far too many refuels, or a false `-1`. Cause: the pointer stops at the first station in reach. Fix: keep advancing while the next station is still in reach, and use the last one.

> [!watch]
> **Not detecting a stuck state.** Symptom: an infinite loop. Cause: no station lies beyond the current position, and the code keeps trying. Fix: if the best station is not beyond `position`, print `-1` and stop.

> [!watch]
> **Using integer division for value per kilo.** Symptom: items with different ratios compare equal. Cause: `value / kilos` rounds down. Fix: compare `a.value * b.kilos` with `b.value * a.kilos`.

> [!watch]
> **Using the rule for cut items on whole ones.** Symptom: a bag for 10 kilos, one item of 6 kilos worth 30, and two of 5 kilos worth 20 each. By value per kilo you take the first and nothing else fits: 30. The two others give 40. Cause: the proof fills the rest of the bag with a **piece**. Fix: if items cannot be cut, use the knapsack table.

### Check yourself

1. **Q1:** What are the three parts of a greedy solution?

<details class="answer">
<summary>Show answer</summary>

Order the candidates by the greedy measure, take each one if it is allowed, and never undo a choice. A reason why the choice is safe is needed on top of these.

</details>

2. **Q2:** With coins `25 10 5 1`, how many coins does the greedy rule use for 63?

<details class="answer">
<summary>Show answer</summary>

`25 + 25 = 50`, then `10` gives 60, then three `1`s give 63. That is two 25s, one 10 and three 1s: six coins.

</details>

3. **Q3:** A bag holds 5 kilos. Items cut freely: `(2 kilos, value 10)`, `(4 kilos, value 12)`, `(1 kilo, value 3)`. What is the best value?

<details class="answer">
<summary>Show answer</summary>

Values per kilo are `5`, `3` and `3`. Take the first item whole (2 kilos, value 10). Then 3 kilos remain. The other two items both have ratio 3, so any mix of 3 kilos gives `9`. The total is `19`.

</details>

4. **Q4:** A trail is 30 long, the range is 10, and huts stand at `8, 12, 19, 21`. How many refuels, and where?

<details class="answer">
<summary>Show answer</summary>

From 0 the farthest hut within 10 is at 8. From 8, reach is 18, and the farthest hut in reach is 12. From 12, reach is 22: the huts at 19 and 21 are in reach, and the farthest is 21. From 21, reach is 31, which covers the end at 30. The stops are 8, 12 and 21: three refuels.

</details>

5. **Q5:** Why is "sleep at the nearest hut that gets you anywhere" a poor rule?

<details class="answer">
<summary>Show answer</summary>

A nearer hut leaves less reach for the next day, and the plan never gains by stopping early. Moving the stop to a farther hut keeps every later option, so the nearer stop can only cost nights, never save them.

</details>

6. **Q6:** The coins are 25, 10 and 1. How many coins does the greedy rule use for 30, and how many are enough?

<details class="answer">
<summary>Answer</summary>

Greedy takes 25 and five times 1: six coins. Three times 10 is enough. The rule that works for `25 10 5 1` fails as soon as the 5 is missing.

</details>

### Variants and extensions

- **Jumping along a line.** Each cell says how far you can jump. Fewest jumps to the end: keep the farthest reachable cell, and extend when you pass the current limit. It is the hut walk without station positions.
- **Making change with a limit on each coin.** The same rule can work when the coin set is "nice", but needs a check first.
- **Fractional knapsack.** With one capacity limit, positive weights and non-negative values proportional to the fraction taken, fill in decreasing order of value per unit weight.
- **Using a heap.** When the best candidate changes as you go, keep the candidates in a priority queue ([[LNG-17.06]]) and take the top each time.
- **Greedy with a proof sketch.** In a contest, say the exchange argument in one sentence in a comment. If you cannot, test with a brute force before submitting.
- **Greedy as a first answer.** When you do not know a solution, ask: "what would the greedy rule be, and what small case would break it?" Both answers are useful.

### What to practise next

- **Drill 1:** run the hut walk by hand with range 15 and huts at `5 11 18 22 29 35` on a trail of length 50. Write the night positions, or decide it is impossible.
- **Drill 2:** for coins `20 10 5 1`, write the greedy answer and the best answer for the amounts 1 to 40. Do they agree?
- **Drill 3:** implement the cuttable bag with `long long` weights and an integer-only comparison, then test it against a version that tries many fractions on small inputs ([[CON-03.07]]).

### Quick recap

- A greedy solution orders the candidates, takes each if allowed, and never undoes a choice.
- It is correct only when the best-looking choice is **safe** and the rest is a smaller problem of the same kind. Prove it, or test it.
- Coins `25 10 5 1`, a cuttable bag by value per kilo, and the hut walk by farthest reach are three standard cases that work.
- The same rules fail when the setting changes: coin sets such as `1 3 4`, or items that cannot be cut.
- After the sort, the loop is linear. Watch `long long` and the stuck state.
- Next: matching two sorted lists ([[GRD-01.03]]).
