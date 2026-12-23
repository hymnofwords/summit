## The 60-second version

**What grows when the input doubles?** A scan visits twice as many elements. Testing all pairs takes roughly four times as much work. Use the largest allowed input to estimate the number of operations and the memory alive at once. A rate such as 100 million simple steps per second is a rough planning estimate. A cache miss, a string comparison and an integer addition can have very different costs.

- Count how often the inner work runs. Add the costs of consecutive loops. For nested loops, multiply if every outer round does the same amount of inner work. Otherwise add up the individual rounds ([[CPX-01.01]]).
- A loop whose counter is halved or doubled runs `log n` rounds. A loop that stops at `i * i > n` runs `√n` rounds. A loop over multiples `i, 2i, 3i, …` costs `n ln n` in total ([[CPX-01.02]]).
- A growing inner loop can still give linear work. For `n = 8`, the visits total `1 + 2 + 4 + 8 = 15`. When `n` is a power of two, the sum is `2n − 1` ([[CPX-01.02]]).
- Use `10^8` simple steps per second as a rough estimate. A tree lookup and an integer addition cost different amounts. If the estimate is close to the limit, time a release build with `-O2` ([[CPX-01.03]]).
- With a `10^8` budget, the largest `n` is about 11 for `n!`, 26 for `2^n`, 464 for `n³`, 10,000 for `n²`, and a few million for `n log n` ([[CPX-01.03]]).
- Use the limits to rule methods out. At `n = 500`, three full loops already mean 125 million iterations. Check the work inside each one, the number of queries and the sum of `n` across cases ([[CPX-01.04]]).
- Memory is cells times bytes per cell: `int` 4, `long long` 8, `char` 1. A `set` entry costs about 40 bytes. Put big arrays outside functions, and keep two rows if a table needs only the previous row ([[CPX-01.05]]).
- Loop along the memory: the last index of a grid changes fastest. Use `'\n'`, not `endl`, and pass big objects by `const&` ([[CPX-01.06]]).
- For non-negative costs, `f = O(g)` means there are constants `c > 0` and `n₀` such that `f(n) ≤ c · g(n)` for every `n ≥ n₀`. `Θ` gives matching upper and lower bounds. `push_back` takes amortised `O(1)` time. Comparison sorting needs `Ω(n log n)` comparisons in the worst case ([[CPX-01.07]]).

## Use this when

**You are on Ladder day 72.** Read [[CPX-01.01]], [[CPX-01.02]] and [[CPX-01.03]]. Then solve task 01 (`Largest input that fits`) and task 03 (`Loop counter`), and run the `closest` and `scaling` programs once.

**You are on Ladder day 73.** Read [[CPX-01.04]], [[CPX-01.05]] and [[CPX-01.06]]. Then solve task 02 (`Divisible pairs`) and task 04 (`Close pairs`). Read [[CPX-01.07]] when you want the proofs.

**You are about to start a problem.** Read the limits, name the class that fits, and decide on the method before you think about the story: [[CPX-01.04]].

**You wrote a correct program and it gets time limit exceeded.** Count the steps for the worst input, then check the loop order, `endl` and copies: [[CPX-01.03]], [[CPX-01.06]].

**You get memory limit exceeded or a crash at the start.** Multiply the cells by their size, and look for a big local array: [[CPX-01.05]].

**An editorial says "amortised" or gives a recurrence.** Read [[CPX-01.07]].

**Not this article:**
- The standard containers and what their operations cost: [[LNG-17]].
- Sorting with comparators: [[LNG-15]].
- Binary search on the answer, which turns a huge range into `log n` steps: [[SRC-03]].
- Fast input and output, and the compiler's flags: [[LNG-20]].

## When you're stuck on a problem like this

Walk down these eight checks in order. Stop at the first line that exposes the bug.

