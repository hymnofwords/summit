## The 60-second version

When a program fails, save the input before you change the code. **Can you make the failure smaller?** Remove one case, one row or one value at a time while keeping the wrong result. Predict the first step where the program could go wrong and inspect the state there. After the fix, rerun both the small case and the original input.

- A verdict points to a symptom. If the failing input is visible, replay it. Otherwise start with the samples and try tiny cases, ties, extreme values and two cases in a row. The test number alone cannot tell you the cause ([[CON-03.01]]).
- Compile every program with `-Wall -Wextra -Wshadow` and read each warning before the first run. `=` in a condition, signed against unsigned, an unused variable and a missing `return` are real bugs often enough ([[CON-03.02]]).
- Undefined behaviour often prints a plausible answer. A checking build (`-D_GLIBCXX_DEBUG` and `-fsanitize=undefined`, plus ASan where it exists) stops at the first bad operation. It is many times slower, so use it on small inputs ([[CON-03.03]]).
- Debug prints go to `cerr`, never to `cout`. A `dbg` macro guarded by `-DLOCAL` vanishes from the submission. Two identical rows in a trail mean a loop that makes no progress ([[CON-03.04]]).
- `assert` states a precondition, an invariant or a postcondition. `-DNDEBUG` removes it, including any work inside the brackets, and a linear check inside a loop turns `O(n)` into `O(n²)` ([[CON-03.05]]).
- Hand-made edge cases: tiny, equal, extreme, big, and the sample twice in one input. Work out the expected answer by hand, never by running the program ([[CON-03.06]]).
- A stress test compares the fast solution with a slow, simple one on thousands of small random inputs with small values. Print the seed, stop at the first difference, shrink the input ([[CON-03.07]]).
- `gdb` needs `-g -O0`. For a crash: `run`, `bt`, `info locals`, `print`, `up`. For a wrong answer: `break`, `next`, `print`, `continue` ([[CON-03.08]]).
- A harness runs all tests with one command, compares token by token, reports the first difference, and returns a non-zero code on failure. Add a test for every bug you find ([[CON-03.09]]).

## Use this when

**You are on Ladder day 74 or 75.** Read [[CON-03.01]] to [[CON-03.05]] on the first day and [[CON-03.06]] to [[CON-03.09]] on the second. Then work the four tasks below, and go back to the problems where you received Wrong answer or Runtime error and run the loop on them.

**A submission failed and you do not know why.** Start with the verdict table: [[CON-03.01]].

**The sample passes and a later test fails.** Check overflow first, then make edge cases: [[CON-03.06]], then a brute force: [[CON-03.07]].

**The program crashes, or ends with a strange exit code.** Use the checking build, then `gdb`: [[CON-03.03]], [[CON-03.08]].

**The program never stops.** Print the loop variables to `cerr` and look for repeated rows: [[CON-03.04]].

**You changed one thing and an older test broke.** You need a harness and a folder of tests: [[CON-03.09]].

**Not this article:**
- What each verdict means and how a judge works: [[CON-01]].
- The full stress-testing pipeline, with validators and checkers: [[CON-08]].
- How to read the compiler's flags in general: [[LNG-01]].
- Edge-case thinking while you *write* a condition: [[LNG-06]].

## When you're stuck on a problem like this

Walk down these eight checks in order. Stop at the first one that exposes the bug.

