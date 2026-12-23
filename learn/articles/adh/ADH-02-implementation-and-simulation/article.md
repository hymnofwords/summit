## The 60-second version

An **implementation problem** gives you the algorithm in the statement. The work is to read it exactly and code it without a slip, and to keep the program fast enough when the input is large. Most lost points come from a missed word, a wrong order of rules, a counter that was never reset, or a loop that does too much work.

- Read in **three passes**: the shape, the pencil (number the rules, mark units and boundary words), and the sample by hand against your rule list. Code only after the third ([[ADH-02.01]]).
- Turn boundary words into tests. *At least* means `>=` and *more than* means `>`. For a non-negative amount and a positive divisor, integer division rounds down. For example, half of 7 coins rounded down is `7 / 2 = 3` ([[ADH-02.01]]).
- **One rule, one small piece of code, in the order of the statement.** The order of overlapping rules can change the answer, and the sample can settle it ([[ADH-02.02]]).
- In a tier chain test the largest threshold first. Count items the way the statement does, from 1 ([[ADH-02.02]]).
- A **counter** remembers how many, a **flag** remembers whether. Ask of each: what does it hold, what changes it, when is it reset ([[ADH-02.03]]).
- Update a running maximum right after the value changes. Close the last streak, or update at every step ([[ADH-02.03]]).
- Clean code means fewer bugs: names that say what, one job per function, tables instead of copied branches, named constants ([[ADH-02.04]]).
- For array operations, ask whether you must move the data. A rotation of the whole row can be one number, and a question about one element needs only its position ([[ADH-02.05]]).
- **Count the steps before coding** and compare with about 10⁸ per second. Choose the simplest method that fits ([[ADH-02.06]]).
- Time the six parts of your routine (read, plan, code, samples, edges, fix-ups) and rehearse the slowest ([[ADH-02.06]]).

## Use this when

**You are on Ladder days 89 to 96.** Day 89: [[ADH-02.01]] and [[ADH-02.02]]. Day 92: [[ADH-02.03]]. Day 93: [[ADH-02.04]]. Day 94: [[ADH-02.05]]. Day 95: [[ADH-02.06]]. Day 96 is a practice day: write your notes page in your own words, then use the four tasks below.

**A statement is long and full of rules.** Number the rules and compute the sample by hand: [[ADH-02.01]].

**Your answer is close to the sample but not equal.** Look for two rules applied in the wrong order, or a boundary word read the wrong way: [[ADH-02.02]].

**The answer is wrong only when the best streak is at the end, or on the second test case.** A streak that was not closed, or a counter that was not reset: [[ADH-02.03]].

**You keep making typing slips in copied branches.** Replace them with a table or a function: [[ADH-02.04]].

**It is correct and too slow on large input.** Count the steps and look for a marker, a tracked position or a counter: [[ADH-02.05]], [[ADH-02.06]].

**Not this article:**
- Reading and understanding any problem, whatever its kind: [[ADH-01]].
- Finding the cause of a wrong answer: [[CON-03]].
- Counting steps in detail and constraint tables: [[CPX-01]].
- Grid simulation and direction arrays: [[LNG-12]].

## When you're stuck on a problem like this

Walk down these eight checks in order. Stop at the first one that explains the failure.

