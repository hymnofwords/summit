---
id: LNG-09.03
title: "Scope and lifetime"
level: L1
hard: false
prereqs: ["LNG-09.02"]
cues: ["scope", "lifetime", "local variable", "global variable", "stale global across test cases", "shadowing -Wshadow", "dangling reference", "return local address", "loop scope", "block scope"]
---

> [!story] Test case 2 inherits test case 1's total
> A program reads `t` test cases and calls `solve()` for each one. Test case 1 sums `[1, 2, 3]` and prints `6`. Test case 2 sums `[10, 20]`. The right answer is `30`. Instead, the program prints `36`!
>
> {{code: LNG-09/global-bug.cpp region=bug}}

{{trace: LNG-09/global-bug.run.md}}

The author declared `int sum = 0;` **above** `solve()` as a **global variable**. Global variables live for the entire program and keep their value between calls. So when test case 2 began, `sum` still held `6` from test case 1!

Two separate concepts control every C++ variable (`TOUR` §1.5, `MC` §7.3 [[book:MC:111|(MC, p. 99)]]):
- **Scope** (visibility): which lines of code are allowed to mention the variable's name.
- **Lifetime** (existence): when the variable is created in memory and when it is destroyed.

Understanding both prevents stale globals, missing-name compile errors, accidental shadowing, and the dreaded dangling reference.

### The picture

> [!picture] Nested glass offices with whiteboards
> Imagine a company building with three nested glass rooms.
> - **Global scope** is the **lobby whiteboard**. Everyone in the building can read and erase it — and anything written yesterday is still sitting there today!
> - **Function scope** (`solve()`) is a **private meeting room**. You get a clean whiteboard when you walk in. When you walk out (`return`), the cleaners wipe and throw it away.
> - **Block scope** (`for (...) { ... }` or `if (...) { ... }`) is a **sticky note** inside that room. It vanishes the second you close the curly brace `}`.
>
> | At the office | In C++ | Visibility (scope) | Exists until (lifetime) |
> |---|---|---|---|
> | Lobby whiteboard | Global variable outside all functions | Every function below it | Program exits |
> | Private meeting room | Local variable inside `solve()` | Inside that `{ ... }` | Function returns |
> | Sticky note on the desk | `for (int i = 0; ...)` or `if` body | Inside that loop or `{ }` block | Closing `}` of that block |
> | Same name written on a sticky note | **Shadowing** an outer variable | Inner variable hides outer one | Closing `}` of inner block |

![Concentric boxes showing global scope (lives all program, risky to share), function solve() scope (lives until return), and for-loop block scope (i dies at the closing brace).](img/scope.svg)

Look at the warning line at the bottom of `img/scope.svg`. We will examine it directly with a real GCC diagnostic in a moment.

### Fixing the stale global bug

Moving `long long sum = 0;` **inside** `solve()` solves both visibility and lifetime at once:

{{code: LNG-09/global-fixed.cpp region=fixed}}

On the exact same two-case input `scope.in`:

{{trace: LNG-09/global-fixed.run.md}}

Now every call to `solve()` gets a brand-new `sum` initialised to `0`. Even when `t = 10000`, test case 9,999 cannot see a single byte left over from test case 1.

As `TOUR` §3.4 puts it, **global variables are a known source of bugs** when used to pass data between functions. Compare `PAPS` Listing 2.18 [[book:PAPS:54|(PAPS, p. 42)]], which shows a global `currentMoney` modified by `deposit` and `withdraw` — handy for understanding visibility, yet risky in contests where `t` test cases share one run. In contest code, prefer passing state through parameters and return values. Reserve globals for rare read-only constants (`const int MOD = 1e9 + 7;`) or huge fixed scratch arrays that you explicitly reset.

### Block scope and loop counters

Every `{ ... }` pair introduces a **block scope**. A variable declared inside `for (int i = 0; ...)` belongs strictly to that loop (`loop-scope-bug.cpp`):

{{code: LNG-09/loop-scope-bug.cpp}}

{{trace: LNG-09/loop-scope-bug.diag.md}}

