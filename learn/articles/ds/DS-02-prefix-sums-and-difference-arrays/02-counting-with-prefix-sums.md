---
id: DS-02.02
title: "Counting with prefix sums"
level: L2
hard: false
prereqs: [DS-02.01]
cues: ["prefix count", "count in a range", "count of a property", "mark array", "0/1 array", "letter counts in a range", "26 prefix arrays", "running balance", "lowest balance", "first time below zero", "first position reaching a target", "binary search on prefix sums", "all equal in a range", "number of changes", "count of primes in a range", "predicate prefix"]
---

### Counting is adding ones

A road camera counts the cars that pass. The traffic office wants to know, for many stretches of the day, how many **red** cars passed. A person could re-watch the film for each question, but there is a faster way: let the camera click only when a red car passes, and read its counter at the start and end of the stretch. The difference is the number of red cars in between.

That is the prefix sum of [[DS-02.01]] applied to **marks**. Instead of the values themselves, write 1 for every element that has the property and 0 for every element that does not. The prefix sum of these marks, `C[i]`, is the number of elements among the first `i` that have the property. The number of such elements in a range `[l, r)` is `C[r] − C[l]`, found in `O(1)` after one pass.

Almost any yes-or-no question about a single element can be counted this way: is it even, is it a vowel, is it a prime, is it larger than 100, does it equal 7, does it differ from its left neighbour. Once the property is a mark, the machinery is the same. This section shows five uses: counting a property, counting letters with a table per letter, testing whether a range is all equal, following a running balance, and finding the first moment a total reaches a target.

> [!picture]
> **Everyday picture: a road camera that clicks only for red cars.** Cars pass one after another. A camera by the road keeps a counter. It clicks for every red car and ignores the others. At any moment the counter shows how many red cars have passed since the morning. To count the red cars in a stretch of the day, subtract the reading at the start from the reading at the end.
>
> | At the roadside | In the program |
> |---|---|
> | a car passing | the element `a[i]` |
> | the camera's test for "red" | the property, as a function giving 0 or 1 |
> | the counter reading after `i` cars | `C[i]` |
> | red cars between two moments | `C[r] − C[l]` |
> | a second camera for blue cars | a second prefix table |
> | one camera for each of 26 colours | one table per letter |

![Ten cars numbered 12, 7, 18, 5, 20, 3, 15, 8, 6 and 14 with the even ones highlighted. Below, the counter readings 0, 1, 1, 2, 2, 3, 3, 3, 4, 5 and 6. The even cars among cars 2 to 6 number the reading at 7 minus the reading at 2, which is 3 minus 1, so 2.](img/camera.svg)

### The idea in plain words

**Prefix counts.** Pick a property `has(x)`. Define `C[0] = 0` and `C[i + 1] = C[i] + (has(a[i]) ? 1 : 0)`. The number of elements with the property in `[l, r)` is `C[r] − C[l]`. The total for the whole array is `C[n]`.

**One table per class.** When the property has many possible answers (the 26 letters of the alphabet, the digits 0 to 9), keep one table per class: `L[c][i]` is the number of occurrences of letter `c` among the first `i` characters. A query asks for one letter and one range, and costs two reads. The memory is `26 · (n + 1)` integers.

**Is a range all equal?** Count the **changes**: the positions `j` where `a[j] ≠ a[j − 1]`. A range `[l, r)` is a single run when none of the changes lies strictly inside it, that is, at positions `l + 1 … r − 1`. So the number of changes there, found with a prefix table of changes, must be 0.

**A running balance.** Moves such as deposits and withdrawals form a list. The balance after `k` moves is the prefix sum `P[k]`. Many questions are about this walk: the lowest balance ever, the first moment the balance falls below zero, how often it returns to exactly zero. None needs a second table; one pass that keeps the running sum answers them.

**The first time a total reaches a target.** If all values are non-negative, the prefix sums never decrease, so `P` is sorted. The first position `k` with `P[k] ≥ T` is found by binary search on `P`, in `O(log n)` ([[SRC-03]]). With negative values, `P` is not sorted and binary search fails.

**Counting something else.** The same idea counts multiples of a number, primes (mark by a sieve first), digits equal to 7, positions where a pattern starts. Whatever you can compute per element in `O(1)` becomes a mark, and a table turns every range question into a subtraction.

