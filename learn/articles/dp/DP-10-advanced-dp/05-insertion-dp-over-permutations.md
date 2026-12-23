---
id: DP-10.05
title: "Insertion DP over permutations"
level: L7
hard: false
prereqs: [DP-10.04]
cues: ["insertion DP", "relative rank", "permutation with up-down pattern", "prefix sums over ranks", "count permutations by comparisons"]
---

> [!story] The queue that grows at the end
> People come into a room one after another and join the end of a queue. A game is played: each newcomer has to be taller than the person in front, then smaller, then taller again. You know nothing about the heights, only the rule. In how many orders can `n` people stand?
>
> You cannot know whether the next person will be taller than **all** those present or only than some. But that does not matter. What counts is the **rank** of the last person among those present: the third smallest, the fifth smallest. The actual height is never needed.

### The picture: slide the others up

> [!picture] Rank in place of height
> A newcomer takes some rank. Everybody who is at least as tall slides up by one rank. Their order among themselves stays as it was.
>
> | In the room | In the program |
> |---|---|
> | the number of people present | the length of `dp` |
> | rank of the last person (from 0) | the index `j` |
> | the newcomer takes the rank `j` | all ranks from `j` on slide up by one |
> | "must be taller than the one in front" | the old rank was below `j` |
> | adding up all possible old ranks | `pre[j]` |

![Only the order so far matters.](img/insertion.svg)

### The idea in plain words

Let `dp[j]` be the number of orders of the present people in which the last one has the rank `j`. If a newcomer takes the rank `j` and must be taller, the person in front had one of the ranks `0 … j − 1`. If the newcomer must be smaller, the person in front had one of the ranks `j, j + 1, …`, and slides up. So each new value is a sum over a range of old ones.

### A tiny example by hand

The pattern `<>`:

{{trace: DP-10/insertion.trace.md}}

The sum of the last row is 2: the orders 1 3 2 and 2 3 1.

> [!pause] Predict first
> How many orders are there for the pattern `<<`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 1. Only 1 2 3.
>
> </details>

The rank says how many of the numbers placed so far are smaller than the last one. After the `<`, the last of two numbers must be the larger, so only rank 1 is possible. After the `>`, the new number must be below the old last one, so its rank is 0 or 1.

What does it mean to insert a new number at rank 0? All numbers from there on move up by one. The order `1 2` becomes `2 3`, and the new 1 follows: `2 3 1`. The comparisons between the old numbers stay as they were.

### The precise version

With `m` people present, `dp` has the entries `0 … m − 1`. For the next sign and the new rank `j` from 0 to `m`:

- `<`: `next[j] = dp[0] + … + dp[j − 1]`,
- `>`: `next[j] = dp[j] + … + dp[m − 1]`.

{{code: DP-10/insertion.teach.cpp region=solve}}

### Why it works

**Every order arises exactly once.** An order of `m + 1` people is determined by the order of the first `m` (in their mutual ranks) and the rank of the last one. And each combination is possible.

**The case `<`.** The person in front had the old rank `i` and the newcomer takes the rank `j`. If `i < j`, that person does not slide and stays below the newcomer. If `i ≥ j`, he or she slides to `i + 1 > j` and is taller. So "newcomer taller" means exactly `i < j`, and "newcomer smaller" means `i ≥ j`.

**Only the last rank counts,** since the next sign compares only with the last person.

**In one breath.** Relative ranks are all that a comparison can see.

**Check on the tiny example.** `[1]`, then `<`: `[0, 1]`, then `>`: `[1, 1, 0]` ✓.

### What it costs

With prefix sums, each entry costs `O(1)`: `O(n²)` in total. For `n = 3000` that is about 5 million steps. Without prefix sums it would be `O(n³)`.

### Example problem E1: the pattern of signs

> **Problem.** How many permutations of `1 … n` follow a given pattern of `<` and `>`? Modulo `10^9 + 7`.
>
> Limits in the local tests: `n ≤ 8`; in contests up to 3000.
>
> Example: `<<<<` gives 1.

**From first reading to a plan.** "Count permutations" and a condition between **neighbouring places**. (If the condition is between neighbouring **values**, or costs from differences, see [[DP-10.04]].)

**Testing.** All permutations for `n ≤ 8`.

{{code: DP-10/insertion.contest.cpp region=snippet}}

### A longer pattern by hand

`<><><`, six people:

| after the sign | ranks 0, 1, 2, … | sum |
|:---:|---|:---:|
| start | 1 | 1 |
| `<` | 0, 1 | 1 |
| `>` | 1, 1, 0 | 2 |
| `<` | 0, 1, 2, 2 | 5 |
| `>` | 5, 5, 4, 2, 0 | 16 |
| `<` | 0, 5, 10, 14, 16, 16 | 61 |

These are the **zigzag numbers** 1, 1, 2, 5, 16, 61, 272. Notice how the rows are built: alternately from the left and from the right, each time the running sum of the row above. Use them as a test.

**Read the table as a check.** The sum of each row is the number of orders for the pattern so far. A row after `<` never falls from left to right, and it begins with 0: nobody can be taller than somebody and have the lowest rank. A row after `>` never rises, and it ends with 0. If your program prints a row that breaks one of these rules, the limits of a sum are wrong.

### A second method: inclusion and exclusion

Suppose all signs were `<` or "don't care". Then the permutation consists of rising blocks. Blocks of the lengths `b_1, b_2, …` can be filled in `n!/(b_1!·b_2!·…)` ways. A sign `>` is "don't care" minus `<`. So let `g[i]` be the signed number for the first `i` people:

`g[i] = Σ over j < i of (−1)^(number of > signs strictly between j and i) · C(i, j) · g[j]`,

where `j` must be 0 or a place with the sign `>`. That is also `O(n²)`, but for special patterns it is faster: if the `>` signs stand only at multiples of `k`, there are only `n/k` places, and with a power series inverse it is `O(n log n)`.

> [!pause] Quick check
> With `<>` and this formula: compute `g[3]`. The sign `>` is after the second person.
>
> <details class="answer">
> <summary>Answer</summary>
>
> `g[2] = C(2,0) = 1`. `g[3] = C(3,2)·g[2] − C(3,0)·g[0] = 3 − 1 = 2` ✓.
>
> </details>

### Three widenings of the same idea

**Conditions with a distance.** "The newcomer must be at least 2 ranks above the person in front" cannot be decided from ranks among those present: later people can still come in between. So relative ranks work only for `<` and `>`. For real distances, use real values and a set, or the blocks from [[DP-10.04]].

**The last two people.** If the rule concerns three in a row, for example "nobody is smaller than both neighbours", it can often be written with signs: forbid `>` followed by `<`. Then add the last sign to the state: `dp[j][sign]`. That is `O(2n²)`. If the rule needs the ranks of two people, the state is a pair of ranks: `O(n³)` with prefix sums in two dimensions.

**Weights.** If a rise at the place `i` pays `w_i`, multiply the sum for `<` by `w_i`, or keep the best value with `max` in place of `+`. For the maximum, prefix maxima and suffix maxima take over the role of the prefix sums.

### The other kind of insertion: by size

So far the people came in the order of their **places**. Often it is better to let the values come in the order of **size** and put them into the row. If the largest so far is inserted into a row of `m`, there are `m + 1` places, and one can see at once what happens.

**Inversions.** The largest value in the place with `k` people behind it creates exactly `k` inversions. So `dp[m + 1][s] = Σ for k = 0 … m of dp[m][s − k]`: again a range sum. For `n = 4`, the numbers for 0 to 6 inversions are 1, 3, 5, 6, 5, 3, 1.

The table grows like this:

| people | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| 1 | 1 | | | | | | |
| 2 | 1 | 1 | | | | | |
| 3 | 1 | 2 | 2 | 1 | | | |
| 4 | 1 | 3 | 5 | 6 | 5 | 3 | 1 |

For instance, the 6 is `1 + 2 + 2 + 1`, a window of 4 entries in the row above. A window that slides is again a job for prefix sums, or for "add the new one, take away the old one". Each row is symmetric, since reading an order backwards turns `s` inversions into `m(m − 1)/2 − s`.

**Rises.** The largest value inserted into a rise keeps the number of rises. Anywhere else (except the front) it adds one. So `dp[m + 1][r] = (r + 1)·dp[m][r] + (m − r + 1)·dp[m][r − 1]`: the Eulerian numbers 1; 1, 1; 1, 4, 1; 1, 11, 11, 1.

**Records.** If values come in **falling** order, a new smallest value is a record from the left only if it is placed at the very front. So one of `m + 1` places makes a record, the others do not: the number of orders with `k` records follows from `dp[m + 1][k] = dp[m][k − 1] + m·dp[m][k]`.