If you actually need the index after the loop (for example, to know where `break;` stopped), declare `int i = 0;` **before** the `for` header: `int i = 0; for (; i < n; i++) { ... }`.

### Shadowing: reusing the same name inside an inner block

Suppose you declare `int x = 10;` in `main()`, and then inside an `if` block write `int x = 20;`. That creates a **second, separate** variable also named `x`. While inside the `if`, `x` means `20`. The outer `x` stays `10` and becomes visible again once the `if` closes.

Shadowing is almost always an accident (especially when a local `int n;` inside `solve()` hides a global `int n;`, or an inner `for (int i = ...)` hides an outer `i` as in [[LNG-08.01]]). Keep `-Wshadow` enabled to help GCC flag each case immediately.

### Never return a reference to a local variable

Here is the sharpest lifetime bug in C++ (`TOUR` §3.4.2):

{{code: LNG-09/dangling-ref.cpp}}

{{trace: LNG-09/dangling-ref.diag.md}}

Look closely at what happened:
1. `int tmp = x + 1;` lives inside `badRef`'s stack frame.
2. `return tmp;` promises to hand back a **reference** (`int&`) pointing to `tmp`.
3. The instant `badRef` returns, its stack frame is **destroyed**!
4. `main()` receives a **dangling reference** — an address pointing into dead, reclaimed memory!

Reading or printing that reference is **undefined behaviour**. Always return local computations **by value** (`int goodVal(int x)`). Returning `T&` is safe only when the object **outlives** the function (such as a parameter passed by reference, a container element like `vector::operator[]`, or a global).

> [!why] Why local variables start fresh on every call — and why globals start at zero
> C++ gives variables two different **storage durations**:
>
> - **Automatic storage.** Each time execution reaches `int sum = 0;` inside a block, a fresh counter starts at zero. Leaving the block ends its lifetime. With `int sum;` there is no initial value you can safely add to.
> - **Static storage.** A local `static int sum;` starts at zero and retains changes between calls. A local static with a runtime initializer, such as `static int limit = readLimit();`, runs that initializer the first time control reaches the declaration. The name can be local even though the object persists.
>
> Notice the double irony for beginners: a global `int sum;` starts at `0` on test case 1 (giving false comfort), then silently carries stale totals onto test case 2. A local `int sum = 0;` resets cleanly on **every** test case!

### Tracing scope and lifetime across two test cases

Follow every variable in memory as `main()` calls `solve()` twice on `scope.in` (`[1, 2, 3]`, then `[10, 20]`):

| Moment | Global `total` (`global-bug.cpp`) | Local `sum` (`global-fixed.cpp`) | Loop `i` |
|---|---|---|---|
| Program starts | created, value `0` | does not exist | does not exist |
| Enter `solve()` #1 | still `0` | created, set to `0` | does not exist |
| Loop `i = 0..2` | `0 → 1 → 3 → 6` | `0 → 1 → 3 → 6` | `0, 1, 2`, then destroyed at `}` |
| Exit `solve()` #1 | **stays** `6` | destroyed | does not exist |
| Enter `solve()` #2 | **starts at** `6` | created fresh, set to `0` | does not exist |
| Loop `i = 0..1` | `6 → 16 → 36` (**wrong!**) | `0 → 10 → 30` (**right!**) | `0, 1`, then destroyed at `}` |
| Exit `solve()` #2 | stays `36` | destroyed | does not exist |
| Program exits | destroyed | does not exist | does not exist |

Read that fourth column carefully. On every iteration boundary, `i` belongs only to its own `for` block. And each fresh call to `solve()` creates a brand-new **stack frame** holding its own local variables (as `MC` §7.3 explains [[book:MC:111|(MC, p. 99)]]). That exact stack-frame mechanism is also what lets recursive functions call themselves later in `LNG-16`!

### What about `static` local variables?

C++ has a fourth kind you will occasionally spot in tutorials: a `static` **local variable** inside a function (`static int calls = 0;`). Its **scope** is local (only that function can see the name `calls`), yet its **lifetime** is global (it is created once before `main()`, zero-initialised once, and keeps its value across every call!).