1. **What is the verdict and the test number?** Test 1 or 2 means the idea or the reading. Later means a special case ([[CON-03.01]]).
2. **Does the program compile without warnings at** `-Wall -Wextra -Wshadow`**?** Read the first one first ([[CON-03.02]]).
3. **Could any value pass** `2·10⁹`**?** Look at sums, products and squares, and use `long long` ([[CON-03.01]]).
4. **Is any variable carried from one test to the next?** Run the sample twice in one input ([[CON-03.06]]).
5. **Does the checking build stop anywhere?** Run it on the sample and on your own tests ([[CON-03.03]]).
6. **What does the program print on the smallest input?** `n = 1`, all equal, extreme values ([[CON-03.06]]).
7. **Does a brute force disagree on small random inputs?** If yes, shrink the input and trace it ([[CON-03.07]]).
8. **Where exactly does it go wrong?** Print the values with `dbg`, or stop with `gdb` and look ([[CON-03.04]], [[CON-03.08]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Warnings on | `g++ -std=c++20 -O2 -Wall -Wextra -Wshadow file.cpp` |
| A checking build | `g++ -std=c++20 -O1 -g -D_GLIBCXX_DEBUG -fsanitize=undefined -fsanitize-undefined-trap-on-error file.cpp` |
| Full sanitizer reports (Linux, WSL) | `-fsanitize=address,undefined -g` |
| A print that is not part of the answer | `cerr << "lo = " << lo << '\n';` |
| Debug prints that vanish | `#ifdef LOCAL … #define dbg(x) … #else #define dbg(x) ((void)0) #endif`, compile with `-DLOCAL` |
| State an assumption | `assert(is_sorted(a.begin(), a.end()));` once, before the loop |
| Time a phase | `auto t = chrono::steady_clock::now();` … subtract at the end |
| Build for the debugger | `g++ -std=c++20 -g -O0 file.cpp -o prog` |
| Debug a crash | `gdb ./prog`, then `run < in.txt`, `bt`, `info locals`, `print x`, `up` |
| Debug a wrong answer | `break f`, `run`, `next`, `print x`, `continue` |
| Compare two programs on random input | a loop: `./gen $i > in; ./fast < in > o1; ./brute < in > o2; cmp -s o1 o2` |
| Compare ignoring spaces | `diff -wq got.txt want.txt` |
| Exit code | `echo $?` (bash), `$LASTEXITCODE` (PowerShell), `echo %errorlevel%` (cmd) |

**Numbers to remember.** `int` holds up to about `2.1 · 10⁹`. A stress test: `n ≤ 8`, values `0` to `5`, a few thousand rounds. Compile with `-O0` for `gdb` and `-O2` for timing. The checking build can be around 30 times slower.

**The three most common bugs.** An `int` accumulator for a big sum. A variable that is not reset between tests. A loop that reads one element past the end.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They are about *debugging tools turned into programs*: finding the first difference between two lists (01), verifying a claimed sort (02), finding the first step that leaves a safe range (03), and validating a test file (04). These are the programs you would write for your own checker. Plan about an hour and a half for all four.

**Run your code locally.** Open `learn/work/CON-03/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · First difference

Read `n` and `m` (`1 ≤ n, m ≤ 2 · 10^5`), then `n` whole numbers (list A) and `m` whole numbers (list B), each between `-10^9` and `10^9`. Print the first position, counting from 1, where the two lists differ. If one list is a prefix of the other, print the length of the shorter list plus 1. If the lists are identical, print `0`.

**Sample input**

```input
5 5
1 2 3 4 5
1 2 9 4 5
```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 01</summary>

Compare the lists position by position, but only up to the shorter length, which is `min(n, m)`. If no difference is found in that range, the lists share a prefix. They are identical only when `n == m`. Otherwise the first position that does not exist in the shorter list is `min(n, m) + 1`. Read all numbers before you decide anything, or the input is left half read.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — Identical lists

```input
3 3
1 2 3
1 2 3
```

```output
0
```

**Test 2** — One list is a prefix

```input
3 5
1 2 3
1 2 3 4 5
```

```output
4
```

**Test 3** — The longer list comes first

```input
5 3
1 2 3 4 5
1 2 3
```

```output
4
```

**Test 4** — Opposite extremes

```input
4 4
-1000000000 1000000000 0 0
1000000000 -1000000000 0 0
```

```output
1
```

</details>

#### 02 · Verify the sort

Read `n` (`1 ≤ n ≤ 2 · 10^5`), then `n` whole numbers (the original list) and `n` whole numbers (the claimed result of sorting it), all between `-10^9` and `10^9`. Print `NOT SORTED i` if the claimed list goes down at position `i`: the first `i` (counting from 1) for which `claimed[i] < claimed[i-1]`. Otherwise print `OK` if the claimed list holds exactly the same numbers as the original, and `DIFFERENT NUMBERS` if it does not.

**Sample input**

```input
5
3 1 4 1 5
1 1 3 4 5
```

**Sample output**

```output
OK
```

<details class="spoiler">
<summary>Hint for 02</summary>

Do the two checks in the order given. First scan the claimed list once for a drop. If there is none, the claimed list is sorted, so sort a copy of the *original* and compare it with the claimed list element by element. Two lists hold the same numbers exactly when their sorted copies are equal. Comparing the sums, or only the minimum and maximum, is not enough: `1 4` and `2 3` have the same sum.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — Sorted backwards

```input
3
1 2 3
3 2 1
```

```output
NOT SORTED 2
```

**Test 2** — A number was replaced

```input
3
3 1 2
1 2 4
```

```output
DIFFERENT NUMBERS
```

**Test 3** — Same sum, different numbers

```input
2
1 4
2 3
```

```output
DIFFERENT NUMBERS
```

**Test 4** — One number

```input
1
5
5
```

```output
OK
```

</details>

#### 03 · First broken step

Read `L`, `s` and `q` (`0 ≤ s ≤ L ≤ 10^18`, `1 ≤ q ≤ 2 · 10^5`). A value starts at `s`. Then `q` operations follow, each a line with a sign and a number `x` (`0 ≤ x ≤ 10^18`): `+ x` adds `x`, `- x` subtracts `x`, `* x` multiplies by `x`. After every operation the value must still be between `0` and `L`, both included. Print the number of the first operation, counting from 1, after which it is not. If it never leaves the range, print `0`.

**Sample input**

```input
10 4 4
+ 3
* 2
- 5
- 20
```

**Sample output**

```output
2
```

<details class="spoiler">
<summary>Hint for 03</summary>

Simulate the operations and test the range after each one. The trap is the size: a product of two numbers near `10^18` is about `10^36`, well beyond a 64-bit `long long`. Signed overflow makes a subsequent range check unreliable. Keep the value in `__int128`, which holds about `1.7 · 10^38`. Stop at the first operation that breaks the range, so the value never grows beyond `10^18 · 10^18`.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — Never leaves the range

```input
10 0 3
+ 5
* 2
- 10
```

```output
0
```

**Test 2** — Exactly at the limit, then over

```input
10 5 2
+ 5
+ 1
```

```output
2
```

**Test 3** — Going below zero

```input
5 3 2
- 3
- 1
```

```output
2
```

**Test 4** — A product that wraps in 64 bits

```input
1000000000000000000 4294967296 1
* 4294967296
```

```output
1
```

</details>

#### 04 · Validate the test

Read `nmax` and `vmax` (`1 ≤ nmax, vmax ≤ 10^9`). The rest of the input is the text of a test file made of whole numbers that fit in 64 bits: first a number `n`, then the numbers of the test. There may be no numbers at all. Print one answer, using the first rule that applies:

- `BAD N` if `n` is missing, or not between `1` and `nmax`;
- `TOO FEW` if fewer than `n` numbers follow `n`;
- `OUT OF RANGE i` if the first number outside `-vmax .. vmax` is the `i`-th one (counting from 1);
- `TOO MANY` if there are numbers after the `n`-th;
- `OK` otherwise.

The file has at most `2 · 10^5` numbers after `n`, and `n` itself may be larger than that.

**Sample input**

```input
5 10
3
1 2 3
```

**Sample output**

```output
OK
```

<details class="spoiler">
<summary>Hint for 04</summary>

Read every number into a vector of `long long` until the input ends (`while (cin >> x)`). The first entry is `n`. Then apply the rules in the order of the list: the first one that fits decides. Count the numbers after `n` to check *few* and *many*, and walk through the first `n` of them to find the first out-of-range value. Use `long long` for every comparison: a value such as `4294967297` would wrap in an `int` and pass the range check by accident.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — Too few numbers

```input
5 10
3
1 2
```

```output
TOO FEW
```

**Test 2** — Too many numbers

```input
5 10
2
1 2 3
```

```output
TOO MANY
```

**Test 3** — The last number is out of range

```input
5 10
4
10 -10 10 -11
```

```output
OUT OF RANGE 4
```

**Test 4** — A value beyond 32 bits

```input
2 1000000000
2
4294967297 1
```

```output
OUT OF RANGE 1
```

</details>
