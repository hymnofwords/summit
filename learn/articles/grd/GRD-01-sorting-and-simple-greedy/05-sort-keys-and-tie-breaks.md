---
id: GRD-01.05
title: "Sort keys and tie-breaks"
level: L2
hard: false
prereqs: [GRD-01.04]
cues: ["sort key", "choose the key", "tie-break", "tie breaking", "ratio key", "compare fractions without division", "cross multiplication", "shortest job first", "weighted completion time", "earliest deadline first", "sort by two keys", "deterministic order", "index sort", "stable order", "comparator for greedy"]
---

### The whole greedy rule lives in the comparator

In the last three sections the sort was almost a detail. The real work was choosing *what to sort by*. Dogs by size. Items by value per kilo. Huts by position. Once the key is right, the rest is a loop.

This section is about that choice. For many scheduling and selection problems, the greedy solution is exactly one sentence: "sort the items by **this** key, then process them in order". Getting the key right is the whole problem. A wrong key gives wrong answers that look reasonable on small samples.

We look at three keys on the same family of jobs: the **time** alone, the **ratio** of time to weight, and the **deadline**. Then we look at ties, because equal keys are where a sort stops deciding and your code must start.

> [!picture]
> **Everyday picture: filing name cards.** A box of name cards must be filed in order. First by surname. Two cards with the same surname are filed by first name. Two cards with both names equal are filed by the order they arrived. Each rule is consulted only if the earlier rules did not decide.
>
> | In the card box | In the program |
> |---|---|
> | the surname | the first key |
> | the first name | the second key, the tie-break |
> | the arrival order | the final tie-break, the original index |
> | "consult the next rule only on a tie" | the comparator's chain of `if` statements |
> | a card that goes before another | the comparator returns `true` |
> | two cards that are fully equal | the comparator returns `false` both ways |

![A table of six name cards sorted by surname, then first name, then position in the input. Two cards with surname Ames and first name Zoe are highlighted; their input positions 2 and 4 decide their order. Notes say that the first name decides ties in surname, and the input place decides when both are equal.](img/cards2.svg)

### The idea in plain words

A greedy rule is a promise: "the item that goes first is the one that is best to do first." The sort key is the number that measures "best to do first".

- **For total waiting time**, the best job to do first is the **shortest**, because every job after it waits for it.
- **For weighted waiting time**, a long job can still go first if it is very important. What matters is the **time per unit of weight**.
- **For the smallest worst lateness**, do the job with the earliest deadline first. This goal cares about the single most delayed job.

The key is not a guess. For each goal there is a short argument (the exchange of [[GRD-01.06]]) that shows which key is right. For now, take the three keys as facts that were checked against brute force.

After the key comes the **tie-break**. If two items have equal keys, the sort may put them in either order. For the *cost* this often does not matter. For the *output* it does: if you print the order, a checker may expect one specific answer. Add rules until the order is completely decided. The last rule is usually the original index, because it is always different for two items.

### The precise version

The first function runs jobs one after another and adds up every job's finishing time. Each job's "waiting cost" is the moment it finishes.

{{code: GRD-01/keys.cpp region=total-waiting}}

Sorting the durations in increasing order puts the shortest job first. The variable `clock` is the time at which the current job ends, and `total` is the sum of all those moments.

The second function adds a **weight** to each job. A job with a larger weight hurts more for every minute it waits. The cost is the sum of `weight × finishing time`.

{{code: GRD-01/keys.cpp region=weighted-completion}}

The key is `time / weight`, smallest first. To compare two jobs without division, the comparator checks `a.time * b.weight < b.time * a.weight`. This is the same test as `a.time / a.weight < b.time / b.weight` when both weights are positive, but it uses only integers. The idea is shown on its own here:

{{code: GRD-01/snippets.cpp region=compare-fractions}}

For values near `10⁹` the product can pass 32 bits, so the function takes `long long`.

When two jobs have the same ratio, the comparator in `weightedCost` says neither goes first. That is fine for the cost, which does not change. If you print the order, you need an extra rule, shown here with the index as the last key:

{{code: GRD-01/snippets.cpp region=two-keys}}

The function sorts a vector of **indices**, not the items. The comparator reads the pair data through the index. First key: smaller `first` goes first. Second key: for equal `first`, the *larger* `second` goes first. Third key: the smaller original index. Since the last rule is never a tie, the order is fully decided and does not depend on the sort routine.

The trace has the three runs. The first compares three orders of the durations `8 3 5 2`; the second has the weighted jobs; the third has the deadlines:

{{trace: GRD-01/keys.trace.md}}

In the first table, shortest first gives finishing times `2 5 10 18` and total 35. The order as given gives total 53. Longest first gives 55. A search over all 24 orders found 35 as the best. The second part lists four jobs `(time, weight)`: `(4,1) (2,3) (6,2) (3,3)`. Their ratios are `4.00 0.67 3.00 1.00`. The cost by ratio is 58 and by time alone is 60: the better key wins. The program confirmed the ratio rule against all orders on 300 random cases. The last part has jobs with deadlines, and says that earliest-deadline-first matched the best of all orders on 300 random cases.

