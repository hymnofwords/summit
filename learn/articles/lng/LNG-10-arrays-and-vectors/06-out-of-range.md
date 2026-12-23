---
id: LNG-10.06
title: Out-of-range errors and how to find them
level: L1
hard: false
prereqs: [LNG-10.05]
cues: ["wrong answer on a hidden test", "runtime error", "works on my machine", "index out of bounds", "_GLIBCXX_DEBUG", "vector at()", "huge index in the error message"]
---
> [!story]
> Your program passes all three samples. You submit it, and the verdict comes back: "Wrong answer on test 7". You stare at the code. Every line looks right. You run the samples again: still correct.
>
> A very common cause is an index that goes one step outside the array. Nothing stops it. The program reads a value that belongs to something else, and on the samples that value happened to be harmless. On test 7 it was not.
>
> This section shows what really happens when an index is out of range, why C++ lets it happen, and, most usefully, how to make the computer tell you exactly where it happened, in seconds instead of hours.

### The picture: opening the neighbour's locker

> [!picture] Opening the neighbour's locker
> Your row of lockers from [[LNG-10.01]] is not alone in the corridor. Right after your last locker, the next person's row begins, with no wall in between. Nobody checks your locker numbers. If you ask for locker 7 on a row of 7 (numbers 0 to 6), you open the first locker of your neighbour's row. If you take something out, you get their belongings and think they are yours. If you put something in, your neighbour later finds their things replaced and has no idea why. And if you walk past the end of the whole corridor, a security guard stops you and throws you out of the building.
>
> | In the corridor | In the program |
> |---|---|
> | Your row of lockers | Your array or vector |
> | Locker 7 on a row of 0 to 6 | `a[7]` on an array of size 7 |
> | The neighbour's row, right next to yours | Other variables stored next to your array |
> | Taking out the neighbour's belongings | Reading a garbage value and using it as data: a wrong answer |
> | Putting your things in the neighbour's locker | Writing past the end and silently changing another variable |
> | The security guard at the end of the corridor | The operating system stopping the program: "Runtime error" |
> | Nobody checking locker numbers | C++ does not check indices unless you ask it to |
> | Hiring a doorman who checks every number | `at()`, the checking build, and the sanitizer |
>
> The picture has limits, listed under "Where the picture breaks".

### The idea in plain words

Ordinary array indexing gives you no automatic bounds check. Access outside the array is **undefined behaviour**. The program might crash, change an unrelated value or appear to work. A checking build can catch many of these mistakes. Always check the index before using it.

### A tiny example by hand

Here is the neighbour's locker in action. Take the 2 × 3 table `g` from [[LNG-10.05]], holding 1 2 3 in row 0 and 4 5 6 in row 1. Row 0 has columns 0, 1 and 2. The program then writes `g[0][3] = 99`: column 3 of row 0, which does not exist. This table was printed by that program, built with no checks and no optimisation:

{{trace: LNG-10/neighbour.trace.md}}

The write to `g[0][3]` changed `g[1][0]` from 4 to 99. The two rows of a plain 2D array are stored as one strip, so the box after the end of row 0 is the first box of row 1. Your neighbour's locker.

This table shows what happened **on this machine, with these flags**. Because it is undefined behaviour, a different compiler or different flags may do something else. Built with `-fsanitize=undefined`, the same program stopped at the bad write instead: Git Bash reported "Illegal instruction". Stopping at the bad line is exactly what you want while testing.

> [!pause] Quick check
> In the same table, which element would `g[1][-1] = 0` change, if nothing stopped it?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `g[0][2]`, the 3. Row 1 starts right after the last box of row 0, so one step before the start of row 1 is the last box of row 0. It is still a bug: the index −1 is out of range for row 1.
>
> </details>

![A write past the end of row 0 lands on the first box of row 1](img/neighbour.svg)

### The precise version

**What can happen after an out-of-range access.** Any of these, and which one you get can change with the compiler, the flags, the input, or even the time of day:
1. **It seems to work.** The value read happens to be harmless. This is the most dangerous outcome, because the bug survives your testing.
2. **A wrong answer.** A garbage value is used as data.
3. **Another variable changes.** A write lands on some other variable. The symptom then appears in a completely different part of the program.
4. **A crash**, often reported by a judge as "Runtime error". On Windows the exit code is usually 3221225477, which is the access-violation code 0xC0000005 written in decimal.
5. **Strange optimisation effects.** The compiler is allowed to assume undefined behaviour never happens. With `-O2`, it may rearrange or remove code based on that assumption, so a loop can behave in ways that make no sense when you read the source.

