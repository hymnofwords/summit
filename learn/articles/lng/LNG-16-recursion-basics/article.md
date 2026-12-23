## The 60-second version

A recursive call hands a smaller version of the task to the same function. **What gets smaller, and what happens when it runs out?** The base case answers directly. Each other call must make progress towards it. Count all calls when estimating work, but follow the longest chain of unfinished calls when estimating stack depth.

- A recursive function has a **base case**, an input so small that it is answered at once, and a **recursive case** that calls the function on a smaller input and builds its answer from the result ([[LNG-16.01]]).
- Every unfinished call has a **frame** on the call stack with its own parameters and locals. Work before the call happens going down. Work after the call happens coming up, in the reverse order ([[LNG-16.02]]).
- Plain `fib(n)` makes about `1.6^n` calls. A memo table or a loop makes it `O(n)`. Halving the exponent makes `a^e` take `log₂ e` calls, and `a^e mod m` needs `% m` after each product ([[LNG-16.03]]).
- To build all subsets or strings, decide one position per call: choose, recurse, un-choose. Subsets give `2^n` leaves, strings over `k` letters give `k^n` ([[LNG-16.04]]).
- Estimate the space for waiting calls by multiplying the largest depth by the bytes per frame. At 60 bytes per call, a million levels need about 60 MB. The stack here has about 2 MB ([[LNG-16.05]]).
- Tail recursion becomes a loop by overwriting the parameters. A tree walk becomes a loop with your own `vector` as the stack. Subsets for `n` below about 30 become a loop over bit masks ([[LNG-16.06]]).

## Use this when

**You are on Ladder day 60.** Read [[LNG-16.01]] and [[LNG-16.02]]. Then write `sumTo`, `digitSum` and `gcd` from memory, and trace one of them on paper with the frames.

**You are on Ladder day 61.** Read [[LNG-16.03]], then solve task 01 (`Staircase`) and task 02 (`Fast power`). Focus on the memo or the loop for the first, and on the single recursive call for the second.

**You are on Ladder day 62.** Read [[LNG-16.04]], then solve task 03 (`Subset sums`) and task 04 (`Strings without repeats`). Focus on `push_back` and `pop_back` in pairs, and on the order in which strings come out.

**You are on Ladder day 63.** Read [[LNG-16.05]]. Run a deep recursion on your machine and find the depth where it dies.

**You are on Ladder day 64.** Read [[LNG-16.06]], then write loop versions of tasks 01 and 03 and compare them with the recursive ones on random inputs.

**The program works on small tests and gives Runtime error on the largest.** Think about the stack depth first: [[LNG-16.05]].

**The program is correct and too slow, and it calls itself twice.** Count the calls. If the same arguments repeat, add a memo: [[LNG-16.03]].

**You need all subsets, strings or choices of** `k` **items.** Use the take-or-leave tree: [[LNG-16.04]].

**Not this article:**
- Backtracking with permutations and pruning on a larger scale: [[SRC-04]].
- Matrix powers for Fibonacci with huge `n`: [[ALG-01]].
- Standard library containers, such as `stack` and `set`: [[LNG-17]].
- Breadth-first search with a queue: [[GR-01]].

## When you're stuck on a problem like this

Walk down these eight checks in order. Stop at the first line that exposes the bug.

