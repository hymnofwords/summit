---
id: CON-03.05
title: "assert"
level: L1
hard: false
prereqs: [CON-03.04]
cues: ["assert", "assertion", "precondition", "postcondition", "invariant", "NDEBUG", "assertion failed", "abort", "check an assumption", "side effects in assert", "expensive assert", "assert to probe the judge's tests"]
---

### A wrong answer that nobody noticed

A search function is written for a sorted array. Somewhere, a caller passes an array that is not sorted. The function does not crash and does not complain. It returns an index, and the index is wrong. The program prints a plausible number and carries on. The error will show up much later, in an answer far from the cause, or never.

`assert` is the tool that stops this. You write down what must be true at a place in the code. If it is false, the program stops **there**, with the file and the line. The bug is caught at the moment the first wrong thing happens, not after the damage has spread.

> [!picture]
> **Everyday picture: the circuit breaker in a house.** Wiring is built for a certain current. If an appliance draws too much, the breaker in the fuse box trips *at once*, near the cause, and the lights go out in that room. Without a breaker, the wires heat up, and the fire starts later and elsewhere, far from the faulty appliance. A breaker is a deliberate, early failure. It costs a little (you lose the lights) and saves the house.
>
> | In the house | In the program |
> |---|---|
> | The rated current | the condition that must hold |
> | A breaker on a circuit | one `assert` at one place |
> | The breaker trips | the program stops with a message |
> | The label on the breaker | the text of the condition, the file and the line |
> | A fire, later and elsewhere | a wrong answer far from the first mistake |
> | A breaker taped shut | compiling with `-DNDEBUG` |

![The same four steps without and with a breaker: without it the bad value travels to a wrong output, with it the program stops right after the bad value is made.](img/breaker.svg)

### The idea in plain words

`assert(condition)` does nothing when the condition is true. When it is false, the program prints a message with the condition's text, the file and the line, and aborts.

You use asserts for things you believe are *always* true if the program is right:

- **Preconditions.** What a function needs from its caller: the array is sorted, `n ≥ 1`, the index is in range.
- **Invariants.** What stays true during a loop: the part already processed is sorted, the sum never exceeds the limit.
- **Postconditions.** What a function promises when it returns: the result is at least `t`, and the element before it is smaller.

An assert is not an error message for the user. It states an assumption. If the assumption fails, the program is broken, and the best thing it can do is stop and say so.

### The precise version

```text
#include <cassert>      // already included by <bits/stdc++.h>

assert(x >= 0);         // does nothing if x >= 0, aborts if x < 0
```

When it fires on this toolchain, the message and the exit code look like this:

{{code: CON-03/assert-demo.on.run.md}}

The message names the failed condition, the file and the line. The exit code `0xC0000409` is how Windows reports an abort. On Linux it is the signal `SIGABRT`. A judge reports either as "Runtime error".

Here is the function. It searches for the first index with a value at least `t`, and it states its assumptions:

{{code: CON-03/assert-demo.cpp region=assert-search}}

The first assert is the **precondition**: the array must be sorted. The last two are the **postcondition**: the index found is big enough, and the element before it is too small.

The input is `10 40 20 30 50`, which is not sorted, with `t = 25`. The assert on line 7 fires. Now compile the same file with `-DNDEBUG`, the flag that switches asserts off:

{{code: CON-03/assert-demo.ndebug.run.md}}

The program prints `3`, a confident, wrong answer (the first value at least 25 is at index 1, but the array is not sorted, so the search wandered). With the asserts on, the bug was reported at once, and the message said exactly what was wrong: the caller broke the rule.

> [!why]
> **Why asserts exist at all.** A program is a chain of assumptions: "this list is sorted", "this index is valid", "this number is positive". Most bugs are a broken assumption that is discovered late. Without asserts, the first break travels silently through the next steps until a wrong output or a crash appears, and then you have to *work backwards* through all of them. An assert moves the failure to the moment of the break. Tony Hoare pointed out that turning asserts off in production is like a sailor who wears a life vest for the drill on the shore and takes it off at sea (Programming Pearls, Column 5, p. 50). In a contest the judge runs your program once, so the vest question is simple: you want the asserts *on* while you test, and you decide about the submission.

### Example 1 · Pre, post and invariant in one function