### Example 1 · Shortest job first

The durations are `8 3 5 2`. If the jobs run in the order given, they finish at `8, 11, 16, 18`. The total is 53. If the shortest runs first, they finish at `2, 5, 10, 18` and the total is 35.

The last job always finishes at 18, the sum of all durations. What changes is how many jobs have to wait for each long job. A long job at the *front* delays everyone. A long job at the *back* delays nobody. Putting the short ones first makes the earlier finishing times small.

When every job has the same positive weight, sorting by duration minimises the total weighted finishing time. If weights differ, duration alone can give the wrong order. The next example shows why.

### Example 2 · A ratio key

The jobs have `(time, weight)`: `(4,1) (2,3) (6,2) (3,3)`.

Think of the weight as "cost per minute of waiting". A job `(2,3)` is short and costly to delay, so it should go early. A job `(4,1)` is long and cheap to delay, so it can go late. The ratio `time / weight` combines the two:

| job | time / weight |
|---|---:|
| (4,1) | 4.00 |
| (2,3) | 0.67 |
| (6,2) | 3.00 |
| (3,3) | 1.00 |

Smallest ratio first gives the order `(2,3) (3,3) (6,2) (4,1)`. The finishing times are `2, 5, 11, 15`, and the cost is `3·2 + 3·5 + 2·11 + 1·15 = 6 + 15 + 22 + 15 = 58`.

Sorting by time alone gives `(2,3) (3,3) (4,1) (6,2)`, finishing at `2, 5, 9, 15`, with cost `6 + 15 + 9 + 30 = 60`. It is worse, because the job `(6,2)` was delayed behind the cheap `(4,1)`.

So "shortest first" is not always right. The key depends on the goal, and with weights it is the ratio. [[GRD-01.06]] proves it in one paragraph.

### Example 3 · Ties and exact comparisons

Two jobs `(2, 4)` and `(3, 6)` both have the ratio `0.5`. In floating point, `2.0 / 4` and `3.0 / 6` are both exactly `0.5`, but for other pairs a division can differ in the last bit from the equal value it should match, and a comparison like `a < b` can then give a wrong order or a wrong tie. The cross-multiplied test avoids this: `2 · 6 = 12` and `3 · 4 = 12` compare equal, exactly.

If the output must list the order, use a total order. Break the tie with the job's original number, smaller first. The solution then prints one specific order, the same on every run.

Why it matters for judging: a solution can have the right cost and still be rejected if the statement says "print the order, and among equal answers the one with the smaller numbers first". Always read how ties are decided. When the statement says "any valid answer", a checker accepts any tie order, and you can skip the extra rule.

> [!why]
> **Why a comparator must be a strict weak order.** A sort needs a consistent answer to "does `a` go before `b`?". If both `comp(a,b)` and `comp(b,a)` can be true, or the answers are not transitive, the sort can loop or crash ([[LNG-15.04]]). Cross-multiplied keys are safe if all weights are positive. A tie-break chain that ends with the unique index is safe too. A wrong comparator, such as `<=`, is not, and the failure may appear only on large inputs.

### What it costs

The sort is `n log n`, and each comparison costs a few multiplications.

| Choice | Per comparison | Notes |
|---|---|---|
| a single integer key | 1 comparison | fastest |
| ratio by cross-multiplication | 2 multiplications | exact with integers |
| ratio by `double` | 1 division each | rounding risk |
| key chain with the index | up to 3 comparisons | fully decided order |

Check the size of the products. With `time` and `weight` up to `10⁴`, the products are up to `10⁸`, safe in `int`, but use `long long` anyway. With values up to `10⁹`, the products reach `10¹⁸`, which fits `long long` but nothing smaller. The total cost can be larger than any single product: with `n = 2 · 10⁵` jobs, times and weights up to `10⁴`, the cost can reach about `4 · 10¹⁸`. That still fits `long long`, but not by much. Estimate before you pick the type ([[LNG-04.03]]).

Memory is the vector of jobs, plus the index vector if you sort by index.

### Where the picture breaks

- **Name cards have a fixed order of rules.** A greedy problem does not tell you the key. You derive it from the goal, and a different goal means a different key.
- **Cards do not need a proof.** An alphabet is the same for everyone. A greedy key must be justified, otherwise it may fail on a case you did not try.
- **Real name cards rarely tie fully.** In a program, equal keys are common, and the tie rule can change the output.
- **The box is sorted once.** In some problems the best key changes as jobs are done. Then a priority queue, not a one-time sort, is needed.
- **The picture has no numbers.** Real keys such as ratios can overflow or lose precision. The way you compute the key is part of the solution.

### Common mistakes

> [!watch]
> **Sorting by time alone when jobs have weights.** Symptom: a cost slightly above the best on some tests. Cause: the key ignores the weight. Fix: sort by `time / weight`, via cross-multiplication.

> [!watch]
> **Comparing ratios with integer division.** Symptom: jobs with the ratios `1/2` and `1/3` count as equal, and their order depends on chance. Cause: `time / weight` rounds down, and both become 0. Fix: multiply across. `1 * 3 > 1 * 2`, so the first ratio is larger. Use `long long` for the products.

