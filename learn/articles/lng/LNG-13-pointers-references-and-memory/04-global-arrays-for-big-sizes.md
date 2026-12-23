---
id: LNG-13.04
title: "Global arrays for big sizes"
level: L1
hard: false
prereqs: [LNG-13.03, LNG-10.04]
cues: ["global arrays for big sizes", "static storage", "zero-initialised", "const int MAXN", "reset per test case", "memset", "stale data", "version stamp", "static local array"]
---

### Where do a million counters go?

A problem says that badge numbers go up to `1 000 000`, and you want one flag per badge. The last section showed that a local array of that size is risky. Two safe homes remain. One is a `vector`. The other is a **global array**, declared outside every function.

Open the source of many strong contest programs and you will see lines like these near the top:

```text
const int MAXN = 200005;
int a[MAXN], cnt[MAXN];
```

That style has real advantages. It also has one famous trap: the array remembers everything, including the previous test case. This section covers when a global array is the right tool, how to choose its size, and how to reset it without making the program too slow.

> [!picture]
> **Everyday picture: a wall of pigeonholes in a hotel lobby.** The builders put up the wall before the hotel opens. Every hole has a number and starts empty. All staff can reach it. Nobody takes it down between guests, so a letter left behind by Monday's guest is still there on Tuesday.
>
> | In the hotel | In C++ |
> |---|---|
> | The wall, built before opening time | A global array, there before `main` starts |
> | Every hole starts empty | All elements start at `0` or `false` |
> | The number of holes is fixed by the plan | The size is a constant in the source code |
> | All staff can reach the wall | Every function below the declaration can use it |
> | It is not on anybody's desk | It does not use the stack |
> | Monday's letter found on Tuesday | Values left over from the previous test case |
> | Emptying only the holes you used | Resetting the touched positions |

![A million flags: test one touches positions 3, 7 and 9, and the reset loop clears only those](img/global-array.svg)

### The idea in plain words

Variables declared outside all functions live in **static storage**. The space is part of the program from the start. It does not come from the stack, so a large array there cannot overflow the stack. It does not come from the heap either, so nothing has to be requested.

In return, you decide the size while writing the program. You cannot wait to see `n`. So you read the constraints, take the largest value and reserve enough for that.

### The precise version

A variable has static storage if it is declared outside all functions, or inside a function with the word `static`. Such a variable has four properties:

1. It exists from before `main` starts until the program ends.
2. If you give no starting value, it is set to zero: `0`, `0.0`, `false` or `nullptr`.
3. Its size must be a constant known to the compiler.
4. There is one of it. All calls share it.

The second property is a promise of the language, not luck. Compare the three ways to get five zeros:

{{code: LNG-13/zeros.cpp}}

{{code: LNG-13/zeros.run.md}}

The output looks the same for all three, but for different reasons. The global `table` is zero because of the rule above. The vector is zero because its constructor fills it. The local array is zero only because of the `= {}`. Remove that and its content is rubbish.

### Choosing the size

Take the largest value that you will use **as an index**, and add one. Counting from `0` to `1 000 000` needs `1 000 001` places. This is the most common off-by-one error with global arrays.

Two cases look alike and are different:

| The array is indexed by | Constraint | Size needed |
|---|---|---:|
| position, `0` to `n − 1` | `n ≤ 200 000` | `200 000` |
| position, `1` to `n` | `n ≤ 200 000` | `200 001` |
| value | values up to `1 000 000` | `1 000 001` |
| a sum of two values | values up to `1 000 000` | `2 000 001` |

Many people add a small margin such as `+ 5`. That is a reasonable habit for neighbours such as `a[n + 1]`. It is no cure for an index that is really out of range.

Write the size once, as a named constant. `const int MAXV = 1'000'000;` followed by `bool seen[MAXV + 1];` says what the number means. Seven copies of `1000001` do not.

If values can reach `10^9`, no array indexed by value will do. A billion `int` counters need about 3,815 MB. Then you compress the values or use a `map` ([[LNG-15]]).

### Example 1: counting different badges

Each test case gives a list of badge numbers from `0` to `1 000 000`. How many different badges are there?

{{code: LNG-13/snippets.cpp region=global-seen}}

The first loop marks a badge the first time it appears. Follow it for the list `3 7 9 7`:

| Badge | `seen` before | Action | `distinct` |
|---:|---|---|---:|
| `3` | `false` | mark it | `1` |
| `7` | `false` | mark it | `2` |
| `9` | `false` | mark it | `3` |
| `7` | `true` | nothing | `3` |

The second loop is the important one. It walks over the same list again and clears exactly the flags that this test could have set. After it, the whole table is back to `false`, and the next test starts clean.

### The trap: the second test case