**Cycles.** A new element either forms a cycle of its own or is inserted after one of the `m` present ones: the same recursion.

The question that leads to the right order: **in which order do the elements have to arrive so that a newcomer changes the wanted quantity in a simple way, and nothing that comes later destroys it?**

### Where the picture breaks

> [!picture] Where the queue differs
> In a real room, people have heights before they arrive.
>
> | The picture suggests | What is true |
> |---|---|
> | the newcomer's height is known | only its place among those present is chosen |
> | the ranks belong to persons | they change with each newcomer; "rank 2" is somebody else tomorrow |
> | the rank of all people must be stored | only that of the last one, because only that one is compared |
> | at the end the ranks are heights | yes: with all `n` people present, rank and value are the same |

### Mistakes and misconceptions

> [!watch] The state "last value" with real values
> `dp[used][last]` needs the set of the used values: `2^n`. The relative rank makes it unnecessary.

> [!watch] `pre[j + 1]` in place of `pre[j]` for `<`
> Then the old rank `j` is counted too. But that person slides up and is taller. For `<<` the program gives 5 in place of 1.

> [!watch] For `>` starting the sum at `j + 1`
> Then the person with the old rank `j` is missing. With `>` alone, the result is 0 in place of 1.

> [!watch] Overwriting the array during the calculation
> The pattern `<` has one order, `1 2`. The old row is `1`, and the new one should be `0 1`. In one array, the first place becomes 0, and then the second place reads this new 0 instead of the old 1. The answer is 0. Work with two rows, or finish the prefix sums first.

> [!watch] Mixing up signs and people
> A pattern with 3 signs belongs to 4 people. If you take the length of the string as the number of people, the last sign is never used, and `<>` gives 1 instead of 2. For the empty pattern there is one person and one order: 1.

> [!watch] Negative differences modulo `p`
> `pre[m]` and `pre[j]` are remainders, so `pre[m]` may be the smaller one. `3 − 5 = −2` then stays negative in C++, and the sum at the end has the wrong sign. Write `(pre[m] − pre[j] + p) % p`.

> [!watch] Using the method for a ring
> If the last person is also compared with the first, the rank of the first one must be in the state too: `O(n³)`.

### Check yourself

**1. Compute by hand.** The pattern `><<`?

<details class="answer">
<summary>Answer</summary>

`[1]`, `[1, 0]`, `[0, 1, 1]`, `[0, 0, 1, 2]`: 3.

</details>

**2. Predict.** What is the sum over all `2^(n−1)` patterns?

<details class="answer">
<summary>Answer</summary>

`n!`. Each permutation has exactly one pattern, so all patterns together count each permutation once.

</details>

**3. Compute by hand.** From the row 0, 1, 2, 2 and the sign `<`: the next row?

<details class="answer">
<summary>Answer</summary>

0, 0, 1, 3, 5: at each place, the sum of all entries before it.

</details>

**4. True or false.** The pattern and its mirror image with exchanged signs have the same number.

<details class="answer">
<summary>Answer</summary>

True. Read the order from back to front: each `<` becomes a `>` and the pattern is reversed.

</details>

**5. Find the bug.** A program for inversions adds over `k = 0 … m + 1`.

<details class="answer">
<summary>Answer</summary>

With `m` people present there are at most `m` people behind the newcomer. So `k` goes only to `m`.

</details>

**6. What changes if.** a "?" in the pattern means "no matter"?

<details class="answer">
<summary>Answer</summary>

`next[j]` is the sum of the whole old row, because the new element may be larger or smaller than the last one.

</details>

**7. Explain it back.** Why does somebody with the old rank `j` stand above the newcomer of the rank `j`?

<details class="answer">
<summary>Answer</summary>

The newcomer takes this rank, and everybody from there on slides up by one.

</details>

### Change one thing

The **last** person must be the tallest of all. Predict what is read off.

`dp[n − 1]` after the last step, not the sum: the last one has the highest rank. For `<><><` that is 16.

### Quick recap

- State: the rank of the last one among those present.
- `<`: sum of the ranks below `j`. `>`: sum from `j` on.
- `O(n²)` with prefix sums.
- Insert by size for inversions, rises, records and cycles.
- Tests: 1, 1, 2, 5, 16, 61 and the total `n!`.
