---
id: SRC-01.03
title: "Pairs and triples"
level: L2
hard: false
prereqs: [SRC-01.02]
cues: ["pairs and triples", "all pairs i < j", "all triples i < j < k", "nested loops", "each pair once", "ordered and unordered", "double counting", "n squared over two", "n cubed over six", "positions not values", "stop the inner loop early", "remember what came before"]
---

### The smallest searches you will write most often

Many easy problems ask about *two* things or *three* things taken from a list. *Do any two numbers add up to the target? How many pairs have a sum divisible by `k`? How many triples can be the sides of a triangle?* The first solution that comes to mind is a loop inside a loop, and for small `n` it is the right one.

Pairs and triples look easy, and that is where the mistakes come from. The same pair can be counted twice, a number can be paired with itself, a sum can overflow `int`, and a triple loop can be too slow by a factor of six when it need not be. This section gives the loop shapes that avoid all of them, and shows when a pair search needs a better idea.

> [!picture]
> **Everyday picture: the league fixtures.** Six teams play a league in which every team meets every other team once. The organiser draws a grid with the teams along the top and down the side. A cell is a match between its row team and its column team. The diagonal is a team against itself: no match. The cells below the diagonal repeat the cells above it, since *A against B* and *B against A* are the same match. So the organiser fills in only the cells above the diagonal, and there are 15 of them for six teams, not 36.
>
> | In the league | In the search |
> |---|---|
> | the grid of teams | the choices of `(i, j)` |
> | the diagonal | `i == j`: pairing a position with itself |
> | the cells below the diagonal | the same pair again, in the other order |
> | the cells above the diagonal | the loop `j` from `i + 1` to `n − 1` |
> | 15 matches for 6 teams | `n(n−1)/2` pairs |
> | three teams in one doubles match | a triple `i < j < k` |

![A six by six grid of teams. The cells above the diagonal, where the row is smaller than the column, are bright: 15 matches. The diagonal and the cells below are dim.](img/fixtures.svg)

### The idea in plain words

First decide what a "pair" means in the problem, because there are three possible meanings and they give three different loops.

| The problem says | The loops | Count for `n = 5` |
|---|---|---:|
| any `(i, j)`, equal allowed | `i` from 0, `j` from 0 | 25 |
| two *different* positions, order matters | `i` from 0, `j` from 0, skip `i == j` | 20 |
| two different positions, **a pair is a pair** | `i` from 0, `j` from `i + 1` | 10 |

Most problems that say *two numbers*, *a pair of elements* or *two different indices* with no mention of order want the **third** row: each unordered pair once. For triples it is the same idea with three loops, `i < j < k`, which gives each group of three exactly once.

Two more points to settle early.

- **Positions, not values.** Two equal numbers at different positions make a pair. If a list holds `5, 5, 5`, there are three pairs of positions even though all values are equal. Loop over positions.
- **A position cannot pair with itself.** Starting `j` at `i + 1` handles that automatically. Starting it at `i` would let `a[i] + a[i]` count as a pair.

### The precise version

The loops for pairs and triples:

{{code: SRC-01/pairs.cpp region=pairs}}

The inner loop starts at `i + 1`, so each pair `(i, j)` with `i < j` is visited once and no position pairs with itself. The test is `(a[i] + a[j]) % k == 0`. The sum of two `int` values below about a billion fits in `int`, but be careful when the values can reach the limit of `int`: use `long long` for the sum ([[LNG-04.03]]).

For triples, add a third loop:

{{code: SRC-01/pairs.cpp region=triangles}}

The triangle test needs *all three* inequalities, because the loop does not know which side is the longest. That is the price of not sorting. The sides are copied into `long long` before the sums are formed, which prevents overflow if the values are large.

Here is what the program prints about the loop shapes. Watch the counts:

{{trace: SRC-01/pairs.trace.md}}

Read the table. For `n = 5` the unrestricted double loop makes 25 visits, `i != j` makes 20, and `i < j` makes 10. For triples, `i < j < k` makes 10 against 125. At `n = 100` the triple loop with `i < j < k` makes 161,700 visits against a million, which is a factor of six. The same pair is never visited twice, and the cost is `n(n−1)/2` and `n(n−1)(n−2)/6`, as [[SRC-01.02]] counted.

The last line of the program checks the functions another way: it computes the number of **ordered** pairs and triples by loops over every position and divides by `2` and `6`. The two methods agree on 2,000 random arrays, which is a good test whenever you doubt your loop bounds.

### Example 1 · Counting each pair once

The array is `2 3 4 5 10`, and the question is how many pairs have a sum divisible by 3. Write all pairs `i < j`:

`2+3=5`, `2+4=6` ✔, `2+5=7`, `2+10=12` ✔, `3+4=7`, `3+5=8`, `3+10=13`, `4+5=9` ✔, `4+10=14`, `5+10=15` ✔.