**The usual causes.** Almost every out-of-range bug in contest code is one of these:

| Cause | Typical line | Smallest breaking case |
|---|---|---|
| Loop runs one too far | `for (i = 0; i <= n; i++) a[i]` | any n |
| Looking at the next element in the last round | `a[i + 1]` with i up to n − 1 | n = 1 |
| A "not found" −1 used as an index | `a[pos]` after a failed search | value not present |
| Subtracting from an unsigned size | `i < v.size() - 1` on an empty vector | empty vector |
| Rows and columns swapped | `g[c][r]` on a non-square grid | 1 × 2 grid |
| A value used as an index outside the table | `cnt[v]` with v bigger than the table | v = MAX_VALUE + 1 |
| An array sized from the samples, not the limits | `int a[100]` when n ≤ 10^5 | n = 101 |
| A vector created before n is known | `vector<int> a(n); cin >> n;` | any n |

**The tools, from cheapest to strongest.**
1. **Compiler warnings.** Always compile with `-Wall -Wextra`. Several of the causes above produce a warning, such as "comparison of integer expressions of different signedness". Read every warning.
2. **Check before you index.** `if (i < 0 || i >= n)` handles bad indices on purpose. This is the contest habit for indices that come from the input.
3. **Checked access.** Use `v.at(i)` to check the index before reading the element. A bad index throws `std::out_of_range`. If no handler catches it, the program terminates.
4. **The checking build.** Add these flags to your test compile (not to your submission):

```text
g++ -std=c++20 -O1 -g -Wall -Wextra -Wshadow -D_GLIBCXX_DEBUG -D_GLIBCXX_DEBUG_PEDANTIC -fsanitize=undefined -fsanitize-undefined-trap-on-error main.cpp -o main
```

   - `-D_GLIBCXX_DEBUG` switches g++'s library containers (`vector`, `string`, and the rest) to versions that check every index and every iterator. A bad `v[i]` stops the program with a message naming the index and the size.
   - `-fsanitize=undefined` adds checks for other undefined behaviour: signed integer overflow, and out-of-bounds indices on plain arrays whose size the compiler knows. With `-fsanitize-undefined-trap-on-error`, a failed check stops the program at once.
   - `-g` keeps line information, so a debugger can show you the line (CON-03 covers gdb).
5. **Check an assumption.** With assertions enabled, `assert(0 <= i && i < n);` from `<cassert>` stops the program when the index is invalid. Defining `NDEBUG` before including the header disables this check. Use an ordinary condition for input errors your program must always handle.

AddressSanitizer (`-fsanitize=address`), the strongest memory checker on Linux, does not work with the MinGW g++ on Windows. That is one more reason to store data in vectors: the checking build can guard vectors but not every plain array.

### Why C++ does not check by default

**The reason in one breath:** a check on every index costs time on every access, and C++ is designed so that you pay only for what you ask for.

**The longer story.** Stroustrup explains in *A Tour of C++* [[book:TOUR:ch12.xhtml|§12.2.2]] that checking every subscript costs on the order of 10%, depending on the program. He also notes that even the fear of that cost drove programmers towards the more dangerous plain arrays. The compromise: `[]` is unchecked and fast, `at()` is checked, and checked builds exist for testing. His book shows a small wrapper type whose `[]` calls `at()`, and a `main` wrapped in `try` so that an unexpected error prints a message instead of failing silently.

Checking builds add work to catch mistakes. Use them on boundary cases first, then measure the submission build separately on large inputs. A silent run only tells you that the enabled checks found no problem along that execution path.

**Why each tool catches what it catches.**
- A **vector** knows its own size, so a checked `[]` can compare the index with it. That is what `_GLIBCXX_DEBUG` and `at()` do.
- A **plain array** does not carry its size around. Once it is passed to a function it is only an address ([[LNG-10.01]]). The sanitizer can check it only where the compiler can still see the declared size. So it catches `g[0][3]` above, but not every bad index through a function parameter.
- **Warnings** come from reading the code, before it runs. They catch patterns, such as signed versus unsigned comparisons, not actual values.

### What it costs

| Tool | Catches | Cost | When |
|---|---|---|---|
| `-Wall -Wextra` | Suspicious patterns, before running | None at run time | Always |
| Check before indexing | Bad indices you expected | One comparison | Indices from the input |
| `at()` | Any bad vector index | A comparison per access | Rare, risky look-ups |
| `-D_GLIBCXX_DEBUG` | Bad indices and iterators on library containers | Slower program | Every local test |
| `-fsanitize=undefined` | Signed overflow, some plain-array bounds | Slower program | Every local test |
| `assert` | Anything you can state as a condition | One check each | Wherever you assume something |

