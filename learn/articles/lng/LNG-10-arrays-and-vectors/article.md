## The 60-second version

An **array** stores elements of one type side by side. Index 0 selects the first element. With n elements, the last index is n − 1 if n is positive. An empty array-like container has no valid index. Access by index takes constant time because the element size tells the computer how far to move from the start.

A **vector** (`std::vector`) is an array that manages itself. It knows its size, it copies and compares like an ordinary value, and `push_back` adds an element at the end. When it runs out of room, it transfers the elements to a larger block. A single append can take linear time. Across a sequence of appends the amortised cost is constant per element. In contest code, use a vector by default.

Three patterns cover most early problems:
- **Walk once and keep notes** for totals, the maximum, counts, the first position and the longest run. Each one is O(n).
- **Use the value as the index** (a frequency array) for "how many times does each value appear?". This works when values are at most about 10^6 or 10^7.
- **A vector of vectors** for tables, grids, and lists that differ in length.

The classic bug is an index outside 0 to n − 1. C++ does not check it, so it can pass the samples and fail later. Test with the checking build, `-D_GLIBCXX_DEBUG -fsanitize=undefined`, and it stops at the first bad index with a message naming the index and the size.

## Use this when

**The input gives you many values and you need them more than once.** If the answer for an early value depends on values that come later, you must store them:
- "Print the values in reverse order."
- "How many values are above the average?"
- "For each day, compare it with the day before."

If every value can be judged the moment you read it, as for the total, the maximum or a count, you can stream instead. Storing still does no harm when n is at most a few million.

**The number of items is not given in advance.** Examples are reading until the end of the input, or keeping only the items that pass a test. Build a vector with `push_back`.

**Tell-tale limits in the statement:**
- "1 ≤ n ≤ 2·10^5, then n integers": store them in a `vector<long long>` or `vector<int>` of size n, and plan for O(n) or O(n log n) work.
- "0 ≤ a_i ≤ 10^6" together with questions about repeats or missing values: a frequency array of 10^6 + 1 counters, 4 MB.
- "R rows and C columns" or "an n × m grid": a vector of vectors, or a `vector<string>` for character grids.
- "t test cases" with the sum of n bounded: clear only what each test used.

**Phrases in the statement:**
- "how many times", "the most frequent", "appears at least k times", "all distinct": count with a frequency array.
- "the smallest non-negative integer that does not appear" (the mex): find the first empty box of a frequency array.
- "the longest segment of consecutive days such that…": keep a run length while you walk.
- "rotate", "transpose", "mirror" the grid: use the index rules (c, R − 1 − r), (c, r) and (r, C − 1 − c).
- "each person has a list of…": jagged rows, `vector<vector<int>> lists(n)`.

**Symptoms while solving:**
- "My answer is right on the samples but wrong on test 7", or "Runtime error": suspect an out-of-range index first. Run the checking build.
- "Time limit exceeded, and I clear a big array every test case": clear only the boxes the test touched.
- "My sum is negative or strange": the total overflowed an `int`. Use `long long`, and `0LL` in `accumulate`.
- "My function changes the vector but the caller sees no change": it took the vector by value. Use `vector<int>&`.

## When you're stuck on a problem like this

Ask these questions in order. Each one is quick, and each one has caught a real bug or unlocked a real idea.