### The precise version

A prefix table for any property:

{{code: DS-02/counting.cpp region=prefix-count}}

The function `prefixCount` takes the property as a function, so the same code counts evens, primes or anything else. `countIn` subtracts two entries.

One table per letter:

{{code: DS-02/counting.cpp region=letter-table}}

The table stores, for each position, an array of 26 counters. Building row `i + 1` copies row `i` and adds one to the letter at `s[i]`. The cost is `26 n` to build and `O(1)` per query.

Whether a range is made of one repeated value:

{{code: DS-02/counting.cpp region=constant-run}}

The running balance:

{{code: DS-02/counting.cpp region=balance-walk}}

And the first position where a non-negative total reaches a target:

{{code: DS-02/counting.cpp region=first-reach}}

{{trace: DS-02/counting.trace.md}}

The first table marks the even numbers in `12 7 18 5 20 3 15 8 6 14` and shows the counter row `0 1 1 2 2 3 3 3 4 5 6`. The letter table gives counts in `abracadabraabracadabra`, for example five `a` in `[0, 11)` and three `b` in `[3, 22)`. The run table shows that `4 4 4` is one run, `4 4 4 7` is not, and `1 1 1 1` is. The balance table follows the moves `5 −3 −4 2 −1 6 −8 2`: the balance falls below zero for the first time after move 3, reaches its lowest value, −3, after move 7, and is exactly zero once. The last table finds, for the daily gains `3 0 4 1 5 9 2 6`, the first number of days whose total reaches a target. The program also compared 9,000 random letter queries with loops.

### Example 1 · Even numbers in a range

For the list `12 7 18 5 20 3 15 8 6 14`, how many even numbers lie in positions 2 to 6 (that is, in the range `[2, 7)`)?

The marks are `1 0 1 0 1 0 0 1 1 1`. The prefix counts are `0 1 1 2 2 3 3 3 4 5 6`. The answer is `C[7] − C[2] = 3 − 1 = 2`. Check directly: positions 2 to 6 hold `18 5 20 3 15`, and the evens are 18 and 20 ✓.

The method works the same if the property is "is a prime less than 10⁶". You mark every number with a sieve, build the counts once, and answer any number of range questions in two reads. The cost is `O(N log log N)` for the sieve, `O(N)` for the table, and `O(1)` per query ([[NT-01.06]] has the divisor-count cousin of the sieve).

A subtle point: the property must depend on the element alone. "Greater than its right neighbour" depends on two elements, but you can mark position `i` by comparing `a[i]` with `a[i + 1]`, and then count marks in a range, remembering that the last position of the range uses a neighbour outside it. That last detail is where bugs hide, so test a range of length 1 and 2.

### Example 2 · Letters in a string

The string is `abracadabraabracadabra` (22 letters). How many `b` are in positions 3 to 21?

Build the table. Before position 3 (letters `abr`) there is one `b`. Among all 22 letters there are four `b`. The answer is `4 − 1 = 3`, the letter-table entry in the trace ✓. For the letter `z`, every entry is 0, so any range gives 0. For an empty range, `L[10][c] − L[10][c] = 0`.

Why not a single table of 22 numbers with the letter as part of a key? A query names a letter, and the table must hold the counts for every letter at every position, since we do not know in advance which letter will be asked. That is `26 · (n + 1)` numbers. For `n = 2 · 10⁵` it is about 5.2 million `int`s, around 21 MB, which is fine.

When memory is tight, store for each letter the sorted list of its positions, and answer a query by two binary searches (`upper_bound` minus `lower_bound`). The cost is `O(log n)` per query and `O(n)` memory in total. The stress suite for this topic uses both ways and checks that they agree on every random test.

### Example 3 · A balance that must never fall

A bank account starts at 0 and receives the moves `5 −3 −4 2 −1 6 −8 2`. The balances after each move are `5 2 −2 0 −1 5 −3 −1`. Three questions:

- *When does it first go below zero?* After move 3, when the balance is −2.
- *What is the lowest balance?* −3, after move 7.
- *How many times is it exactly zero?* Once, after move 4.