1. **Is every sentence of the statement in your rule list?** A sentence you did not use is a missing rule ([[ADH-02.01]]).
2. **Does your rule list give the sample answer by hand?** If not, fix the list before the code ([[ADH-02.01]]).
3. **Are the boundary words right?** *More than* against *at least*, *first k* against *after k* ([[ADH-02.01]]).
4. **Are the rules applied in the order of the statement?** Swap two and see whether the answer moves ([[ADH-02.02]]).
5. **Is every counter reset where it should be, and is the last run closed?** Print the state after each event on a small input ([[ADH-02.03]]).
6. **Are positions counted from 1 in the statement and from 0 in the code?** Convert once at the input ([[ADH-02.05]]).
7. **Does a loop hide an** `n`**?** `erase` at the front, `rotate` and `insert` inside a loop of `q` cost `n` each ([[ADH-02.05]], [[LNG-17.09]]).
8. **Are the types big enough?** Totals of prices or lengths need `long long` when the constraints say so ([[LNG-04.03]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| a clamp: at least 0, at most 7 | `min(max(x, 0), 7)` |
| tier arithmetic | `cheap = min(max(late - FREE, 0), CHEAP_DAYS)` and `dear = max(late - FREE - CHEAP_DAYS, 0)` |
| every third item, counted from 1 | `number % 3 == 0` (with a 0-based `i`: `(i + 1) % 3 == 0`) |
| the 4th item and later | `number >= 4` |
| round down, positive values | `a / b` |
| round up, positive values | `(a + b - 1) / b` |
| a counter that resets on a break | `streak = good ? streak + 1 : 0;` |
| a flag that stays set | `if (condition) seen = true;` |
| a running maximum | `peak = max(peak, value);` |
| four directions | `const int DX[4] = {0, 1, 0, -1};` and `dir = (dir + 1) % 4` |
| a non-negative remainder | `((x % n) + n) % n` |
| rotate the whole row left by `k` | `start = (start + k) % n;` and read `cup[(start + i) % n]` |
| a position after a left rotation by `k` | `pos = ((pos - k) % n + n) % n` |
| the step budget | `n * q` against about `10^8` per second |

**Reading checklist.** Units. Boundary words. Order words (*then*, *after*, *of the result*). What happens first. Output format and the special value (`-1`, `YES`). Limits and types.

**Numbers to remember.** About 10⁸ simple steps per second. An `int` holds about 2·10⁹, so a sum of `2·10⁵` values up to `10⁹` needs `long long`. An array of `10⁸` ints is 400 MB.

**The three most common mistakes.** A rule applied in the wrong order. A streak or counter that is not reset or not closed. A loop that moves the whole array for every operation.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise long rule lists (01), counters and streaks (02), array operations that must not move everything (03) and the careful reading of a log with several cases (04). Plan about an hour and a half for all four. Time yourself and write the six parts of [[ADH-02.06]] for each.

**Run your code locally.** Open `learn/work/ADH-02/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Tram fare

Read `n` (`1 ≤ n ≤ 2 · 10^5`), the number of trips made in one day, then `n` lines in the order the trips were made. Each line has two integers: `z`, the number of zones crossed (`0 ≤ z ≤ 10`), and `h`, the hour the trip started (`0 ≤ h ≤ 23`). The price of a trip is worked out by these rules, in this order.

- The base price is `2 + z`.
- A trip that starts in a peak hour costs half as much again: the price becomes `price + price / 2`, with the division rounded down. The peak hours are 7, 8 and 9, and 16, 17 and 18.
- The fourth trip of the day and every later trip cost half of the price so far, rounded down.
- The total for the whole day never exceeds 25.

Print the total for the day.

**Sample input**

```input
5
2 8
0 12
3 17
1 10
4 20
```

**Sample output**

```output
19
```

<details class="spoiler">
<summary>Hint for 01</summary>

Write the rules as a numbered list and keep the order: base, then peak, then the half for the fourth trip and later, then the cap on the total. The trip number is counted from 1, so with a 0-based loop index the test is `i >= 3`. Peak hours are 7 to 9 and 16 to 18, **including** both ends. The two roundings are separate: first `p + p / 2`, then `p / 2`. The cap applies once, to the sum. Check the sample by hand before you code: the five prices are 6, 2, 7, 1 and 3. Use `long long` for the sum, as `n` can be large.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — The cap on the day

```input
6
10 12
10 12
10 12
10 12
10 12
10 12
```

```output
25
```

**Test 2** — Peak hours include both ends

```input
4
0 9
0 10
0 18
0 19
```

```output
9
```

**Test 3** — Peak first, then the half

```input
4
0 12
0 12
0 12
1 8
```

```output
8
```

**Test 4** — One long trip at peak time

```input
1
10 7
```

```output
18
```

</details>

#### 02 · Streak alarm

Read `n`, `k` and `t` (`1 ≤ k ≤ n ≤ 2 · 10^5`, `0 ≤ t ≤ 10^9`), then `n` readings (`0 ≤ reading ≤ 10^9`). A reading is *high* if it is **strictly greater** than `t`. A *streak* is a maximal block of consecutive high readings. Print three numbers on one line: the position (counting from 1) of the reading at which `k` high readings in a row were first seen, or `-1` if that never happens; the length of the longest streak (0 if there are none); and the number of streaks.

**Sample input**

```input
10 3 25
20 26 27 24 30 31 32 28 10 26
```

**Sample output**

```output
7 4 3
```

<details class="spoiler">
<summary>Hint for 02</summary>

One pass with a counter for the current streak, as in [[ADH-02.03]]. For a high reading, add 1 to the counter; if the counter was 0 before, a new streak starts, so add 1 to the number of streaks. Update the longest streak right after the counter changes, so a streak that runs to the last reading counts too. The alarm position is where the counter **reaches** `k` for the first time, not where that streak began: keep a variable that starts at `-1` and set it only while it is still `-1`. A reading equal to `t` is not high and ends the streak. Reset the counter to 0 on every reading that is not high.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — One long streak to the end

```input
5 2 3
9 9 9 9 9
```

```output
2 5 1
```

**Test 2** — Never enough in a row

```input
6 3 3
4 1 4 4 1 4
```

```output
-1 2 3
```

**Test 3** — Equal to the limit is not high

```input
4 2 5
5 5 6 5
```

```output
-1 1 1
```

**Test 4** — An alarm at the very last reading

```input
3 1 0
0 0 7
```

```output
3 1 1
```

</details>

#### 03 · Cups after moves

Read `n` and `q` (`1 ≤ n, q ≤ 2 · 10^5`). Cups numbered `1` to `n` stand in a row, cup `i` at position `i`. Then follow `q` operations, one per line. `S a b` swaps the cups at positions `a` and `b` (`1 ≤ a, b ≤ n`, and `a` may equal `b`). `R k` (`0 ≤ k ≤ 10^9`) moves the first `k` cups to the back of the row, keeping their order; if `k` is larger than `n`, the cups go round again. Print the numbers of the cups in the final row, on one line, separated by spaces.

**Sample input**

```input
5 3
R 2
S 1 5
R 4
```

**Sample output**

```output
3 2 4 5 1
```

<details class="spoiler">
<summary>Hint for 03</summary>

Doing every rotation by moving all `n` cups can take `n · q`, about 4·10¹⁰ steps, far too many. Keep the cups still and remember where the row starts: an integer `start`, initially 0, is the storage index of position 1. Then `R k` is `start = (start + k) % n`, which costs one step, and `S a b` swaps the cups stored at `(start + a - 1) % n` and `(start + b - 1) % n`. At the end print position `i` as `cup[(start + i) % n]`. Take `k` modulo `n` first, and keep the swap positions 1-based in the statement and 0-based in the code. Use `long long` for `start + k`.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — One cup

```input
1 3
R 5
S 1 1
R 0
```

```output
1
```

**Test 2** — A huge rotation

```input
4 2
R 1000000000
S 2 3
```

```output
1 3 2 4
```

**Test 3** — Rotations add up

```input
3 3
R 1
R 1
R 1
```

```output
1 2 3
```

**Test 4** — A swap after a rotation

```input
4 3
S 1 4
R 2
S 1 2
```

```output
1 3 4 2
```

</details>

#### 04 · Car park log

Read `c` and `m` (`1 ≤ c ≤ 10^5`, `1 ≤ m ≤ 2 · 10^5`), then `m` events, one per line. `A id` means that the car with the number `id` (`1 ≤ id ≤ 10^9`) arrives. If that car is already inside, print `ALREADY`. Otherwise, if the car park already holds `c` cars, print `FULL`, and the car goes away and is not remembered. Otherwise the car enters and you print `OK`. `L id` means that the car leaves. If it is inside, print `BYE`; otherwise print `UNKNOWN`. After the last event print one more line with the number of cars still inside. The checks for an arrival are made in the order the sentences are written.

**Sample input**

```input
2 7
A 5
A 7
A 5
A 9
L 7
A 9
L 4
```

**Sample output**

```output
OK
OK
ALREADY
FULL
BYE
OK
UNKNOWN
2
```

<details class="spoiler">
<summary>Hint for 04</summary>

Keep the numbers of the cars inside in a `set` (or `unordered_set`), as in [[LNG-17.04]]. For an arrival, test in the order of the statement: first `count(id)` for `ALREADY`, then the size against `c` for `FULL`, then insert and print `OK`. The order matters: a car that is already inside while the car park is full must get `ALREADY`, not `FULL`. A car that is refused must not be inserted. For a departure, `erase(id)` returns how many elements it removed, which is 1 for `BYE` and 0 for `UNKNOWN`. Build the output in a string or use `"\n"` instead of `endl`, because there can be 2·10⁵ lines.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A refused car is not remembered

```input
1 3
A 1
A 2
L 2
```

```output
OK
FULL
UNKNOWN
1
```

**Test 2** — The same car after it left

```input
2 4
A 1000000000
L 1000000000
L 1000000000
A 1000000000
```

```output
OK
BYE
UNKNOWN
OK
1
```

**Test 3** — Leaving an empty car park

```input
1 1
L 5
```

```output
UNKNOWN
0
```

**Test 4** — Already inside, even when full

```input
3 6
A 1
A 2
A 3
A 3
L 2
A 4
```

```output
OK
OK
OK
ALREADY
BYE
OK
3
```

</details>