Here is a function that removes repeated values from a sorted vector. It has all three kinds of assert:

{{code: CON-03/snippets.cpp region=unique-sorted}}

- The **precondition** (first line): the input is sorted. Without it, "repeated values are next to each other" is false, and the function would keep duplicates.
- The **invariant** (inside the loop): after each step, the last two kept values are in strictly increasing order. The test costs one comparison, so it is cheap.
- The **postconditions** (after the loop): the result is not longer than the input, and it is strictly increasing from end to end. The second one is checked *once*, since it walks the whole vector.

The checks are redundant if the function is right. That is their purpose: they turn "I think it is right" into "it stops if it is wrong".

### Example 2 · An assert that costs too much

Consider the first draft of the invariant: `assert(strictlyIncreasing(out));` inside the loop. It looks the same, and it is much more expensive. `strictlyIncreasing` walks the whole vector, and it runs once per element, so the function that was `O(n)` becomes `O(n²)`. With `n = 10⁵` that is `5 · 10⁹` steps, far too slow, and *only because of the asserts*.

Rules for the price of an assert:

- **Constant-time checks** (an index in range, a value in range, a comparison with the previous element) can go anywhere.
- **Linear checks** (`is_sorted`, "all values distinct") should run once, outside a loop, or only when a flag asks for them.
- **A check that does the work again** (call a brute force and compare) belongs in a stress test ([[CON-03.07]]), not in an assert.

A fast way to keep the expensive ones out of a submission: wrap them in `#ifdef LOCAL`, the same flag as `dbg` ([[CON-03.04]]).

### Example 3 · Never put work inside an assert

`NDEBUG` removes the whole assert, including what is inside the brackets. So

```text
assert(read_number(x) > 0);      // wrong: the call vanishes with -DNDEBUG
```

would skip the call to `read_number` in a build with `-DNDEBUG`, and the program would behave differently. The test must be a pure question that changes nothing:

```text
bool ok = read_number(x);
assert(ok);
```

(In the second form a compiler may warn about an unused variable under `NDEBUG`. That is a small price.)

### What a failed assertion tells you

A diagnostic that names a failed assertion tells you which condition was false at that point. A judge’s generic runtime error can also come from an invalid access, a stack overflow or another failure. Reproduce the problem locally with assertions enabled and inspect the values immediately before the check. A passing run only tests the paths reached on that input.

### What it costs

A cheap assert costs a comparison. The compiler can usually fold the test into the surrounding code. The real cost is in checks that do a lot of work, as in Example 2. In a contest, the asserts in a submission also add risk: a wrong assumption turns a program that would have printed the right answer into a crash. Decide per assert: keep it while testing, and for the submission keep only the ones you are sure about, or compile them out with `-DNDEBUG` in your own build line.

### Where the picture breaks

The breaker picture has four weak spots:

- **A breaker is not the cure.** It stops the program near the cause, but you still have to fix the cause.
- **A breaker only guards where it is installed.** A missing assert at the real fault means no early stop. Place asserts at the *boundaries*: function entry, after reading input, before a risky index.
- **Houses have breakers by law, and programs do not.** An assert can be wrong itself. An overly strict assert (`x > 0` where `x = 0` is legal) stops a correct program, so check the condition against the statement.
- **A tripped breaker leaves you in the dark.** An assert tells you *what* failed, not why the value became bad. Combine it with a `dbg` print or a debugger ([[CON-03.08]]).

### Common mistakes

> [!watch]
> **A side effect inside the assert.** Symptom: the program works with asserts on and fails with `-DNDEBUG`, or the reverse. Cause: the call inside the brackets disappears when asserts are off. Fix: compute outside, then `assert(result)`.

> [!watch]
> **An expensive assert in a loop.** Symptom: time limit exceeded only when asserts are on. Cause: a linear check on every round. Fix: check once, or use a constant-time version.

> [!watch]
> **Using** `assert` **for user input or limits you do not control.** Symptom: a crash where a clear answer was possible. Cause: asserts are for *your* assumptions, not for dealing with input. Fix: handle bad input explicitly, and assert only what must hold if the code is right.

> [!watch]
> **Assuming assertions are disabled.** If the judge compiles without `NDEBUG`, assertions remain active. A local build flag does not change the judge’s compiler settings. Keep required computations outside assertions and check the cost of any assertions you leave enabled.