All three come from a single pass that keeps the running sum, and the code adds three small updates to it. If the first question never fires, the answer is "never" (−1 in the code).

Now a related question on non-negative amounts. A saver adds `3 0 4 1 5 9 2 6` each day. After how many days does the total first reach 8? The prefix sums are `0 3 3 7 8 13 22 24 30`. The first index with `P[k] ≥ 8` is 4, so the answer is 4 days. A binary search on `P` finds it in `O(log n)` steps instead of a scan. A target of 31 is never reached, and the search returns "past the end", which the code reports as "never".

Why require non-negative values? They guarantee that `P` is sorted for every target. With deposits `[5, −4, 6]`, the prefixes are `[0, 5, 1, 7]`. For target 4 the answers go no, yes, no, yes. A binary search could skip the first success. For target 6 the same prefixes happen to work, but a dip removes the guarantee.

> [!why]
> **Why a mark table counts anything.** A count is a sum of 0s and 1s, and a sum of 0s and 1s over a range is a prefix difference. So the whole difficulty of "count the elements that satisfy a condition" moves into one place: writing the condition as a function of a single element. Everything else is the same table. This is why you should always ask first, "can I decide the property for each element alone?" If yes, the table answers every range question in constant time.

### What it costs

| Task | Time to build | Time per query | Memory |
|---|---|---|---|
| count of one property | `O(n)` | `O(1)` | `n + 1` ints |
| letter counts, 26 letters | `O(26 n)` | `O(1)` | `26 (n + 1)` ints |
| letter counts by position lists | `O(n)` | `O(log n)` | `n` ints |
| all-equal test by change counts | `O(n)` | `O(1)` | `n + 1` ints |
| first position reaching a target | `O(n)` | `O(log n)` | `n + 1` numbers |
| running balance | none | one pass `O(n)` | `O(1)` |

For an alphabet of size `k`, the table costs `k (n + 1)` numbers. With `k = 26` and `n = 2 · 10⁵`, that is 5.2 million. For a larger alphabet, such as all values up to 10⁶, a table per value is too big, and you should store position lists instead or answer offline.

The counts fit in `int` when `n < 2 · 10⁹`, so `int` tables are fine. Sums of values need `long long`.

### Where the picture breaks

- **A camera sees one car at a time.** The property must be about a single element. A property about pairs must first be turned into marks on positions.
- **A camera has one lens.** One table serves one property. Another property needs another table.
- **Red is red.** Properties with a hidden parameter, such as "greater than `x`" for a different `x` in each query, cannot be marked in advance. They need other tools: sorted copies and binary search, or a tree over values ([[DS-08]]).
- **A balance can fall.** If withdrawals are allowed, a balance can cross a target and then drop below it. For repeated first-reach queries, store the largest balance seen so far at each position. These running maxima are sorted and first reach each target at the same position as the original balances.
- **The day ends.** The last position of a range that uses a neighbour (a pair comparison) reads outside the range. Count carefully there.

### Common mistakes

> [!watch]
> **Using the wrong end of the changes table.** Symptom: a range of two different values reported as all equal, or the reverse. Cause: counting the change at `l` (between `l − 1` and `l`) as inside the range. Fix: the changes inside `[l, r)` are at positions `l + 1 … r − 1`.

> [!watch]
> **A table per letter built inside the query loop.** Symptom: small tests pass, the large one is too slow. Cause: 26 tables of length 10^5 are filled again for every query, that is 2.6 million steps each time. Fix: build all 26 tables once, before reading the queries. Then one query costs two look-ups per letter.

> [!watch]
> **Binary search on prefix sums with negative values.** Symptom: wrong first position, or an infinite loop. Cause: `P` is not sorted. Fix: use it only for non-negative values, or scan.

> [!watch]
> **Forgetting the empty range.** Symptom: negative counts or a crash for `l = r`. Cause: code that assumes `l < r`. Fix: `C[r] − C[l]` is 0 when `l = r`; keep the formula and do not special-case.

> [!watch]
> **Comparing a balance with** `< 0` **after the wrong move.** Symptom: the first-below position is off by one. Cause: checking before adding the move. Fix: add the move first, then test.

