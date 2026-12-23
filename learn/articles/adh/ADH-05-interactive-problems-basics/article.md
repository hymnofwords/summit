## The 60-second version

An interactive problem hides its data inside the judge. You find the answer by asking questions, one line at a time, and the judge answers each one. Four habits turn this into a routine. Read the statement as a protocol. Flush after every line you send. Count the questions before you write any code. Choose questions that cut the candidates in half, or in thirds when the reply has three values.

- The judge and your program take turns, one line each. The statement fixes the exact format of the questions, of the replies and of the final answer line ([[ADH-05.01]]).
- Output is buffered. A line you printed is not a line the judge has until you flush. Use `endl`, or `"\n"` followed by `flush`. Debug text goes to `cerr` ([[ADH-05.02]]).
- Write the solution as `solve(in, out)` and test it with a pretend judge that counts every question and notices a missing flush ([[ADH-05.01]], [[ADH-05.02]]).
- With `k` possible replies per question, `q` questions can tell apart at most `k^q` secrets. The fewest questions is the smallest `q` with `k^q ≥ n`. Compute it with integers ([[ADH-05.03]]).
- A search that asks "is the secret at this place or earlier?" is a binary search. Keep `lo` and `hi`, ask at `mid`, set `hi = mid` on yes and `lo = mid + 1` on no. Add a place for "none" when the secret may not exist ([[ADH-05.04]]).

## Use this when

**The statement says "this is an interactive problem"**, or the data cannot be read from input and the judge answers questions about it ([[ADH-05.01]]).

**The statement gives a limit on the number of queries**, such as `n`, 30, or `⌈log₂ n⌉` ([[ADH-05.03]]).

**The program hangs or gets "idleness limit exceeded"** on a conversation that looks right ([[ADH-05.02]]).

**The secret is a position, a threshold or a boundary** and a yes-or-no question tells which side of it you are on ([[ADH-05.04]]).

**Not this article:**
- Designing strategies for hard query limits, adaptive judges and information arguments: [[ADH-09]].
- Hard interactive problems, such as hidden graphs and randomised strategies: [[ADH-13]].
- Binary search on a function you can compute yourself: [[SRC-03]] and [[SRC-05]].

## When you're stuck on a problem like this

Walk down these seven checks in order. Stop at the first line that exposes the problem.