1. **What are all the limits?** Write `n`, `q`, `t`, the sum rule, the value bound and the time limit as a comment ([[CPX-01.04]]).
2. **How many steps in the worst case?** Count loops, multiply the nested ones, and keep the largest term ([[CPX-01.01]]).
3. **Does a loop run** `n` **times,** `log n` **times or** `√n` **times?** Check how the counter moves and where it stops ([[CPX-01.02]]).
4. **Does an inner loop change its size?** Sum its real rounds before you multiply ([[CPX-01.02]]).
5. **Is the estimate near the limit?** Time it on the worst input with `-O2` ([[CPX-01.03]]).
6. **Do many tests multiply the cost?** Look for per-test resets of big arrays ([[CPX-01.04]]).
7. **How many bytes?** Cells times size, plus overhead, against 80 percent of the limit ([[CPX-01.05]]).
8. **Is the class right and the program still slow?** Check loop order, `endl`, copies and heavy steps ([[CPX-01.06]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Count steps of a loop | a counter `long long steps = 0;` and `++steps;` inside, then print it for small `n` |
| Time a block | `auto t = chrono::steady_clock::now();` … `chrono::duration<double>(chrono::steady_clock::now() - t).count()` |
| Largest `n` that fits | binary search on `n` with a function `steps(n)` that stops early above the budget |
| Loop to the square root | `for (long long d = 2; d * d <= n; ++d)` |
| Number of halvings | `while (n > 1) { n /= 2; ++rounds; }` |
| Walk a grid in memory order | rows outside, columns inside: `for i … for j … g[i][j]` |
| Fast output | `cout << x << '\n';` and never `endl` in a loop |
| Pass a big object | `const vector<int>& v` |
| Big array | `static int a[5000][5000];` at the top of the file |
| Bytes of an array | cells × `sizeof(element)` |
| Two rows instead of a table | `prev` and `cur` vectors, then `swap(prev, cur)` |

**Numbers to remember.** About `10^8` simple steps per second. Largest `n` for `10^8` steps: `n!` 11, `2^n` 26, `n³` 464, `n²` 10,000, `n log n` about 4 million. `2^10 ≈ 10^3`, `10! = 3,628,800`. `int` is 4 bytes, `long long` 8, a `set` entry about 40. 256 MiB holds about 67 million `int`s.

**The three most common bugs.** An `n²` method for `n = 10^5`. A global reset per test with many tests. A sum of large values in an `int`.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise reading the limits (01), counting pairs with remainders instead of looping over all pairs (02), counting the steps of a nested loop without running it (03) and a two-pointer count on sorted numbers (04). Plan about an hour and a half for all four.

**Run your code locally.** Open `learn/work/CPX-01/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Largest input that fits

Read `q` (`1 ≤ q ≤ 10^5`). Each of the next `q` lines holds a word, the shape of a method, and a budget `L` (`1 ≤ L ≤ 10^18`). The shape is one of `n`, `nlogn`, `n2`, `n3`, `2^n` or `n!`. For input size `n` the method takes this many steps: `n`, `n` times the number of binary digits of `n`, `n²`, `n³`, `2^n`, `n!`. For each query print the largest `n ≥ 1` for which the method takes at most `L` steps, or `0` if even `n = 1` takes more.

**Sample input**

```input
6
n 100000000
nlogn 100000000
n2 100000000
n3 100000000
2^n 100000000
n! 100000000
```

**Sample output**

```output
100000000
4347826
10000
464
26
11
```

<details class="spoiler">
<summary>Hint for 01</summary>

The step count only grows with `n`, so binary search on `n` works for `n`, `nlogn`, `n2` and `n3`. The upper end can be `L` itself. Compute the steps with care: for `n³` and `nlogn` the product can pass `10^18`, so stop early or use `__int128`. For `2^n` and `n!` there are only about 60 and 20 values to try, so a plain loop is enough. The number of binary digits of `n` is `64 - __builtin_clzll(n)`.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — One step to spend

```input
6
n 1
nlogn 1
n2 1
n3 1
2^n 1
n! 1
```

```output
1
1
1
1
0
1
```

**Test 2** — At the boundaries

```input
10
n! 479001599
n! 479001600
2^n 67108863
2^n 67108864
n2 99
n2 100
nlogn 4
nlogn 5
nlogn 6
n3 1000
```

```output
11
12
25
26
9
10
2
2
3
10
```

**Test 3** — The largest budget

```input
6
n 1000000000000000000
nlogn 1000000000000000000
n2 1000000000000000000
n3 1000000000000000000
2^n 1000000000000000000
n! 1000000000000000000
```

```output
1000000000000000000
18181818181818181
1000000000
1000000
59
19
```

**Test 4** — Several shapes at once

```input
8
nlogn 100000000
nlogn 1000000000
nlogn 1000
n3 26
n3 27
n2 999999999999999999
2^n 2
n! 2
```

```output
4347826
38461538
127
2
3
999999999
1
2
```

</details>

#### 02 · Divisible pairs

Read `n` and `k` (`1 ≤ n ≤ 2 · 10^5`, `1 ≤ k ≤ 10^9`), then `n` whole numbers between `1` and `10^9`. Count the pairs of positions `i < j` for which `a[i] + a[j]` is a multiple of `k`.

**Sample input**

```input
5 3
1 2 3 4 5
```

**Sample output**

```output
4
```

<details class="spoiler">
<summary>Hint for 02</summary>

A loop over all pairs takes `n²/2 = 2 · 10^10` steps, which is far too slow. Only the remainder of each number matters. Walk through the numbers from left to right and keep a `map<long long, long long>` of how many earlier numbers had each remainder. For a number with remainder `r`, the partners are the earlier numbers with remainder `(k - r) % k`. Add that count to the answer, then record `r`. The answer can reach about `2 · 10^10`, so use `long long`.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A single number

```input
1 5
7
```

```output
0
```

**Test 2** — `k = 1`, every pair counts

```input
4 1
1 2 3 4
```

```output
6
```

**Test 3** — Remainder zero and the half of `k`

```input
6 6
3 3 3 6 12 9
```

```output
7
```

**Test 4** — The largest `k`

```input
4 1000000000
1000000000 1000000000 500000000 500000000
```

```output
2
```

</details>

#### 03 · Loop counter

Read `t` (`1 ≤ t ≤ 10^5`), then `t` numbers `n` (`1 ≤ n ≤ 10^18`). For each `n`, print how many times the line `count = count + 1;` runs in this code:

```
for (i = n; i >= 1; i = i / 2)
    for (j = 1; j <= i; j = j + 1)
        count = count + 1;
```

**Sample input**

```input
3
1
5
10
```

**Sample output**

```output
1
8
18
```

<details class="spoiler">
<summary>Hint for 03</summary>

You cannot run the loops: `n` can be `10^18`. Write the sum instead. The inner loop runs `i` times, and `i` takes the values `n, ⌊n/2⌋, ⌊n/4⌋, …, 1`. Compute that sum for small `n` by hand, and look at `2n` minus something. The something depends on the binary digits of `n`. Check your formula against the real loops for `n` up to 100. The answer can be about `2 · 10^18`, which still fits in `long long`.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — Powers of two

```input
4
1
2
4
1024
```

```output
1
3
7
2047
```

**Test 2** — Numbers with many ones in binary

```input
3
7
1023
1000
```

```output
11
2036
1994
```

**Test 3** — A large number next to a power of ten

```input
2
1000000
999999
```

```output
1999993
1999986
```

**Test 4** — The largest allowed values

```input
2
1000000000000000000
999999999999999999
```

```output
1999999999999999976
1999999999999999957
```

</details>

#### 04 · Close pairs

Read `n` and `d` (`1 ≤ n ≤ 2 · 10^5`, `0 ≤ d ≤ 2 · 10^9`), then `n` whole numbers between `-10^9` and `10^9`. Count the pairs of positions `i < j` with `|a[i] - a[j]| ≤ d`.

**Sample input**

```input
5 2
1 5 3 4 2
```

**Sample output**

```output
7
```

<details class="spoiler">
<summary>Hint for 04</summary>

All pairs are `2 · 10^10` steps. Sort the numbers first: the order of positions does not matter for a count of pairs. Then for each number, the numbers within `d` below it form one block at the left of it. Keep a left pointer that moves only to the right, and add `right - left` for each `right`. Use `<=`, not `<`, and `long long` for both the count and the differences.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A single number and `d = 0`

```input
1 0
5
```

```output
0
```

**Test 2** — Equal numbers with `d = 0`

```input
5 0
4 4 4 7 7
```

```output
4
```

**Test 3** — Differences larger than `int`

```input
4 2000000000
-1000000000 1000000000 0 7
```

```output
6
```

**Test 4** — Gaps exactly equal to `d`

```input
4 3
0 3 6 10
```

```output
2
```

</details>