> [!watch]
> **An assert that repeats the code.** Symptom: `assert(x == y)` right after `x = y`. Cause: nothing new is stated. Fix: assert a *consequence* or a property the code should guarantee, such as "the result is in range".

> [!watch]
> **Too few asserts at the entrance.** Symptom: a bad input travels deep before it fails. Cause: no check where the data enters. Fix: assert the range of `n` and the shape of the input right after reading it.

> [!watch]
> **One equals sign inside the assert.** Symptom: the assert never fails, and the value is wrong afterwards. Cause: `assert(x = 5)` sets `x` to 5, and 5 counts as true. Fix: write `assert(x == 5)`. If you turn asserts off, the wrong line even changes the behaviour, since the assignment vanishes.

### Check yourself

1. **Q1:** What happens when `assert(x > 0)` is run with `x = -1`?

<details class="answer">
<summary>Show answer</summary>

The program prints a message with the condition, the file and the line, and aborts. On the judge that is a runtime error.

</details>

2. **Q2:** What does `-DNDEBUG` change, and why is it risky for a program with side effects inside asserts?

<details class="answer">
<summary>Show answer</summary>

It removes all `assert` statements from the compiled program, including the code inside the brackets. A call placed inside an assert would not run any more, so the program would change.

</details>

3. **Q3:** Name the three kinds of statement an assert can make.

<details class="answer">
<summary>Show answer</summary>

A precondition (what the function needs), an invariant (what stays true in a loop), and a postcondition (what the function guarantees).

</details>

4. **Q4:** Why is `assert(is_sorted(...))` inside a loop of `n` rounds dangerous?

<details class="answer">
<summary>Show answer</summary>

`is_sorted` costs `O(n)`, and it runs `n` times, so the loop costs `O(n²)`. With big `n` the asserts alone cause "Time limit exceeded".

</details>

5. **Q5:** How can a failing assert in a submission give you information?

<details class="answer">
<summary>Show answer</summary>

If the diagnostic names `assert(n <= 1000)`, the value of `n` at that line exceeded 1,000. Check whether it came directly from input or was changed earlier. A generic “Runtime error on test 9” alone identifies neither the assertion nor the value in the input.

</details>

6. **Q6:** A function returns a sorted list without repeated values. Which assert checks this property?

<details class="answer">
<summary>Answer</summary>

For each `i` from 1 on: `assert(a[i - 1] < a[i])`. The strict `<` checks both things at once, the order and that nothing repeats.

</details>

### Variants and extensions

- `static_assert` checks a condition at compile time, for example `static_assert(sizeof(int) == 4)` or the size of a struct ([[CPX-01.05]]). It costs nothing at run time.
- **A custom** `ASSERT` **macro** can print the values involved (`dbg`-style) and then abort. It is useful when the plain message does not say enough.
- **Contracts.** Newer C++ proposals add language support for preconditions and postconditions. Until then, `assert` is the standard tool.
- **Exceptions** (`throw`) are for recoverable errors in large programs. In a contest, a stop is almost always what you want.
- **Defensive checks for the judge.** A few contestants keep cheap asserts in submissions to turn silent wrong answers into visible crashes. It is a matter of taste and of the contest rules.
- `__builtin_unreachable()` marks a line that should never run. It is an optimisation hint, not a check, and is dangerous if wrong.

### What to practise next

- **Drill 1:** add a precondition and a postcondition to a binary search you wrote before, and run it on ten hand-made inputs.
- **Drill 2:** write a function with an assert that has a side effect, and compare `-O2` with `-O2 -DNDEBUG`.
- **Drill 3:** add `assert(1 <= n && n <= limit)` after reading the input in your last three solutions. Do the samples still pass?

### Quick recap

- `assert(condition)` stops the program at the first broken assumption, with the file and the line.
- Use it for preconditions, invariants and postconditions.
- `-DNDEBUG` removes asserts, including whatever is inside them, so never put work inside.
- Keep asserts cheap. A linear check in a loop costs `O(n²)`.
- On a judge, a failed assert is a runtime error, which you can use as a probe.
- An assert shows *what* is wrong. Use `dbg` or a debugger to find *why*.