The big cost of an out-of-range bug is not run time. It is the time you lose hunting for it. A checking build finds most of them on the first test that triggers them.

### The code

**Teaching version.** Use `at()` for checked look-ups. The program stores n values and answers q questions of the form "what is at index i?". Some indices are deliberately bad.

{{code: LNG-10/lookup.teach.cpp region=at}}

- `values.at(index)` checks the index. For a good index it behaves exactly like `values[index]`.
- For a bad index it **throws** an exception: it abandons the current statement and jumps to the nearest matching `catch`.
- `catch (const std::out_of_range&)` catches exactly that kind of error and prints a message instead. Then the loop continues with the next question.
- Without the `try` and `catch`, the program ends. g++ then prints "terminate called after throwing an instance of 'std::out_of_range'" followed by "what(): vector::_M_range_check: __n (which is 5) >= this->size() (which is 3)". That message, from a real run of `v.at(5)` on a vector of 3, names both the bad index and the size.

**Contest version: check first, then index.**

{{code: LNG-10/lookup.contest.cpp region=snippet}}

The condition `i < 0 || i >= (int)v.size()` is the whole range rule in one line. Notice the `(int)`. Comparing a signed `int` with the unsigned `size()` makes g++ warn, and in longer expressions the hidden conversion of a negative number into a huge unsigned one causes real bugs. Converting the size once keeps every comparison between ordinary signed numbers.

Both versions were checked on 1,000 random inputs, with indices such as −1, n, the most negative `int` and the largest `int`, against a program that stores the values in a `map` and never indexes at all.

### A bigger example: hunting a bug that hides

**The task.** Given n daily temperatures, count the days on which the temperature rose compared with the day before.

**A first attempt.**

{{code: LNG-10/bug-rises.cpp region=bug}}

Run it on the week 18 21 19 24 25. The rises are 18 → 21, 19 → 24 and 24 → 25, so the answer is 3. The normal `-O2` build of this buggy program printed **3**. It is correct on the sample, by luck.

**Where is the bug?** In the last round, i = n − 1 = 4, and the code reads `t[5]`. The vector has indices 0 to 4. Whatever lay after the vector on that run happened not to be bigger than 25, so no extra rise was counted. On another input, or another machine, it may be.

**Let the computer find it.** Build the same file with the checking flags and run it on the same sample. It stops at once and prints, among other lines:

```output
Error: attempt to subscript container with out-of-bounds index 5, but
container only holds 5 elements.
```

The message tells you the bad index, 5, and the size, 5. That points straight at an expression that reaches one past the end. Search the code for indices built with `+ 1`, and `t[i + 1]` appears.

**The fix.** Compare each day with the day **before** it, and start at day 1:

{{code: LNG-10/rises.teach.cpp region=fixed}}

Now both indices, i and i − 1, always lie in 0 to n − 1. The fixed version prints 3 on the sample and passed 1,000 random tests against a slow version. The lesson is general: when a loop looks at a neighbour, choose the direction so that the first or last round does not need a neighbour that does not exist.

**Two more messages worth recognising.** Both come from real runs of small buggy programs built with the checking flags.
- A failed search left `pos = -1`, then `v[pos]` stopped with "attempt to subscript container with out-of-bounds index -1". The normal build printed −1811935127 instead and exited as if all were well.
- A loop `for (int i = 0; i < v.size() - 1; i++)` over an empty vector made g++ warn, at compile time, "comparison of integer expressions of different signedness" and "iteration 2147483647 invokes undefined behavior". The checking build then stopped at "out-of-bounds index 0". On an empty vector, `v.size() - 1` is not −1. Because `size()` is unsigned, it wraps around to 18,446,744,073,709,551,615.

### Where the picture breaks

- **The neighbour's row is not always a row of lockers.** Past the end of an array may lie another variable, the vector's own bookkeeping, or memory that belongs to nobody. There is no fixed "neighbour", so you cannot predict the effect.
- **The security guard is not always there.** In the corridor, walking off the end always gets you stopped. In a program, a crash happens only when the address is outside all the memory the program owns. Small mistakes usually stay inside it, so they cause silent wrong answers instead of crashes.
- **A real locker mix-up is noticed at once.** In a program, a write into the wrong place can stay hidden until much later, when some other part of the code reads the damaged variable.

### Mistakes and misconceptions

> [!watch] "It passed the samples, so the indices are fine"
> The buggy rises program above printed the right answer on its sample. Samples are small and do not try edge cases. Smallest breaking case: any test where the garbage value happens to matter. Run every test through the checking build before you submit.