Four pairs. The function returns 4 (the program asserts it). If the loops had started `j` at 0, the same pairs would be counted twice and the self-pairs would sneak in (`3 + 3 = 6` is divisible by 3), giving a wrong number that is not even a multiple of the right one. That is the usual shape of this bug: the output is *close* to right and cannot be fixed by a division.

When you are unsure about loop bounds, write out the list for `n = 4` by hand and compare it with what the loop visits.

### Example 2 · Triples, and stopping the inner loop early

For the triangle question, there is a way to avoid checking all three inequalities and to stop sooner. **Sort the array first.** Then for any triple `i < j < k` the sides satisfy `a[i] ≤ a[j] ≤ a[k]`, so the only inequality that can fail is `a[i] + a[j] > a[k]`. And as `k` grows, `a[k]` does not shrink, so if the check fails for some `k`, it fails for every larger `k`, and the inner loop can `break`:

{{code: SRC-01/pairs.cpp region=triangles-sorted}}

The program compares the two versions on random arrays of 20, 60 and 200 numbers up to 1000. They agree every time. The number of checks falls to roughly half of the triples, since for random numbers a good part of the triples fail early. A saving of two is nice and not dramatic. The point to take is the **pattern**: *sort so that one test is enough, and stop a loop as soon as the answer cannot change*. In some problems the early stop saves far more, and in the worst case (all values equal, so every triple succeeds) it saves nothing. So the budget must still be calculated on the full `n³/6`.

### Example 3 · When the pair loop is too slow: remember what came before

A pair search for `n = 2·10⁵` has `2·10¹⁰` candidates, and no loop trick saves it. The idea that does is to **fix one element and look for the other one directly**. If the question is *how many pairs add up to `T`*, then for each `x` there is exactly one partner value `T − x` to look for. A table of what has been seen so far gives the number of earlier partners at once:

{{code: SRC-01/snippets.cpp region=pair-lookup}}

The lookup happens *before* `x` is added to the table, so a position never pairs with itself, and each pair is counted when its later element arrives. This runs in about `n` table operations. The program checks it against the double loop on 500 random small arrays.

This is a first small example of a theme that runs through the whole article: **fix a part of the candidate and let the rest follow** ([[SRC-01.06]]). You will meet the table in [[LNG-17.05]]. For now, remember that the double loop is a tool for `n` up to a few thousand, and that a pair problem with larger `n` is asking for a lookup, a sort or a two-pointer scan.

> [!why]
> **Why** `j` **starts at** `i + 1`. Every unordered pair of positions has a smaller and a larger index. If the loops let `i` run over all positions and `j` run over only the positions *after* `i`, then each pair is generated exactly when `i` is its smaller index and `j` is its larger one, and no other time. The pair `(3, 7)` appears when `i = 3` and `j = 7`, and it cannot appear as `(7, 3)` because `j` never goes backwards. The same argument gives triples with `i < j < k`: each group of three has one smallest, one middle and one largest index, so it is visited once. Starting `j` at `i + 1` is a tiny rule that settles both the double counting and the self-pairing.

### What it costs

Pairs cost about `n²/2` steps and triples about `n³/6`. With a cheap test:

| `n` | pairs | triples |
|---:|---:|---:|
| 300 | 45,000 | 4.5 million |
| 1,000 | 500,000 | 166 million |
| 5,000 | 12.5 million | 2·10¹⁰ |

So for pairs the double loop works up to about `n = 10⁴` (the budget allows `n²/2 ≈ 5·10⁷`), and for triples up to about `n = 500` to `1000`, depending on how cheap the test is. Beyond that, use sorting, a table or two pointers.

The memory cost is small: you need the array and a few variables.

### Where the picture breaks

The league grid is right about counting, and it differs from a search in four ways:

- **Teams are distinct.** Values in an array are not. Two equal numbers are two different positions, which is easy to forget when thinking of "elements".
- **A match has no sum.** A pair in a program has a test, and the test may not be symmetric. If the problem treats `(i, j)` and `(j, i)` differently, then the unordered loop is wrong, and you need all ordered pairs.
- **Six teams are few.** At `n = 10⁵` a grid is far too big to fill. The grid picture suggests a table of all pairs, which is exactly what you cannot afford.
- **The organiser skips the diagonal because it is always empty.** In a program, a self-pair may be a legal candidate (for example, *two choices from the same list with replacement*). Read the statement.

### Common mistakes

> [!watch]
> `j` **starting at** `0` **or at** `i`. Symptom: the count is about double, or includes `a[i] + a[i]`. Cause: copying a loop from a problem with different rules. Fix: `j = i + 1` for unordered pairs of different positions.