> [!watch]
> **Comparing ratios with doubles and trusting** `==`. Symptom: a tie rule is used although there is no tie. Cause: a `double` has about 16 digits. The ratios `999999999 / 1000000000` and `999999998 / 999999999` are different, but as doubles they are equal. Fix: multiply across in `long long`, `t1 * w2` against `t2 * w1`.

> [!watch]
> **A comparator using** `<=`. Symptom: a crash or an infinite loop on inputs with equal keys. Cause: an invalid strict weak order. Fix: use `<` and add a real tie-break.

> [!watch]
> **Leaving ties undecided when the order is printed.** Symptom: correct cost, wrong answer on the judge. Cause: the statement asks for a specific order among equals. Fix: add the original index as the last key.

> [!watch]
> **Overflowing the cost.** Symptom: a negative or small answer on large tests. Cause: the cost is stored in `int`. Fix: `long long` for the clock and the cost.

> [!watch]
> **Sorting the two lists separately.** Symptom: jobs with the times `4 1` and the weights `7 2` become times `1 4` and weights `2 7`. Here that looks right, but with weights `2 7` the time 1 suddenly gets the weight 2. Cause: a job is a pair, and the pairs were torn apart. Fix: sort a list of structs or pairs.

### Check yourself

1. **Q1:** Durations `4 1 3`. What is the total of the finishing times if the shortest goes first?

<details class="answer">
<summary>Show answer</summary>

Order `1 3 4`. Finishing times `1, 4, 8`. Total `13`.

</details>

2. **Q2:** Jobs `(time, weight)`: `(2,1)` and `(1,1)`. Which goes first by time/weight, and what is the cost?

<details class="answer">
<summary>Show answer</summary>

Ratios `2` and `1`, so `(1,1)` goes first. Finishing times `1` and `3`. Cost `1·1 + 1·3 = 4`.

</details>

3. **Q3:** Why is `a.time * b.weight < b.time * a.weight` a good comparator for "smaller ratio first"?

<details class="answer">
<summary>Show answer</summary>

Dividing both sides of the test by `a.weight * b.weight`, which is positive, gives `a.time / a.weight < b.time / b.weight`. The cross-multiplied form uses integers only, so there is no rounding.

</details>

4. **Q4:** Two jobs have equal ratios and the statement asks for the order with ties by smaller original number. What is the comparator's last rule?

<details class="answer">
<summary>Show answer</summary>

`return a_index < b_index;` after the ratio test finds equality. The index is always different for two jobs, so no tie remains.

</details>

5. **Q5:** Times and weights are up to `10⁹` and `n` is `2 · 10⁵`. Can the cost be stored in `long long`?

<details class="answer">
<summary>Show answer</summary>

No. A single term can be `10⁹ × (finishing time)`, and a finishing time can reach `2 · 10¹⁴`, so one term reaches `2 · 10²³`. That is far beyond `long long`. With these limits you would need a wider type or a different output. The statement usually keeps the numbers smaller, so check the limits before choosing.

</details>

6. **Q6:** Write the comparator for "highest score first, and for equal scores the names in alphabetical order".

<details class="answer">
<summary>Answer</summary>

`if (a.score != b.score) return a.score > b.score; return a.name < b.name;` The second line is reached only for equal scores.

</details>

### Variants and extensions

- **Sort by deadline.** To keep the worst lateness small, sort by deadline ([[GRD-01.06]] proves it).
- **Sort by end time.** For choosing the most non-overlapping events, sort by finishing time, not by start or by length.
- **Sort by a derived key.** The key may be computed, for example `value - cost` or `size / price`. Compute it once, or compare exactly.
- **Sort indices, not items.** When many arrays describe the same item, sort the index and read the arrays through it.
- **Sort in descending order.** Reverse the comparator, or sort a negated key. Remember that descending order needs a strict test as well.
- **Lexicographic keys.** Strings, pairs and tuples compare by chains of rules, exactly like the name cards.

### What to practise next

- **Drill 1:** for jobs `(3,2) (1,1) (4,4) (2,1)` compute the ratios, write the best order and the cost. Then write the cost of sorting by time alone.
- **Drill 2:** write the comparator for "larger `second` first, then smaller index" on pairs, and check it on `{(2,5), (1,1), (2,9), (1,1), (2,5)}` by hand.
- **Drill 3:** test the ratio rule against a brute force over all orders for 1,000 random small inputs. Then replace the ratio with `time` alone and find the smallest failing input ([[CON-03.07]]).

### Quick recap

- Match the key to the goal. Use duration for total waiting, duration divided by positive weight for weighted waiting, and deadline for maximum lateness.
- Compare ratios with positive denominators by cross-multiplying. Check that both products fit. Widen a factor before multiplying if needed.
- A tie-break chain, ending with the original index, gives a fully decided order. Use it when the output prints the order.
- A comparator must be a strict weak order: `<`, never `<=`.
- Estimate the size of the cost before choosing the type.
- The next section proves in a sentence why these keys are right.