Leave the second loop out and the sample with one test still passes. Now give it two tests: first `3 7`, then `7 8`. In the second test, badge `7` is already marked. The program reports `1` different badge where the answer is `2`.

Symptoms like "the first test case is right and later ones are wrong" nearly always mean leftover data. Check global arrays first, then global counters.

There are three ways to handle it:

1. **Clear what you touched.** The loop above. It costs `O(n)` per test.
2. **Clear everything.** `fill(begin(seen), end(seen), false)` before each test. It costs `O(MAXV)` per test.
3. **Stamp with the test number.** Store which test saw the badge last, and never clear.

> [!why]
> **Why clearing everything can be too slow.** The statement usually promises that the sum of all `n` is at most `200 000`. It does not promise a small number of tests. There may be `t = 100 000` tests with `n = 2`. Clearing a table of `1 000 001` entries each time costs about `10^5 · 10^6 = 10^11` writes, which takes far longer than any time limit. Clearing only what each test touched costs `n₁ + n₂ + ⋯ + n_t`, the sum of all sizes, so at most `200 000` writes in total. The bound on the sum of `n` protects you only if the work per test depends on `n` and on nothing larger.

### Example 2: the stamp trick

Clearing can be avoided completely. Number the tests `1, 2, 3, …` and store in `lastTest[v]` the number of the latest test that contained `v`.

{{code: LNG-13/distinct.contest.cpp}}

A badge is new in this test exactly when its stamp differs from the current test number. Old stamps do no harm, because they carry old numbers. The array starts at `0`, and tests start at `1`, so nothing looks seen at the beginning.

The stamp needs an `int` per value where a flag needs one byte. In return there is no second loop, and no way to forget it. Both programs were compared with a `set` on a thousand random inputs with several tests each.

### A table that never changes

Some tables are the same for every test: prime flags, factorials, powers of two. These are ideal for static storage. Build them once, then only read. No reset is needed, because nothing in them depends on the test.

You may hide such a table inside the function that uses it, with `static`:

{{code: LNG-13/snippets.cpp region=static-local}}

The name `spf` is visible only inside the function. The array still exists for the whole run, starts at zero, and does not use the stack. The first call fills it with the smallest prime factor of every number. Later calls read one entry. The method is called a sieve, and [[NT-02]] explains it. Here only the storage matters.

### Global array or vector?

| Question | Global array | `vector` |
|---|---|---|
| Safe for large sizes? | yes | yes |
| Size known when? | while compiling | while running |
| Starts at zero? | yes, once | yes, every time you create it |
| Fresh for each test case? | no, you must reset it | yes, if declared inside `solve()` |
| Reports a wrong index in the checking build? | not reliably | yes |
| Extra cost | none | one heap request |

A `vector` declared inside `solve()` avoids the leftover problem by design. For arrays sized by `n`, that is the best default. Global arrays win when the size depends on the **values** and not on `n`, because creating a million-element vector for each of many tests would be as slow as clearing everything.

A third option combines both: a global `vector<int> cnt;`, resized once at the start of `main`. It lives outside the functions and still knows its size.

### Two-dimensional tables

For a fixed limit such as `1000 × 1000`, `int g[1001][1001];` outside the functions is short and fast. For a limit on the product, such as `n · m ≤ 10^6`, it does not work. There `n` could be `10^6` with `m = 1`, or the other way round. No single pair of constants covers both without wasting memory.

A flat vector with computed positions does cover both:

{{code: LNG-13/snippets.cpp region=flat-grid}}

`at(r, c)` returns a reference, so `g.at(2, 1) = 8;` writes into the table. The cast to `size_t` comes before the multiplication, so that a large product is not computed as an `int`.

### Example problem: loudest hour

A day has `86 400` seconds. Each of `n` visitors arrives at one second and leaves at another, and you want the largest number of visitors present at once. The array is indexed by **time**, not by visitor, so its size is `86 401`, whatever `n` is. Declare `int change[86'401];` globally, add `1` at each arrival and subtract `1` at each departure, then take a running sum.

With one test case, this needs no reset. With `t` tests of few visitors each, reset only the seconds that were touched. The final running sum still walks over the whole day for every test, though. If `t` is large, sort the events and skip the empty seconds. Once more the question is the same: does the work per test depend on `n`, or on the table?

### What it costs

Reading and writing a global array costs the same as any other array. A large zeroed global array makes neither the program file bigger nor the start slower in a way you would notice. The system typically provides the memory piece by piece when it is first touched. Some judges count only touched memory against the limit and others count everything. Plan as if everything counts.

### Where the picture breaks

A letter in the wrong hole annoys one guest. An index beyond the end of a global array may hit a *different* global array, because they often stand side by side. The program goes on with a changed value in an unrelated variable. Such bugs are hard to find, so check the size before anything else.