> [!watch]
> **Using a table where one pass is enough.** Symptom: extra memory and code. Cause: building `P` for a question about the whole walk. Fix: if you read the array once, keep the running sum.

> [!watch]
> **Counting different values with prefix counts.** Symptom: wrong answers as soon as values repeat. Cause: for `1 2 1` the numbers of different values in the prefixes are 1, 2, 2. For the last two elements you get `2 − 1 = 1`, but there are two different ones. Fix: this method needs a property of each **single** element, such as "is odd".

### Check yourself

1. **Q1:** For the list `4 9 2 7 6 3`, find the prefix counts of "is odd", and the number of odd values in `[1, 5)`.

<details class="answer">
<summary>Show answer</summary>

The marks are `0 1 0 1 0 1`, so `C = 0 0 1 1 2 2 3`. The count in `[1, 5)` is `C[5] − C[1] = 2 − 0 = 2` (the values 9 and 7).

</details>

2. **Q2:** The string `mississippi` is queried for the letter `s` in positions 2 to 8 inclusive (0-based). Give the answer.

<details class="answer">
<summary>Show answer</summary>

The letters at positions 2 to 8 are `s s i s s i p`, which hold four `s`. By the table, `L[9][s] − L[2][s] = 4 − 0 = 4`.

</details>

3. **Q3:** The values `7 7 7 3 3 8` are queried for "all equal" on `[0, 3)`, `[2, 5)` and `[3, 5)`. Give the answers.

<details class="answer">
<summary>Show answer</summary>

The changes are at positions 3 and 5. For `[0, 3)` the interior is positions 1 to 2, which hold no change, so yes. For `[2, 5)` the interior is positions 3 and 4, and position 3 is a change, so no. For `[3, 5)` the interior is position 4, with no change, so yes.

</details>

4. **Q4:** Daily gains `2 5 0 4 6`. After how many days does the total first reach 10?

<details class="answer">
<summary>Show answer</summary>

The prefix sums are `0 2 7 7 11 17`. The first one at least 10 is `P[4] = 11`, so the answer is 4 days.

</details>

5. **Q5:** Why does counting letters in `n` ranges, for an alphabet of 10⁶ symbols, not use a table per symbol?

<details class="answer">
<summary>Show answer</summary>

The table would hold `10⁶ · (n + 1)` numbers, far too many. Store the sorted list of positions of each symbol instead, and answer each query with two binary searches.

</details>

6. **Q6:** The prefix counts of zeros are `0 1 1 2 3`. At which positions do the zeros stand?

<details class="answer">
<summary>Answer</summary>

At positions 0, 2 and 3. A zero stands wherever the count grows by 1 from one entry to the next.

</details>

### Variants and extensions

- **Two properties at once.** Keep two tables, or encode the pair as a number, and subtract both.
- **Balanced counts.** A range has equally many `a` and `b` exactly when the prefix difference `(#a − #b)` is the same at both ends. This links to counting equal values among prefix sums ([[DS-01.03]]).
- **Counting in a grid.** The same idea in two dimensions counts marked cells in any rectangle ([[DS-05]]).
- **Prefix of changes.** Counting where the data changes turns questions about runs into questions about counts.
- **Offline sorting.** If thresholds differ by query, sort the queries and the values and sweep once.
- **Sparse alphabets.** For a large alphabet, position lists plus binary search replace the table.

### What to practise next

- **Drill 1:** by hand, mark the primes in `2 … 20`, build the counts, and answer "how many primes in `[7, 18)`".
- **Drill 2:** write `LetterTable` and a version with position lists, and check that they agree on 500 random strings ([[CON-03.07]]).
- **Drill 3:** write `walkBalance` and test it against an `O(n²)` version that recomputes each balance from scratch.

### Quick recap

- Turn a property into a 0/1 mark per element. The prefix sum of the marks counts it.
- Elements with the property in `[l, r)`: `C[r] − C[l]`.
- One table per letter answers letter counts in `O(1)`; position lists answer them in `O(log n)` with less memory.
- A range is all equal when the prefix count of changes inside it is 0.
- A running balance needs only one pass; lowest value and first dip come from the running sum.
- For non-negative values, the first position reaching a target is a binary search on `P`.
- The property must depend on the element alone.