> [!watch] "An out-of-range access always crashes"
> With `int a[3]; a[3] = 1;` the write has undefined behaviour. A crash, a wrong answer and an apparently successful run are all possible. You can prove the fault without running it. The three allowed indices are 0, 1 and 2.

> [!watch] "The checking build checks plain arrays too"
> `-D_GLIBCXX_DEBUG` checks library containers such as `vector` and `string`, not `int a[100]`. The sanitizer checks some plain-array accesses, not all. Smallest breaking case: a plain array passed to a function and indexed out of range there. Prefer vectors while you develop.

> [!watch] "A huge number in the error message is random noise"
> An index like 18446744073709551615 is −1 converted to an unsigned number. A huge index almost always means a negative index or an unsigned subtraction that went below 0. Look for `- 1` on a size, or a −1 "not found" value.

> [!watch] "Making every array 5 bigger fixes off-by-one bugs"
> A small buffer stops some writes from landing on other variables, so the bug stays hidden while the answer is still wrong. Smallest breaking case: the buggy rises program with `t` five elements bigger. It still reads `t[n]`, which is now a 0 inside the buffer, so the checking build no longer stops it. For the 2 temperatures 1 and −3, it compares 0 > −3 and counts a rise that never happened. Keep the buffer if you like, but find and fix the real index.

> [!watch] Submitting the checking build
> The checks make the program slower, about 3 times on the test loop measured above, and a time limit can fail because of them. Smallest breaking case: any problem with a tight time limit. Use the checking flags for local tests only.

> [!watch] Catching the error and carrying on silently
> `try { x = v.at(i); } catch (...) {}` hides the bug instead of fixing it, and leaves x unset. Smallest breaking case: any bad i. Catch only when a bad index is an expected situation that you handle on purpose, as the look-up program does.

### Check yourself

**1. Predict the output.**
In a checking build, what happens when this runs? `vector<int> v(4); for (int i = 0; i <= 4; i++) v[i] = i;`

<details class="answer">
<summary>Answer</summary>

The program stops in the last round, at `v[4]`, with a message like "attempt to subscript container with out-of-bounds index 4, but container only holds 4 elements". The loop condition must be `i < 4`.

</details>

**2. Find the bug.**
`int pos = -1; for (…) if (a[i] == x) pos = i; cout << a[pos];`

<details class="answer">
<summary>Answer</summary>

If x is not in the array, pos stays −1 and `a[pos]` reads before the start of the array. Check `pos == -1` before using it, and print something else in that case.

</details>

**3. True or false, with a reason.**
`v.at(i)` and `v[i]` return the same element whenever 0 ≤ i < v.size().

<details class="answer">
<summary>Answer</summary>

True. They differ only for bad indices: `at` throws `std::out_of_range`, while `[]` has undefined behaviour.

</details>

**4. Compute by hand.**
v is an empty `vector<int>`. What is the value of `v.size() - 1`, and why does the loop `for (int i = 0; i < v.size() - 1; i++)` try to run at all?

<details class="answer">
<summary>Answer</summary>

`v.size()` is 0, an unsigned value. Subtracting 1 wraps around to the largest unsigned 64-bit value, 18,446,744,073,709,551,615. The comparison `0 < 18446744073709551615` is true, so the first round runs and reads `v[0]`, which does not exist.

</details>

**5. What changes if …**
you rewrite that loop as `int n = (int)v.size(); for (int i = 0; i < n - 1; i++)`?

<details class="answer">
<summary>Answer</summary>

Now n is a signed 0, so n − 1 is −1, and `0 < -1` is false. The loop does not run at all, which is correct for an empty vector. Converting the size to `int` first is the safe habit.

</details>

**6. Explain it back.**
In three sentences, explain why an out-of-range bug can pass the samples and fail on a hidden test.

<details class="answer">
<summary>Answer</summary>

C++ does not check indices, so a bad index reads or writes whatever lies at that address. On the samples, that memory may hold a value that happens not to change the answer. On another test the value is different, so the answer changes, or a write damages another variable, and the verdict becomes wrong answer or runtime error.

</details>

### Variants and next steps

- **A debugging routine for any wrong answer** (the full version is CON-03):
  1. Build with the checking flags and run every sample and your own edge cases (n = 1, all equal, the largest values).
  2. If a check fires, the message names the index and the size. Find the expression that can produce that index.
  3. If nothing fires, compare your program with a slow, simple version on many small random tests.
- **Iterators can be out of range too.** Using `v.end()` as if it pointed to an element, or keeping an iterator after the vector moved, are the iterator versions of the same bug. [[LNG-10.07]] shows them, and the checking build catches both.