In competitive programming, `static` locals share the exact same stale-state trap as mutable globals across `t` test cases. Avoid them inside `solve()`. Reserve `static` only for rare read-only lookup tables that never change between test cases.

### Comparing the four storage kinds

| Declaration | Scope (visible where?) | Lifetime (alive when?) | Auto-zeroed? | Safe in `solve()`? |
|---|---|---|---|---|
| Global `int g;` | Whole file below line | Entire program | **Yes** | Only if `const` or reset every call |
| Local `int x = 0;` | Enclosing block after declaration | Until block exit | Explicitly set to zero | Yes, starts fresh on each visit |
| Loop `for (int i = 0; ...)` | That `for` loop | Until loop ends | **No** | **Yes** |
| Local `static int s;` | Enclosing block after declaration | Persists across calls | Yes, once | Only if previous values are intended |

### The `if` and `switch` initializer scope (C++17)

Modern C++ lets you shrink a helper variable's scope right down to a single `if` block (`TOUR` §1.8, [[LNG-06.03]]):

{{code: LNG-09/snippets.cpp region=ifinit}}

Compare putting `long long g = myGcd(a, b);` outside the `if`: later lines might accidentally read stale `g` when computing the next step. Tightening scope removes an entire class of copy-paste bugs.

### Why stack size limits matter for big local arrays

Local variables live on the **call stack**, which is much smaller than total RAM (`CON-01.04`). On Windows and some judges, the default stack is only `1–8 MB`.
- Declaring `int a[1000000];` (4 MB) **inside** `main()` or `solve()` can crash instantly with **stack overflow** (Runtime Error)!
- Instead, use `vector<int> a(n);` inside `solve()` — `vector` stores its elements on the **heap** (plenty of RAM, 256+ MB) while keeping its handle cleanly scoped to `solve()`!
- Only put a huge fixed array in global scope when a tight memory/time limit demands it, and always clear indices `0..n-1` at the start of every test case.

### A clean template habit for multi-test-case problems

Keep `main()` tiny and put every single problem variable inside `solve()`:

{{code: LNG-09/snippets.cpp region=solvetpl}}

Ask one question before submitting: *"If test case 1 ran and scrambled every local variable, can test case 2 see any of it?"* When nothing mutable lives outside `solve()`, the answer is guaranteed **no**.

One quick debugging trick when you inherit a file that *does* use globals (for example, a large `adj` array in graphs later in L3): write a small `reset()` function right beside `solve()`, or pass `n` so every test case clears indices `0..n - 1` before reading input. Never clear `MAXN = 200005` elements inside `solve()` when `t = 10^4` and each case has `n = 5` — that silently turns `O(n)` into `O(t * MAXN)` TLE!

### What it costs

Creating and destroying local integer variables on the stack costs **zero** measurable runtime — it adjusts one CPU register (`rsp`) or lives entirely in registers under `-O2`. Using local variables also keeps hot data close together in the CPU cache, which is often *faster* than scattered globals.

### Where the picture breaks

- **In a real office, yesterday's notes on a whiteboard stay readable even if someone steps out.** In C++, a local variable's memory disappears the instant its function returns — holding a reference to it (`dangling-ref.cpp`) is an immediate bug.
- **Sticky notes never accidentally cover a lobby board with the same name.** In C++, an inner `int n` silently hides the global `n` unless `-Wshadow` warns you.
- **Global memory is zeroed automatically before** `main()`**; local memory is not.** Never skip `= 0` on a local counter, sum, or flag!

### Seven small failures

> [!watch] Leaving per-test-case state in a global variable
> In `global-bug.cpp`, `int sum = 0;` stayed `6` between calls to `solve()`, printing `36` instead of `30` on test case 2. Move state inside `solve()`, or reset every global explicitly at the top of `solve()`.

> [!watch] Returning `int&` or `const int&` to a local variable
> In `dangling-ref.cpp`, `tmp` died on return, leaving a dangling reference (UB). Return computed values by value (`int`), never by reference.

