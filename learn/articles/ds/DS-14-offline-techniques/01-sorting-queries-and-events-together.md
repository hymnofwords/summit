---
id: DS-14.01
title: "Sorting queries and events together"
level: L6
hard: false
prereqs: [DS-09]
cues: ["offline queries", "sort queries by value", "sweep and Fenwick", "count at most x in a range", "answer in another order"]
---

> [!story] The postman sorts his letters
> A postman has 200 letters for one long street. He could deliver them in the order in which they were posted, and run up and down the street all day. Instead, he sorts them by house number at breakfast. Then he walks down the street once.
>
> He can do that because he knows all letters before he starts. The same is true for many problems. If all questions are known in advance, you may answer them in any order you like. You only have to print the answers in the old order at the end.

### The picture: one walk for houses and letters

> [!picture] Sorting by house number
> Two lists are sorted by the same key. Then one walk is enough for both.
>
> | For the postman | In the program |
> |---|---|
> | the houses, in order of their numbers | the values, sorted by size |
> | the letters, sorted by house number | the queries, sorted by their limit `x` |
> | the place where he stands | the present limit |
> | everything he has already passed | the values already put into the Fenwick tree |
> | the sender's name on the letter | the query's index `id`, for the output |

![Sort both sides by the same key and sweep once.](img/sorting.svg)

### The idea in plain words

"How many values between the places `l` and `r` are at most `x`?" has two conditions: one for the place, one for the value. A data structure that can handle both at once is heavy. But if you ask the questions in the order of growing `x`, the condition for the value disappears. Whatever is in the structure is small enough. What remains is "how many are between `l` and `r`?", and a Fenwick tree can do that.

### A tiny example by hand

The values 3 1 4 1 5, places from 1:

{{trace: DS-14/sorting.trace.md}}

For `x = 3`, the places 1, 2 and 4 are switched on. Between 1 and 4 there are three.

> [!pause] Predict first
> Why does nobody ever have to switch a place off?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The limits grow. A value that is at most 3 is also at most 5.
>
> </details>

### The precise version

1. Sort the places by their value, and the queries by `x`. Sort **indices**, so that the originals stay where they are.
2. For each query in this order: switch on all places with a value ≤ `x` that are still off.
3. The answer is `sum(r + 1) − sum(l)`: the number of places switched on between `l` and `r`.
4. Write it to `answer[id]`, not at the end of a list.

{{code: DS-14/sorting.teach.cpp region=solve}}

### Why it works

**What holds at each query.** At the moment a query with the limit `x` is answered, exactly the places with values ≤ `x` are switched on. The loop switches on all of them, and none with a larger value has been switched on, since all earlier limits were at most `x`.

**The order does not matter.** A query changes nothing. So its answer does not depend on when it is asked. This is the condition for everything in this topic. It fails if a later query depends on an earlier answer. Then the problem is **online**.

**In one breath.** Sorting turns one of the two conditions into time, and time passes by itself.

**Check on the tiny example.** `x = 1`: the places 2 and 4 hold a 1. Between 1 and 4: 2 ✓.

### What it costs

Sorting `O((n + q)·log)`, then one Fenwick step per place and two per query: `O((n + q)·log n)`. In a local run, 100,000 values and 100,000 queries took 0.017 seconds. A persistent tree ([[DS-13]]) or a merge sort tree ([[DS-10.04]]) answers the same questions online, but with much more memory or time.

### Example problem E1: at most x

> **Problem.** For each query `l r x` print how many of positions `l..r` hold a value at most `x`.
>
> Limits: `n, q ≤ 9` in the tests; `10^5` or more in contests.
>
> Example: a single value equal to `x` counts.

**From first reading to a plan.** All queries are read before the first output is due. There are two conditions. So sort by one of them.

**Testing.** The output was compared with a direct scan, with many equal values.

{{code: DS-14/sorting.contest.cpp region=snippet}}

### A second example with all steps

The values are 5 2 7 2 4 6. Four queries: A = (1 to 4, limit 4), B = (2 to 6, limit 6), C = (3 to 5, limit 1), D = (1 to 6, limit 2).

| query, by limit | newly switched on | on in all | answer |
|---|---|---|:---:|
| C, limit 1 | nothing | none | 0 |
| D, limit 2 | places 2, 4 | 2, 4 | 2 |
| A, limit 4 | place 5 | 2, 4, 5 | 2 |
| B, limit 6 | places 1, 6 | 1, 2, 4, 5, 6 | 4 |

Printed in the old order: 2, 4, 0, 2. The value 7 is never switched on, since no limit reaches it.

> [!pause] Quick check
> How do you get the number of values **between** `x` and `y` in a range?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Two queries: (at most `y`) minus (at most `x − 1`).
>
> </details>

### By which key do you sort?

You have the choice, and it decides how simple the rest becomes.

- **By the value or limit**, as here. The structure stores places.
- **By the right end `r`.** Go through the array from left to right and answer all queries that end here. The structure may forget everything to the right. This is the classic for "how many **different** values lie in the range?" ([[DS-10.03]]): keep only the last place of each value switched on.
- **By the left end, from right to left.** The mirror image. It is useful with "the next place at which …".
- **By a parameter such as `k` or a radius.** The structure only grows.

Try each key and ask: "What does the structure have to know at this moment? Does it only grow?" The best key is the one for which nothing has to be removed.

### Queries as events in a sweep

Split a query into two if one side has no limit. "How many points lie in the rectangle from `x1` to `x2` and `y1` to `y2`?" is (points with `x ≤ x2`) minus (points with `x < x1`), each with the condition on `y`. So each rectangle becomes two events: at `x1 − 1` with the sign minus and at `x2` with plus. The points are events as well. Sort everything by `x` and sweep once ([[DS-10.06]]).