> [!watch]
> `int` **for sums of two or three values.** Symptom: wrong answers when the values are near `10⁹`. Cause: two values of `10⁹` already add up to `2·10⁹`, near the limit of `int`, and three overflow. Fix: copy into `long long` before adding.

> [!watch]
> **Pairing values instead of positions.** Symptom: a pair of equal numbers is missed, or counted once. Cause: thinking of distinct values (a `set`). Fix: loop over positions, and treat equal numbers as different elements unless the statement says otherwise.

> [!watch]
> **Treating ordered and unordered as the same.** Symptom: the answer is exactly half or exactly double. Cause: using the `i < j` loop when `(i, j)` and `(j, i)` are different outcomes, or the other way round. Fix: read the statement for the word *ordered*, and check on `n = 3` by hand.

> [!watch]
> **Checking only some of the three triangle inequalities.** Symptom: triples that cannot form a triangle are counted. Cause: `a + b > c` tested for one arrangement only. Fix: test all three, or sort first and test the one that remains.

> [!watch]
> **Looking up before inserting.** Symptom: in the table version, a position pairs with itself, or the count is off by the number of elements equal to half the target. Cause: inserting `x` into the table before looking for `T − x`. Fix: look up first, insert after.

> [!watch]
> **Starting the third loop at** `j`. Symptom: for the list `2 4` and the sum 10 you find a triple, although there are only two numbers. Cause: with `k = j` the triple `2 4 4` uses the same position twice. Fix: each loop begins one behind the last: `j = i + 1`, `k = j + 1`.

### Check yourself

1. **Q1:** How many unordered pairs of different positions are there in a list of 8 numbers?

<details class="answer">
<summary>Show answer</summary>

Choose the first position in 8 ways and the second in 7 ways. This counts `(2, 5)` and `(5, 2)` separately. Each unordered pair appears twice, so the total is `8 · 7 / 2 = 28`.

</details>

2. **Q2:** The list is `5 5 5`. How many pairs of positions are there, and does it matter that the values are equal?

<details class="answer">
<summary>Show answer</summary>

Three pairs: `(0,1)`, `(0,2)`, `(1,2)`. The equal values do not matter, because positions are what we pair.

</details>

3. **Q3:** For sorted sides `x ≤ y ≤ z`, which triangle inequality is the only one that can fail?

<details class="answer">
<summary>Show answer</summary>

`x + y > z`. The other two hold automatically because `z` is the largest side.

</details>

4. **Q4:** With `n = 1000`, roughly how many triples does `i < j < k` visit, and does a cheap test fit one second?

<details class="answer">
<summary>Show answer</summary>

About `1000³ / 6 ≈ 1.7·10⁸` triples. That is over `10⁸`, so it is borderline: it needs a very cheap test or a better idea.

</details>

5. **Q5:** In the lookup method, why must `x` be added to the table after the lookup?

<details class="answer">
<summary>Show answer</summary>

Otherwise `x` could find itself as its own partner when `2x = T`, and the position would pair with itself.

</details>

6. **Q6:** How many triples `i < j < k` are there in a list of 5 numbers?

<details class="answer">
<summary>Answer</summary>

`5 · 4 · 3 / 6 = 10`. You divide by 6, because each group of three could be chosen in `3! = 6` orders.

</details>

### Variants and extensions

- **Pairs with a condition on the difference or product.** The same loop, a different test.
- **Pairs from two different lists.** Two full loops, `i` over one list and `j` over the other, with no ordering rule.
- **Closest pair.** Sort and look at neighbours, which turns `n²` into `n log n` (a later topic).
- **Triples by fixing the middle.** For each middle position, count the left and right partners with a table or two pointers.
- **Four of a kind.** Four nested loops are `n⁴/24`. For `n = 100` that is 4 million, fine, and for `n = 1000` far too many.
- **Pairs on a grid.** Pairs of cells use `(row, column)` for each cell, so each cell is two loop variables ([[LNG-08.01]]).

### What to practise next

- **Drill 1:** write the pair loop, the ordered version and the divide-by-two check, and run all three on random arrays as the program does.
- **Drill 2:** for a list of 12 numbers, count the triples with `a + b = c` (as positions, not values) in two ways: a triple loop, and a pair loop with a lookup for the third.
- **Drill 3:** time the triangle search on `n = 300, 500, 800` arrays of equal values, which is the worst case for the early stop.

### Quick recap

- Decide what a pair means: any, different, or different and unordered. Most problems want the last.
- For each unordered pair, `i` goes over all positions and `j` starts at `i + 1`. Triples add `k` from `j + 1`.
- Count positions, not values, and cast to `long long` before adding.
- Check the loops against an ordered version divided by `2` or `6`.
- Sort to make one test enough, and break the inner loop when the answer cannot change.
- For large `n`, fix one element and look the partner up instead of looping.