> [!watch] Reading `for (int i = ...)` after the loop ends
> In `loop-scope-bug.cpp`, `i` went out of scope at the loop's closing brace. Declare `i` outside the `for` header if you need it afterward.

> [!watch] Leaving a local variable uninitialised (`int ans;`)
> Unlike globals, local `int`s hold garbage bits until assigned. Always write `int ans = 0;`.

> [!watch] Shadowing a global or outer variable with the same name
> Writing `int x = 5;` inside a block when `x` already exists outside hides the outer `x`. Keep `-Wshadow` enabled and choose distinct names.

> [!watch] Putting `int sum = 0;` inside the loop instead of before it
> Declaring an accumulator inside the `for` body resets `sum` to `0` on **every iteration**! Put accumulators right before the loop they accumulate over.

> [!watch] Sharing a large global `vector` without clearing it
> Writing `g.push_back(x);` inside `solve()` on a global vector keeps appending test case 1's elements onto test case 2. Call `g.clear();` (or better, declare `vector<int> g;` locally inside `solve()`).

### Check yourself

**1. In** `global-bug.cpp` **on** `[1, 2, 3]` **then** `[10, 20]`, **what is printed? What if a third test case** `[5]` **is added?**

<details class="answer">
<summary>Add each test case onto the leftover `sum`</summary>

Case 1 prints `6`. Case 2 prints `6 + 30 = 36`. Case 3 would print `36 + 5 = 41` instead of `5`.

</details>

**2. Distinguish** *scope* **from** *lifetime* **in one sentence each.**

<details class="answer">
<summary>Think "where can code name it?" vs "when does it exist?"</summary>

**Scope** is the region of source code where a name is visible. **Lifetime** is the stretch of runtime during which the object exists in memory.

</details>

**3. In** `shadowex` **below, why does** `assert(inner == 2 && sx == 1)` **pass inside** `{ }`, **and what happens if you print** `inner` **after** `}`?

{{code: LNG-09/snippets.cpp region=shadowex}}

<details class="answer">
<summary>Track which variables stay visible inside vs after the `{ }` block</summary>

Inside `{ }`, both `sx` (`1`) and `inner` (`2`) exist. The instant `}` closes, `inner` is destroyed and goes out of scope (referencing it after `}` fails to compile), while `sx` stays alive and equals `1`. If you had declared a second `int sx = 2;` inside `{ }`, it would shadow the outer `sx` until `}` closed.

</details>

**4. Why does** `int& makeNum() { int a = 7; return a; }` **trigger** `-Wreturn-local-addr`?

<details class="answer">
<summary>Ask when `a` stops existing</summary>

`a` is a local variable destroyed when `makeNum()` returns. Returning `int&` gives the caller a reference to dead stack memory. Return `int` by value instead.

</details>

**5. Why is** `const int MOD = 1000000007;` **safe as a global while** `int cnt = 0;` **is risky?**

<details class="answer">
<summary>Can a `const` value leak stale changes into test case 2?</summary>

`const` guarantees `MOD` never changes, so every test case sees the exact same value. A mutable `cnt` can carry leftover counts across `solve()` calls if you forget to reset it.

</details>

**6. A beginner allocates** `vector<int> a;` **locally inside** `solve()` **and expects** `t = 10^4` **cases with** `n = 10` **each. Does a local** `vector` **hurt performance?**

<details class="answer">
<summary>Compare `10^4` tiny allocations with bug safety</summary>

No — `10^4` tiny vectors finish in a few milliseconds and guarantee zero stale data between test cases. Only move a container out if `n` is huge AND profiling proves allocation is slow (and then clear only `0..n-1`).

</details>

### Change one thing

Suppose you *must* count the total number of valid items processed **across all** `t` **test cases combined** (to print one grand total at the very end of `main()`). Should that counter be a global?

Even better than a global: make `int solve()` **return** the count for its own test case, and accumulate `long long grand = 0; while (t--) grand += solve();` inside `main()`! Zero globals needed, every test case stays self-contained, and `grand` is unmistakably scoped to `main()`.