**Equal keys need a rule.** With "at most `x`", the points at `x` must come before the query at `x`. With "smaller than `x`", after it. Put this rule into the sort: for equal `x`, first type 0 (points), then type 1 (queries). Forgetting it is the most frequent mistake here, and random tests with large numbers do not show it.

### The same idea with roads

"Each road has a height limit. Can a lorry with the height `h` drive from `a` to `b`?" Sort the roads by falling limit, and the questions by falling `h`. For each question, first unite all roads with a limit ≥ `h` in a DSU ([[DS-06]]). Then the answer is whether `a` and `b` are in the same group.

**In numbers.** The roads 1–2 with the limit 3, 2–3 with 5, 3–4 with 2, 1–4 with 4. The questions: (1, 3, height 4), (1, 3, height 3), (3, 4, height 4).

- Height 4: the roads 2–3 and 1–4 are in. 1 and 3: not connected. 3 and 4: not connected.
- Height 3: also 1–2. Now 1–2–3 is connected: yes.

The structure is another one, but the plan is the same: sort both, only add, answer in between. "How many vertices can the lorry reach?" costs nothing more: the DSU knows the size.

### Bringing the answers home

After sorting, the answers are in the wrong order. Three ways to bring them back:

1. Sort an array of indices, as in the code. Each `id` then points to its place.
2. Store the index within the query, as an additional field.
3. Buckets: for each `r`, a list of the query indices that end there. No sorting is needed: `O(n + q)`.

The third way is the shortest whenever the key is a small number such as a place in the array.

### Where the picture breaks

> [!picture] Where the postman differs
> A letter is delivered, and that is the end of it. A query may have several parts.
>
> | The picture suggests | What is true |
> |---|---|
> | each letter is delivered once | a rectangle query is split into two or four parts, which are added up |
> | the street has only one direction | you choose the direction; sometimes only one of them works |
> | new letters may arrive on the way | they may not: everything must be known at the start |
> | two letters for one house: any order | with equal keys, the order between data and query matters |

### Mistakes and misconceptions

> [!watch] Answers in the sorted order
> Printing at once gives 0, 2, 2, 4 in place of 2, 4, 0, 2. All values are right, all places are wrong.

> [!watch] The wrong rule for equal keys
> With `<` in place of `<=` in the loop, a value equal to `x` does not count. For one value 5 and the limit 5, the answer would be 0.

> [!watch] Sorting the values without their places
> From `3 1 4 1 5` you get `1 1 3 4 5`, and nobody knows any more where the 3 stood. "Switch on place 1" is then impossible. Sort pairs (value, place), or sort the indices by value.

> [!watch] Forced online
> Some problems encrypt the queries: the true `l` is `l xor lastAnswer`. Then this method cannot be used. Look for this sentence before you begin.

> [!watch] Updates between the queries
> If values change, time becomes a third condition. Then you need divide and conquer over time ([[DS-14.06]]).

> [!watch] A comparison with `<=`
> For two equal keys, `a <= b` and `b <= a` are both true. `std::sort` assumes that this cannot happen, and may run beyond the array. It crashes only for inputs with many equal keys. Use `<`, and decide ties with a second key.

> [!watch] Mixing 0-based and 1-based places
> `sum(i)` here means "the first `i` places". For the range from `l` to `r`, both included, it is `sum(r + 1) − sum(l)`.

### Check yourself

**1. Compute by hand.** The values 2 2 2, the query from 1 to 3 with the limit 1?

<details class="answer">
<summary>Answer</summary>

0. The limit 1 is below all values, so no place is switched on.

</details>

**2. Predict.** All queries have the same limit. What is left of the method?

<details class="answer">
<summary>Answer</summary>

One pass to switch on, then only range sums: a prefix sum would be enough.

</details>

**3. True or false.** The method needs the queries to be sorted by the caller.

<details class="answer">
<summary>Answer</summary>

False. The program reads all, sorts by itself and restores the order.

</details>

**4. Find the bug.** A program sorts the queries by `x`, but switches the places on in the order of the array while `a[next] <= x`.

<details class="answer">
<summary>Answer</summary>

The loop stops at the first large value, and small values behind it stay off. The values must be sorted too.

</details>

**5. What changes if.** the question is "the **sum** of the values at most `x` in the range"?

<details class="answer">
<summary>Answer</summary>

Add `a[i]` in place of 1. Everything else stays the same.

</details>

**6. Compute by hand.** For the roads above: which height is the largest for which 1 and 3 are connected?

<details class="answer">
<summary>Answer</summary>

3: the way 1–2–3 has the limits 3 and 5; the way 1–4–3 has 4 and 2.

</details>

**7. Explain it back.** Why does sorting remove one of the conditions?

<details class="answer">
<summary>Answer</summary>

If the limits grow, "at most `x`" means "already switched on". The structure does not have to check it any more.

</details>

### Change one thing

The query is now: "What is the **smallest value larger than** `x` in the range?" Predict the direction of the sweep.

Sort by falling `x`, and switch on the values larger than `x`. But a count is not enough: the smallest of the values switched on in the range is needed. The later a value is switched on, the smaller it is. So use a segment tree with the minimum: each place gets its value when it is switched on.

### Quick recap

- Offline: all queries are known, so the order is free.
- Sort data and queries by the same key; the structure only grows.
- Equal keys: decide who comes first.
- Save the index, and bring the answers home.
- The key can be the limit, the right end or a parameter.