1. **Write the protocol on paper.** Who speaks first? What does a question look like? What can a reply be? How does it end? ([[ADH-05.01]])
2. **Is every line you print flushed?** Look at each `cout` that sends a question or the answer, and at any `cin.tie(nullptr)` in the file ([[ADH-05.02]]).
3. **Is anything else going to standard output?** A debug line is read by the judge as a question ([[ADH-05.02]]).
4. **How many candidates are there, and how many replies does a question have?** Compute the smallest `q` with `k^q ≥ n` and compare it with the limit ([[ADH-05.03]]).
5. **Does each question split the candidates evenly?** If one reply keeps most of them, the question wastes budget ([[ADH-05.03]]).
6. **Is the question monotone?** Write down the replies for every possible secret. They must switch once, from no to yes ([[ADH-05.04]]).
7. **Can the secret be "none"?** Is `mid` always a legal question? Test `n = 1` and `n = 2` by hand ([[ADH-05.04]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Send a question | `cout << "? " << x << endl;` (newline and flush) |
| Read a reply and stop on `-1` | `if (!(cin >> r) \|\| r == -1) return;` |
| Debug output | `cerr << ...` and never `cout` |
| Fewest questions for `n` secrets with `k` replies | smallest `q` with `k^q >= n`, found by multiplying in 128 bits |
| First place with answer yes in `1..n`, or `n + 1` | `lo = 1, hi = n + 1; while (lo < hi) { mid = lo + (hi - lo) / 2; if (yes(mid)) hi = mid; else lo = mid + 1; }` |
| Split `size` candidates into three parts | `m = (size + 2) / 3`, the largest part rounded up |
| Candidates left after replies | keep `lo` and `hi`; `max(0, hi - lo + 1)` |
| Secret with no upper limit | double `hi = 1, 2, 4, ...` until yes, then halve below it |

**Numbers to remember.** Two replies per question: `n = 10^9` needs 30 questions, and `n = 10^18` needs 60. Three replies: 19 questions for `10^9`. `lo + hi` can pass `2^31` when `hi` is near `2 * 10^9`, so use `long long` or `lo + (hi - lo) / 2`.

**The three most common bugs.** A missing flush after the question or after the answer. A logarithm in floating point instead of an integer loop. A binary search that updates with `lo = mid`, so that it never ends.

### Practice assignment · Four problems

The conversation of a real interactive problem cannot be checked by a program that only compares output files. So these four tasks ask you to *replay* the conversation your own program would have, and to work out the budget. They practise the binary search with a reply of two values (01), the three-way search with the rounding up (02), the bookkeeping of candidates after replies (03) and the exact question budget (04).

**Run your code locally.** Open `learn/work/ADH-05/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Find the first empty shelf

A row of `n` shelves is numbered from 1 (`1 ≤ n ≤ 2 * 10^9`). The shelves before some shelf `p` are stocked, and shelf `p` and every shelf after it are empty. The number `p` is between 1 and `n + 1`, and `p = n + 1` means that no shelf is empty. A program looks for `p` as follows. It keeps a range `lo..hi`, starting with `lo = 1` and `hi = n + 1`. While `lo < hi`, it asks about the shelf `mid = lo + (hi - lo) / 2`. If the shelf is empty, it sets `hi = mid`. Otherwise it sets `lo = mid + 1`. When `lo = hi`, it answers with `lo`.

Given `n` and `p`, print the whole conversation: one line `? mid empty` or `? mid stocked` for every question, in order, and then the line `! answer`.

The input is one line with `n` and `p`.

**Sample input**

```input
10 7

```

**Sample output**

```output
? 6 stocked
? 9 empty
? 8 empty
? 7 empty
! 7
```

<details class="spoiler">
<summary>Hint for 01</summary>

Write the loop exactly as it is described and print inside it. The reply to the question at `mid` is `empty` when `mid ≥ p`. The numbers are as large as `2 * 10^9`, so the sum `lo + hi` does not fit into 32 bits. Use `long long`.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A single shelf, and it is empty

```input
1 1

```

```output
? 1 empty
! 1
```

**Test 2** — A single shelf, and it is stocked, so no shelf is empty

```input
1 2

```

```output
? 1 stocked
! 2
```

**Test 3** — Thirteen shelves and none is empty

```input
13 14

```

```output
? 7 stocked
? 11 stocked
? 13 stocked
! 14
```

**Test 4** — A big input: two billion shelves and none is empty

```input
2000000000 2000000001

```

```output
? 1000000001 stocked
? 1500000001 stocked
? 1750000001 stocked
? 1875000001 stocked
? 1937500001 stocked
? 1968750001 stocked
? 1984375001 stocked
? 1992187501 stocked
? 1996093751 stocked
? 1998046876 stocked
? 1999023439 stocked
? 1999511720 stocked
? 1999755861 stocked
? 1999877931 stocked
? 1999938966 stocked
? 1999969484 stocked
? 1999984743 stocked
? 1999992372 stocked
? 1999996187 stocked
? 1999998094 stocked
? 1999999048 stocked
? 1999999525 stocked
? 1999999763 stocked
? 1999999882 stocked
? 1999999942 stocked
? 1999999972 stocked
? 1999999987 stocked
? 1999999994 stocked
? 1999999998 stocked
? 2000000000 stocked
! 2000000001
```

</details>

#### 02 · Replay the weighing

There are `n` coins (`1 ≤ n ≤ 10^12`), and coin `L` is lighter than the others. A program finds it like this. It keeps the range `lo..hi` of coins that may be the light one, starting with `1..n`. While `lo < hi`, it lets `size = hi - lo + 1` and `m = ⌈size / 3⌉`. It puts coins `lo..lo+m-1` on the left pan and coins `lo+m..lo+2m-1` on the right pan. The verdict is `<` if the light coin is on the left pan, `>` if it is on the right pan and `=` if it is on neither. After `<` the range becomes the left group, after `>` the right group, and after `=` it becomes the coins that were not weighed. When `lo = hi`, the program answers `lo`.

Given `n` and `L`, print the conversation: for every weighing a line `? lo lo+m m verdict` (the first coin on the left pan, the first coin on the right pan, the group size, the verdict), and then `! coin`.

The input is one line with `n` and `L`.

**Sample input**

```input
9 7

```

**Sample output**

```output
? 1 4 3 =
? 7 8 1 <
! 7
```

<details class="spoiler">
<summary>Hint for 02</summary>

Round the third *up*: `m = (size + 2) / 3` in integers. When `size` is 2 this gives 1, and when it is 3 it gives 1 as well. Compute the verdict from where `L` lies: left group `lo ≤ L < lo + m`, right group `lo + m ≤ L < lo + 2m`, otherwise `=`. Update `lo` and `hi` from the verdict, and be careful with the order when you move `lo` and then compute `hi` from it.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A single coin: no weighing, only the answer

```input
1 1

```

```output
! 1
```

**Test 2** — Ten coins, and the light coin is in the right group

```input
10 6

```

```output
? 1 5 4 >
? 5 7 2 <
? 5 6 1 >
! 6
```

**Test 3** — Twenty-eight coins, and the light coin is the first one

```input
28 1

```

```output
? 1 11 10 <
? 1 5 4 <
? 1 3 2 <
? 1 2 1 <
! 1
```

**Test 4** — A big input: `n = 10^12`

```input
1000000000000 999999999999

```

```output
? 1 333333333335 333333333334 =
? 666666666669 777777777780 111111111111 =
? 888888888891 925925925928 37037037037 =
? 962962962965 975308641977 12345679012 =
? 987654320989 991769547327 4115226338 =
? 995884773665 997256515777 1371742112 =
? 998628257889 999085505260 457247371 =
? 999542752631 999695168421 152415790 =
? 999847584211 999898389475 50805264 =
? 999949194739 999966129827 16935088 =
? 999983064915 999988709944 5645029 =
? 999994354973 999996236649 1881676 =
? 999998118325 999998745551 627226 =
? 999999372777 999999581852 209075 =
? 999999790927 999999860619 69692 =
? 999999930311 999999953541 23230 =
? 999999976771 999999984515 7744 =
? 999999992259 999999994840 2581 =
? 999999997421 999999998281 860 =
? 999999999141 999999999428 287 =
? 999999999715 999999999811 96 =
? 999999999907 999999999939 32 =
? 999999999971 999999999981 10 =
? 999999999991 999999999995 4 =
? 999999999999 1000000000000 1 <
! 999999999999
```

</details>

#### 03 · Is the judge fair

A judge thinks of a secret number between 1 and `n` (`1 ≤ n ≤ 10^18`). A program guesses `q` times (`0 ≤ q ≤ 2 * 10^5`). For a guess `x` the judge replies `<` if the secret is below `x`, `>` if it is above `x` and `=` if it is equal. You are given `n`, `q` and the `q` pairs `x r`, with `1 ≤ x ≤ n`. Print how many secrets between 1 and `n` agree with every reply. Print 0 if no secret does, which means that the judge contradicted itself.

The first line holds `n` and `q`. Each of the next `q` lines holds `x` and `r`, separated by a space.

**Sample input**

```input
10 3
5 <
2 >
3 >

```

**Sample output**

```output
1
```

<details class="spoiler">
<summary>Hint for 03</summary>

The secrets that agree with the replies so far are always a range `lo..hi`. A reply `<` takes away everything from `x` upwards, so `hi` becomes `min(hi, x - 1)`. A reply `>` takes away everything up to `x`, so `lo` becomes `max(lo, x + 1)`. Use `min` and `max` and not plain assignment: a later reply must never bring back a secret that an earlier reply removed. A reply `=` fixes both ends. At the end the count is `hi - lo + 1`, but never below 0.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — The judge contradicts itself: the secret is 2 and also above 4

```input
5 2
2 =
4 >

```

```output
0
```

**Test 2** — A later reply is weaker than an earlier one and must not widen the range

```input
10 3
8 >
3 >
9 <

```

```output
0
```

**Test 3** — One number, and the judge says it is below 1

```input
1 1
1 <

```

```output
0
```

**Test 4** — A big input: `n = 10^18` and 200,000 consistent replies

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>

#### 04 · Question budget

A search problem has `n` possible secrets (`1 ≤ n ≤ 4 * 10^18`) and every question has exactly `k` possible replies (`2 ≤ k ≤ 10`). For each of `t` cases (`1 ≤ t ≤ 2 * 10^5`), print the smallest number of questions `q` such that `k^q ≥ n`. For `n = 1` the answer is 0.

The first line holds `t`. Each of the next `t` lines holds `n` and `k`. Print one number per line.

**Sample input**

```input
4
1000 2
1000 3
1 5
125 5

```

**Sample output**

```output
10
7
0
3
```

<details class="spoiler">
<summary>Hint for 04</summary>

Multiply `reach = 1` by `k` until `reach ≥ n`, and count the multiplications. Floating-point logarithms are off by one at exact powers such as `5^3 = 125`. A 64-bit product can overflow: with `n` near `4 * 10^18` the last product before stopping can be ten times larger than `n`. Use `__int128`, or stop before multiplying when `reach > n / k`.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — Exact powers, and the number next to each power

```input
3
243 3
244 3
1000000000000000000 10

```

```output
5
6
18
```

**Test 2** — The top of the range, where a 64-bit product overflows

```input
2
4000000000000000000 10
4000000000000000000 2

```

```output
19
62
```

**Test 3** — The smallest values, and a large `n` with `k = 9`

```input
3
2 2
3 2
1000000000 9

```

```output
1
2
10
```

**Test 4** — A big input: 200,000 cases, every exact power for each `k`, and random numbers

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>