1. **Do I need to store the values at all?** Can each value be judged when it is read? If yes, a few variables are enough. If the judgement depends on later values, store them.
2. **What exactly are my indices?** Write down the first and the last valid index for every array: 0 and n − 1. Check that every `a[…]` in the code stays inside them, especially expressions with `+ 1` or `- 1`.
3. **What does my clipboard say?** For each one-pass loop, state the invariant in words: "after round i, best is the largest of a[0..i]". If you cannot state it, the loop is probably wrong.
4. **What happens at the edges?** Try n = 1, an empty list, all values equal, all values negative, and the largest allowed values. Most array bugs live there.
5. **How big can the numbers get?** Multiply the largest value by n. If the product passes about 2·10^9, the total needs `long long`.
6. **Is the question really about the values, not the positions?** "How many times", "is there a repeat", "what is missing" are all about values. Use the value as the index, if the range is small enough.
7. **How big is the range of values?** Up to about 10^7 boxes is fine. Beyond that, sort the values or use a map.
8. **Is there a slow way I am sure of?** Write the O(n²) or O(n³) version first, then look for the one fact that lets you drop a loop. In the longest-streak example, the fact was "the run ending at day i depends only on the run ending at day i − 1".
9. **Rows or columns?** For grids, name your variables r and c and keep the row first. Check any rule on the four corners.
10. **Did the vector move?** If you keep a reference or iterator into a vector, check that no `push_back`, `insert` or `erase` happened in between.
11. **Have I run the checking build on every test I have?** It costs one extra compile and finds most index bugs at once.
12. **Can I say the idea in one sentence?** For example: "count each value, then the answer is the first empty box". If not, the plan is not clear yet. Go back to the small example.

## Cheat card

**When.** Many values of one type that you need to keep, reach by position, count, or arrange in a table.

**Steps.**
1. Read n, then create `vector<T> a(n)` and read into `a[i]`. If the count is unknown, start with an empty vector and `push_back`.
2. One pass per question: set up the notes before the loop, update them for each element, and read the answers after the loop.
3. For counting values, use `cnt[v]++` in a table sized to the largest value plus 1, shifted by the lowest value when values can be negative.
4. For tables, use `vector<vector<int>> g(R, vector<int>(C))` and index it `g[r][c]`.
5. While testing, compile with `-D_GLIBCXX_DEBUG -D_GLIBCXX_DEBUG_PEDANTIC -fsanitize=undefined -fsanitize-undefined-trap-on-error`.

**Costs.**

| Operation | Time |
|---|---|
| `a[i]`, `size()`, `back()`, `pop_back()` | O(1) |
| `push_back` | O(1) on average |
| One pass, copy, compare | O(n) |
| `insert` or `erase` in the middle | O(n) |
| Frequency array | O(n + V) time, V boxes of memory |
| Grid operations | O(R × C) |

**Snippets.** `array.contest.cpp` (global array of the maximum size), `vec.contest.cpp` (vector idioms), `tasks.contest.cpp` (sum, maximum, count, first position, sorted check, longest run), `freq.contest.cpp` (counts for values from −10^6 to 10^6), `grid.contest.cpp` (rotate, transpose, mirror), `lookup.contest.cpp` (check before you index).

**The three most common bugs.**
1. **Off by one at the end.** `i <= n`, or `a[i + 1]` in the last round. Fix: loop with `i < n`, and compare with the previous element, starting at 1.
2. **Unsigned size arithmetic.** `v.size() - 1` on an empty vector wraps to a huge number. Fix: write `int n = (int)v.size();` first.
3. **Overflowing totals.** An `int` sum, or `accumulate(…, 0)`. Fix: use `long long` and `0LL`.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise a walk with a clipboard (01), a tally sheet (02), rows of different lengths (03) and moving a whole array (04). Plan about an hour for all four.