Also, a wall has to be built by somebody. A zeroed global array is closer to a promise: "this many holes, all empty". The system provides real memory when you use it.

Last, sharing is good for pigeonholes and risky for programs. If a function changes a global array, its callers cannot see that from the call. For small helper values, parameters are still the better choice.

### Common mistakes

> [!watch]
> **Not resetting between test cases.** Symptom: the first test is right and later ones are wrong. Cause: the array keeps the old values. Fix: clear the touched positions at the end of each test, or use a stamp.

> [!watch]
> **Clearing the whole table for every test.** Symptom: time limit exceeded on an input with many tiny tests. Cause: the cost is the number of tests times the table size. Fix: clear only what you used.

> [!watch]
> **Size one too small.** Symptom: wrong answers or a crash only when the largest value appears. Cause: `bool seen[1000000]` has no position `1000000`. Fix: largest index plus one.

> [!watch]
> **Sizing by** `n` **and indexing by value.** Symptom: random crashes, although `n` is small. Cause: the array has `n` places, but the values go up to `10^6`. Fix: ask what the index means, then take that limit.

> [!watch]
> **A local variable with the same name.** Symptom: the global array stays empty. Cause: `int cnt[26];` inside the function hides the global `cnt`. Fix: compile with `-Wshadow`, and use different names.

> [!watch]
> **Using** `memset` **with a value other than 0 or −1.** Symptom: `memset(a, 1, sizeof a)` fills the array with `16 843 009`. Cause: it sets every byte to 1, not every `int`. Fix: `fill(begin(a), end(a), 1)`.

> [!watch]
> **Giving a global a name from the library.** Symptom: errors such as "reference to `count` is ambiguous". Cause: `using namespace std;` brings in functions with that name. Fix: choose `cnt`, `data_` or any name of your own.

### Check yourself

1. **Q1:** Values lie between `−500` and `500`. What size do you need for an array indexed by value, and which index does `v` use?

<details class="answer">
<summary>Show answer</summary>

There are `1001` different values. Use the index `v + 500`, which runs from `0` to `1000`, with size `1001`.

</details>

2. **Q2:** There are `t = 50 000` tests, and the table has `10^6` entries. How many writes does clearing everything cost?

<details class="answer">
<summary>Show answer</summary>

Clearing every entry costs `50,000 · 10^6 = 50,000,000,000` writes. If a test only touches 20 distinct entries, recording and clearing those positions instead takes 20 resets per test, or one million resets in total.

</details>

3. **Q3:** Why can the stamp version start counting tests at `1` but not at `0`?

<details class="answer">
<summary>Show answer</summary>

The array starts at `0`. If the first test had number `0`, every badge would look as if it had already been seen in that test.

</details>

4. **Q4:** `static int calls = 0; ++calls;` stands inside a function that runs three times. What is `calls` after that?

<details class="answer">
<summary>Show answer</summary>

The value is 3. The local static variable is initialised once, and its value survives each return. Each call therefore increments the previous count. An ordinary local `int calls = 0;` would start over at zero on every call.

</details>

5. **Q5:** The limits are `n, m ≥ 1` and `n · m ≤ 10^6`. Why is a global `int g[1000][1000];` wrong?

<details class="answer">
<summary>Show answer</summary>

`n` alone may be as large as `10^6`, with `m = 1`. Row `5000` does not exist in that array. Use a flat vector of `n · m` elements.

</details>

6. **Q6:** The table has `10^6` entries, and test number `k` uses only the first `n` of them. The sum of all `n` is at most `10^6`. How do you clear, and what does it cost in all?

<details class="answer">
<summary>Answer</summary>

Clear only the entries 0 to `n` that the test uses, for example with `fill(a, a + n + 1, 0)`. In all, that is about `10^6` writes, no matter how many tests there are.

</details>

### Variants and extensions

- **Undo lists.** Keep a vector of the positions you changed. At the end of the test, reset exactly those. This helps when the touched positions differ from the input values.
- **Counting sort.** A table indexed by value gives sorted output without comparisons ([[LNG-10.04]]).
- **Offsets for negative indices.** Add a constant so that the smallest value lands at `0`.
- **Sentinels.** One extra row and column around a grid, filled with "wall", removes the checks at the border.

### What to practise next

- **Drill 1:** take an old solution with one test case, wrap it for `t` tests, and list every global that needs a reset.
- **Drill 2:** write the badge counter with a stamp, without looking at the code above.
- **Drill 3:** solve practice problem 03, "Badges at the door".

### Quick recap

- A global array does not use the stack and starts at zero, once.
- Its size is the largest index plus one. Ask whether the index is a position or a value.
- Between test cases, clear the positions you touched, or use a stamp.
- The work per test should depend on `n`, not on the size of the table.
- For arrays sized by `n`, a `vector` inside `solve()` is the safer default.