1. **Is there a base case, and is it the first thing in the function?** Write it before anything else ([[LNG-16.01]]).
2. **Does every call get strictly closer to the base case?** Check what happens to the argument, also for `0` and for negative input ([[LNG-16.01]]).
3. **Is the answer used?** `return n + f(n - 1);` and not `f(n - 1);` alone ([[LNG-16.01]]).
4. **Does the function call itself twice with the same arguments?** Count the calls for `n = 30`, then add a memo or a loop ([[LNG-16.03]]).
5. **Can a product overflow?** `21!` and `F(93)` do not fit in `long long`. Take `% m` after each product ([[LNG-16.03]]).
6. **Does each** `push_back` **have its** `pop_back`**?** The working list is shared by all calls ([[LNG-16.04]]).
7. **How deep can the recursion go on the worst input?** A path of `10^6` nodes means `10^6` frames ([[LNG-16.05]]).
8. **Can the recursion be a loop?** Tail calls, tables and tree walks all can ([[LNG-16.06]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| A recursive function | base case first, then `return …f(smaller)…;` |
| Sum of `1 … n` | `if (n == 0) return 0; return n + sumTo(n - 1);` |
| Greatest common divisor | `if (b == 0) return a; return gcd(b, a % b);` |
| Fibonacci with a memo | `if (memo[n] != -1) return memo[n];` then store the answer |
| Fibonacci with a loop | two variables `a`, `b`, move the pair forward `n` times |
| Fast power | `half = pw(a, e / 2, m); res = half * half % m; if (e % 2) res = res * a % m;` |
| All subsets | `go(i + 1);` then `chosen.push_back(item[i]); go(i + 1); chosen.pop_back();` |
| All strings of length `n` over `k` letters | a loop over the letters with `push_back`, call, `pop_back` |
| Skip a bad branch | `if (bad) continue;` before the call |
| Count only | pass the remaining sum instead of the list |
| Subsets by loop | `for (int mask = 0; mask < (1 << n); ++mask)` and test `mask >> i & 1` |
| Tree walk without recursion | `vector<int> todo{root};` then `back()`, `pop_back()`, push the children |
| Tail recursion as a loop | `while (b != 0) { r = a % b; a = b; b = r; }` |

**Numbers to remember.** The stack is about 2 MB here, so about `30,000` levels at 60 to 100 bytes per frame. `20!` is the largest factorial in a `long long`, and `F(92)` is the largest Fibonacci number. A set of `n` items has `2^n` subsets, and `2^20` is about a million. Plain `fib(40)` makes over 330 million calls. Fast power on `e = 10^18` makes 61 calls.

**The three most common bugs.** A missing base case. Two recursive calls where one would do, or no memo. A recursion that is a million levels deep.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise a recursion with a table or a loop (01), a halving power with a modulus (02), a take-or-leave recursion that counts (03) and building strings with a skipped branch (04). Plan about an hour and a half for all four.

**Run your code locally.** Open `learn/work/LNG-16/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Staircase

Read `n` (`1 ≤ n ≤ 90`). A staircase has `n` steps. You climb one or two steps at a time. Print how many different sequences of climbs reach exactly the top. The answer fits in a `long long`.

**Sample input**

```input
1
```

**Sample output**

```output
1
```

<details class="spoiler">
<summary>Hint for 01</summary>

Think about the last move: it was one step from stair `n − 1` or two steps from stair `n − 2`. So `ways(n) = ways(n − 1) + ways(n − 2)`, with `ways(0) = ways(1) = 1`. Do not call it twice for each level. Use a loop with two variables, or a memo table.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — The smallest staircase, two steps

```input
2
```

```output
2
```

**Test 2** — Five steps

```input
5
```

```output
8
```

**Test 3** — Fifty steps, too many for plain recursion

```input
50
```

```output
20365011074
```

**Test 4** — The largest staircase

```input
90
```

```output
4660046610375530309
```

</details>

#### 02 · Fast power

Read `q` (`1 ≤ q ≤ 100`), then `q` lines with three whole numbers `a`, `e` and `m`, where `0 ≤ a ≤ 10^9`, `0 ≤ e ≤ 10^18` and `1 ≤ m ≤ 10^9`. For each line print `a` to the power `e`, modulo `m`. Take `a^0 = 1`, also for `a = 0`. Every number is `0` modulo `1`.

**Sample input**

```input
3
2 10 1000
3 0 7
10 5 1
```

**Sample output**

```output
24
1
0
```

<details class="spoiler">
<summary>Hint for 02</summary>

Halve the exponent: `a^e = (a^(e/2))²`, and one more `a` when `e` is odd. Call the function once and keep the result in a variable. The product of two numbers below `m` is below `10^18`, so it fits in a `long long`. The base case returns `1 % m`.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — The largest exponent and a prime modulus

```input
1
1000000000 1000000000000000000 999999937
```

```output
306034211
```

**Test 2** — Exponent zero, and zero as the base

```input
3
0 0 1000
0 5 9
5 0 1
```

```output
1
0
0
```

**Test 3** — The modulus is one

```input
1
7 1000000000000000000 1
```

```output
0
```

**Test 4** — Big base and exponent, together with a small case

```input
2
999999999 999999999999999999 1000000000
5 3 13
```

```output
999999999
8
```

</details>

#### 03 · Subset sums

Read `n` and `S` (`1 ≤ n ≤ 20`, `0 ≤ S ≤ 10^9`), then `n` positive whole numbers, each at most `10^9`. Print how many subsets of the numbers, chosen by position, have the sum `S`. The empty subset has the sum `0`. Equal numbers at different positions give different subsets.

**Sample input**

```input
4 5
1 2 3 4
```

**Sample output**

```output
2
```

<details class="spoiler">
<summary>Hint for 03</summary>

Decide the items one by one. For item `i`, either leave it out, or take it and lower the remaining sum by its value. When all items are decided, count one if the remaining sum is `0`. The sum of up to twenty numbers can reach `2 · 10^10`, so keep it in a `long long`.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — Target zero: only the empty subset

```input
3 0
3 1 4
```

```output
1
```

**Test 2** — Equal numbers at different positions

```input
5 7
7 7 7 7 7
```

```output
5
```

**Test 3** — Twenty ones, and all choices of ten

```input
20 10
1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1
```

```output
184756
```

**Test 4** — A target nobody can reach

```input
4 100
5 6 7 8
```

```output
0
```

</details>

#### 04 · Strings without repeats

Read `n` and `k` (`1 ≤ n ≤ 6`, `2 ≤ k ≤ 4`). Print all strings of length `n` over the first `k` lower-case letters in which no two neighbouring letters are equal, one per line, in alphabetical order.

**Sample input**

```input
3 2
```

**Sample output**

```output
aba
bab
```

<details class="spoiler">
<summary>Hint for 04</summary>

Build the string one letter at a time with `push_back` and `pop_back`. Before adding a letter, skip it if it equals the last letter. Loop over the letters in alphabetical order, and the strings come out in alphabetical order without sorting. Print at the base case, when the string has `n` letters.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — Length one: every letter

```input
1 3
```

```output
a
b
c
```

**Test 2** — Length two, three letters

```input
2 3
```

```output
ab
ac
ba
bc
ca
cb
```

**Test 3** — Length four, three letters

```input
4 3
```

```output
abab
abac
abca
abcb
acab
acac
acba
acbc
baba
babc
baca
bacb
bcab
bcac
bcba
bcbc
caba
cabc
caca
cacb
cbab
cbac
cbca
cbcb
```

**Test 4** — The largest case, `972` lines

For input `6 4`, the first letter has four choices and every later letter has three. Expect `4 × 3^5 = 972` lines. The first is `ababab`, the last is `dcdcdc`. The local checker compares the entire sequence, including its order.

</details>