**Run your code locally.** Open `learn/work/LNG-10/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Rising prices

Read `n` (`1 ≤ n ≤ 2·10^5`) and then `n` prices (`0 ≤ price ≤ 10^9`). A **rising stretch** is a block of neighbouring days in which every price is larger than the one before. Print the length of the longest rising stretch and the number of its first day. Days are numbered from 1. If several are equally long, print the earliest.

**Sample input**

```input
8
5 7 9 4 6 8 10 3
```

**Sample output**

```output
4 4
```

<details class="spoiler">
<summary>Hint for 01</summary>

Keep two notes: the length of the current stretch and the best one so far. Compare each price with the **previous** one, starting at index 1. If it is not larger, a new stretch of length 1 begins. Update the best only when the current one is strictly longer. That keeps the earliest.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A single day

```input
1
42
```

```output
1 1
```

**Test 2** — All prices equal, so no price rises

```input
5
3 3 3 3 3
```

```output
1 1
```

**Test 3** — Two stretches of the same length

```input
6
1 2 3 1 2 3
```

```output
3 1
```

**Test 4** — The best stretch ends on the last day

```input
6
9 1 1 4 5 1000000000
```

```output
4 3
```

</details>

#### 02 · Lost tickets

Tickets with the numbers `1` to `n` were handed out (`1 ≤ n ≤ 2·10^5`). Read `n`, then `m` (`0 ≤ m ≤ 2·10^5`), then the `m` numbers that came back, each from `1` to `n`. A number may appear more than once, because someone copied tickets. Print the number of tickets that never came back, and then the number of tickets that came back more than once. On a second line print the missing numbers in increasing order, or `none`.

**Sample input**

```input
6 5
2 5 2 1 2
```

**Sample output**

```output
3 1
3 4 6
```

<details class="spoiler">
<summary>Hint for 02</summary>

Make one box per ticket number: a vector of `n + 1` zeros. Each returned ticket raises one box. Then walk the boxes from 1 to n. A 0 is a missing ticket, and a count of 2 or more was copied. Nothing has to be sorted.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — Nothing came back

```input
3 0
```

```output
3 0
1 2 3
```

**Test 2** — Everything came back exactly once

```input
4 4
4 2 1 3
```

```output
0 0
none
```

**Test 3** — One ticket, many copies

```input
1 3
1 1 1
```

```output
0 1
none
```

**Test 4** — Only the ends are missing

```input
5 4
2 3 4 3
```

```output
2 1
1 5
```

</details>

#### 03 · Uneven rows

A theatre has `R` rows (`1 ≤ R ≤ 1000`), and the rows have different lengths. For each row, read its number of seats `k` (`0 ≤ k ≤ 1000`) and then `k` integers, the ticket price of each seat (`0 ≤ price ≤ 10^9`). For every column from the first to the last column of the longest row, print the total price of the seats in that column, separated by spaces. If there is no seat at all, print `empty`.

**Sample input**

```input
3
3 4 1 7
1 5
4 2 2 2 2
```

**Sample output**

```output
11 3 9 2
```

<details class="spoiler">
<summary>Hint for 03</summary>

Store the rows as a vector of vectors, or do not store them at all. You only need one total per column. When a row is longer than all rows before it, the list of totals must grow first. A thousand prices of 10^9 need `long long`.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — One row without seats

```input
1
0
```

```output
empty
```

**Test 2** — An empty row between two others

```input
3
2 1 2
0
2 3 4
```

```output
4 6
```

**Test 3** — The longest row comes first

```input
2
3 1 1 1
1 9
```

```output
10 1 1
```

**Test 4** — Totals beyond 32 bits

```input
3
1 1000000000
1 1000000000
1 1000000000
```

```output
3000000000
```

</details>

#### 04 · Turning shelf

A round shelf has `n` places (`1 ≤ n ≤ 2·10^5`), each with one numbered box. One push moves every box one place to the right, and the last box goes to the front. Read `n` and `k` (`0 ≤ k ≤ 10^18`), then the `n` numbers from left to right (each from `0` to `10^9`). Print the shelf after `k` pushes.

**Sample input**

```input
5 2
10 20 30 40 50
```

**Sample output**

```output
40 50 10 20 30
```

<details class="spoiler">
<summary>Hint for 04</summary>

After `n` pushes everything is where it was. So only `k % n` matters, and `k` needs `long long`. The box from index `i` ends at index `(i + k) % n`. Write into a **second** vector, so that no box is overwritten before it has moved.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — No push at all

```input
3 0
1 2 3
```

```output
1 2 3
```

**Test 2** — One box, many pushes

```input
1 1000000000000000000
7
```

```output
7
```

**Test 3** — A whole number of turns

```input
4 8
1 2 3 4
```

```output
1 2 3 4
```

**Test 4** — A very large k

```input
7 999999999999999999
1 2 3 4 5 6 7
```

```output
1 2 3 4 5 6 7
```

</details>

#### Where to return if you get stuck

For 01, return to [[LNG-10.03]]. For 02, reread the tally sheet in [[LNG-10.04]]. For 03, look at rows of different lengths in [[LNG-10.05]]. For 04, reread [[LNG-10.02]], and [[LNG-05.02]] for the remainder.
