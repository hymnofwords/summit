---
id: LNG-09.01
title: "Parameters and return values"
level: L1
hard: false
prereqs: ["LNG-08.05", "LNG-06.02"]
cues: ["functions", "parameters vs arguments", "return value", "void", "forward declaration", "prototype", "missing return UB", "-Werror=return-type", "multiple returns", "early return", "composition"]
---

> [!story] The function that silently forgets zero
> A helper function `signOf(int x)` promises to return `1` for positive numbers, `-1` for negative numbers, and `0` for zero. It handles positive and negative inputs properly. On `0`, the function falls off the closing brace without returning a value.
>
> {{code: LNG-09/missing-ret.cpp region=bug}}

{{trace: LNG-09/missing-ret.diag.md}}

Without `-Werror=return-type`, GCC warns and still builds an executable. On `0`, your program triggers **undefined behaviour** — it can print garbage, crash, or change output between `-O0` and `-O2`! Both `MC` (Takeaway 7.1 #5 [[book:MC:109|(MC, p. 97)]]) and `PAPS` ([[book:PAPS:52|(PAPS, pp. 40–41)]]) stress the same contract: every non-`void` function must hand back a value along **every** possible path.

A **function** is a named, reusable mini-program. It receives inputs (**parameters**), runs its body, and hands back one output (**return value**). Writing small named functions turns a long `main()` into short, readable building blocks that you can test once and trust everywhere. As Stroustrup observes in `TOUR` §1.3, shorter functions cut error counts sharply — if you cannot pick a clean name for what a function does, the design needs a rethink.

### The picture

> [!picture] The kitchen pass in a busy café
> Think of calling a function like sliding an order ticket across a kitchen pass. The waiter writes down the ingredients needed (**arguments**). The chef reads them onto clean prep bowls (**parameters**), cooks the dish inside the kitchen, and sets **one** plated meal back on the pass (**return value**). For a job like wiping down a table (`void`), the chef performs the task and places no plate on the pass.
>
> | In the café | In C++ |
> |---|---|
> | The recipe card title and ingredient list | Function signature: `long long area(long long w, long long h)` |
> | Exact numbers written on one order ticket | **Arguments** at the call site: `area(7, 4)` |
> | Fresh prep bowls on the chef's counter | **Parameters** inside the function: `w = 7`, `h = 4` |
> | Handing one finished plate back across the pass | `return w * h;` |
> | Throwing a finished plate straight into the bin | Calling `area(7, 4);` without storing or printing it |
> | A task that prints or cleans instead of plating | `void printBox(long long w, long long h)` |
> | Hanging the dish name on the menu before writing the recipe | Forward declaration (prototype): `int doubleIt(int x);` |

![Diagram showing caller main passing argument 7 into parameter x of square(int x), computing 7 times 7 inside the function body, and returning 49 back to result.](img/call.svg)

Look at the arrows in `img/call.svg`. Data enters through the parameter list on the left and leaves through `return` on the right. Notice `a` in `main()` stays `7` after `square(a)` finishes.

### Anatomy of a function

Every function definition has four parts:
1. **Return type** — what type of value comes back (`int`, `long long`, `bool`, `double`, `string`, or `void` for nothing).
2. **Name** — a verb or noun that tells the reader the job (`area`, `isPrime`, `printBox`).
3. **Parameter list** — zero or more typed inputs separated by commas inside `( )`.
4. **Body** — statements wrapped in `{ ... }`.

`MC` highlights two subtle rules about `return` ([[book:MC:109|(MC, p. 97)]]):
- A function can have **multiple** `return` statements. The first one executed stops the function immediately and jumps back to the caller.
- Every `return expr;` must match (or convert cleanly to) the declared return type. A `void` function may use bare `return;` to leave early, never `return 5;`.
- One special exception exists: `main()` implicitly runs `return 0;` if execution reaches its closing brace ([[book:PAPS:53|(PAPS, p. 41)]], [[book:MC:110|(MC, p. 98)]]). Every other non-`void` function **must** end with a `return`.

### Example 1 · Returning a value and printing with `void`

**The task.** Read integers `w` and `h` (`-5 <= w, h <= 10^9`). If either side is `<= 0`, the rectangle's area is `0`. Otherwise its area is `w * h`. Print `WxH -> area`.

Splitting the work into two tiny functions makes the job unmistakable. `area` **computes** a `long long` value without touching `cout`. `printBox` is `void` — it handles only formatting:

{{code: LNG-09/rect.teach.cpp region=rect}}

> [!pause] Trace `rect.teach.cpp` on `7 4` and on `-3 5`
> Which `return` executes on `-3 5`? What happens if `w = 10^9` and `h = 10^9` if the return type were `int` instead of `long long`?

{{trace: LNG-09/rect.run.md}}

On `-3 5`, the early guard `if (w <= 0 || h <= 0) return 0;` fires immediately and skips `w * h`. If the return type were `int`, `10^9 * 10^9 = 10^18` would overflow before leaving the function! The contest version compresses `area` into one clean expression:

{{code: LNG-09/rect.contest.cpp region=rect}}

Notice how `rect.teach.cpp` and `rect.contest.cpp` agreed across 1,000 random rectangles and 5 edge cases (`0 0`, `-3 5`, `5 -3`, `1 1`, and `10^9 10^9`).

### Early returns, guard clauses, and `main` rules

Clean functions handle bad or trivial cases **first**, right at the top. Each check returns immediately instead of wrapping the rest of the function inside nested `if / else` blocks ([[LNG-06.02]]):

{{code: LNG-09/snippets.cpp region=classify}}

Trace every input against `classifyBox`:
- `(0, 5)` hits line 1 and returns `"empty"`.
- `(4, 4)` skips line 1, hits line 2, and returns `"square"`.
- `(7, 3)` skips lines 1 and 2, hits line 3, and returns `"wide"`.
- `(3, 7)` reaches the unconditional fallback on line 4 and returns `"tall"`.

Every single path ends in a `return` string. No variable needs to hold a temporary label. No `else` chain indents to the right edge of your screen.

Also check the special rules for `main()` covered in `MC` §7.2 ([[book:MC:109|(MC, pp. 97–98)]]):
- `main()` always has return type `int`. Avoid non-standard `void main()` — judges reject it under `-std=c++20`.
- Returning `0` (or `EXIT_SUCCESS`) tells the judge your program finished cleanly. Returning any non-zero value (like `EXIT_FAILURE` or `1`) triggers **Runtime Error** on online judges even if your output looks right!
- A bare `return;` inside a `void solve()` finishes one case. Calling `exit(0)` ends the entire program, skipping the remaining cases and the destructors of automatic local objects in active calls. Returning from `main` destroys its automatic locals before program termination.
- Command-line arguments (`int argc, char* argv[]`) pass text strings into `main()`. When `argc > 0`, `argv[0]` contains the program name or an empty string, `argv[1..argc - 1]` hold extra arguments, and `argv[argc]` is always null. You rarely need them on online judges (which use `cin`), yet they are handy for local stress-test generators (`rect.gen.cpp` takes the random seed from `argv[1]`).

### Forward declarations (prototypes)

C++ reads your file from **top to bottom**. If `main()` calls `doubleIt(n)` before the compiler has seen `doubleIt`'s name and types, compilation fails! You have two fixes (`PAPS` Exercise 2.22 [[book:PAPS:53|(PAPS, p. 41)]], `MC` §7.1 [[book:MC:108|(MC, p. 96)]]):
1. Define helpers **above** `main()` (most common in short contest files).
2. Place a **forward declaration** (prototype) above `main()`, and write the body below:

{{code: LNG-09/proto.cpp region=proto}}

{{trace: LNG-09/proto.run.md}}

A prototype ends with a semicolon `;` and needs only the return type, name, and parameter types. Parameter names in a prototype are optional for the compiler, though keeping them helps human readers. Prototypes are required when function `A` calls function `B` and `B` also calls `A` (mutual calls).

### Composing functions and `return` inside loops

You can plug one function call straight inside another, matching `PAPS`'s `add(square(3), 10)` [[book:PAPS:53|(PAPS, p. 41)]]. C++ evaluates inner calls first, then passes their return values outward.

Inside nested loops, `return` is far stronger than `break;`. Compare both tools side by side:

| Statement | What it exits | Typical use |
|---|---|---|
| `continue;` | Remainder of **current** loop iteration | Skip invalid element |
| `break;` | **Innermost** enclosing loop only | Stop searching once found |
| `return expr;` | **Entire function** (even 3 loops deep) | Answer found in helper |
| `exit(0);` | **Entire program** at once | Rarely used in contests |

That makes tiny helper functions the cleanest way to avoid flag variables (compare `innerbreak.cpp` in [[LNG-08.01]]!).

### Writing a clear contract before coding

Before writing a helper, state three short facts in your head (from `MC` §7 [[book:MC:107|(MC, p. 95)]]):
1. **Inputs (preconditions):** what values are legal? For example, `w` and `h` can be any `long long` from `-5` to `10^9`.
2. **Output (postcondition):** what does the return value mean? For example, `area(w, h)` returns `0` if either side is `<= 0`, else `w * h`.
3. **Side effects:** does it print, read `cin`, or mutate globals? Pure calculation helpers should have **none**.

If a bug appears later, check whether the caller broke the precondition or the helper broke its postcondition. That single habit turns a 20-minute debugging hunt into a 20-second check.

> [!why] Why prototypes prevent silent type mismatches
> Suppose a caller passes `int 2` into `double fbar(double x)` (an example from `MC` §7.1 [[book:MC:108|(MC, p. 96)]]).
>
> - Because the compiler already saw the prototype `double fbar(double);`, it knows **both** sides of the contract before compiling the call.
> - On the way **in**, it converts integer `2` to `double` `2.0`.
> - On the way **out**, it knows `fbar(2)` evaluates to `double`, so `fbar(2) / 2` performs floating-point division instead of integer truncation!
> - If a caller passes `"hello"` where `double` is expected, the compiler catches the mismatch immediately at compile time instead of crashing at runtime.
>
> Every single call site is type-checked against one single signature.

### What it costs

Calling a short function under `-O2` costs essentially **zero** runtime. The compiler **inlines** small helpers straight into the caller, producing the exact same machine code as writing the lines inline! You gain clean structure, reuse, and local testability for free.

### Where the picture breaks

- **A café order takes minutes; a C++ function call takes nanoseconds (often zero with** `-O2`**).** Do not hesitate to pull 5 lines of logic into a named helper.
- **A chef can hand out two plates at once on a tray.** A C++ function returns **one** value. To return two or three numbers, pack them in a `pair` / `struct` (`LNG-14`) or pass output variables by reference ([[LNG-09.02]]).
- **A real waiter yells down the pass even if the recipe is missing a step.** C++ allows falling off a non-`void` function to compile without `-Werror`, producing silent undefined behaviour on the missing path.

### Seven small failures

> [!watch] Falling off the end of a non-`void` function
> In `missing-ret.cpp`, `signOf(0)` skipped both `if` returns and fell off the end (UB). Keep `-Wall -Wextra -Werror=return-type` turned on so GCC rejects missing returns every time.

> [!watch] Calling a value-returning function and discarding the result
> Writing `area(7, 4);` on its own line computes `28` and immediately throws it away! Store it (`long long a = area(7, 4);`) or print it (`cout << area(7, 4);`).

> [!watch] Defining a helper below `main()` without a prototype
> Calling `doubleIt(n)` before its declaration produces `'doubleIt' was not declared in this scope`. Put helpers above `main()` or add a prototype `int doubleIt(int x);`.

> [!watch] Returning a value from a `void` function
> Writing `return 0;` inside `void printBox(...)` fails to compile. Use bare `return;` to exit a `void` function early.

> [!watch] Returning `int` when `w * h` overflows 32 bits
> Even if you write `long long a = area(w, h);` in `main()`, if `area`'s return type is `int`, `w * h` truncates to 32 bits before leaving `area`. Make both parameters and return type `long long`.

> [!watch] Expecting `return` inside a helper loop to leave only the loop
> `return` exits the whole function immediately. Use `break;` when you want to continue running code after the loop inside the same function.

> [!watch] Printing debug text inside a pure calculation helper
> Mixing `cout <<` inside `area()` makes the helper unusable inside expressions or silent tests. Keep calculation helpers pure (inputs in, value out) and print in `main()` or a `void` printer.

### Check yourself

**1. What is the difference between a** *parameter* **and an** *argument* **in** `int r = area(7, 4);`?

<details class="answer">
<summary>Match the definition line against the call site</summary>

`w` and `h` in `long long area(long long w, long long h)` are **parameters** (the named slots inside the function). `7` and `4` in `area(7, 4)` are **arguments** (the concrete values passed at that call).

</details>

**2. Trace** `square(x) = x * x`, `add(x, y) = x + y`, **and** `min(x, y)` **on** `min(square(10), add(square(9), 23))` (`PAPS` Ex 2.21).

<details class="answer">
<summary>Evaluate the innermost calls first</summary>

`square(10) = 100`. `square(9) = 81`. `add(81, 23) = 104`. `min(100, 104) = 100`.

</details>

**3. Why does** `int main()` **compile without a** `return 0;` **statement, while** `int signOf(int x)` **triggers** `-Wreturn-type`?

<details class="answer">
<summary>Compare the special C++ rule for `main` against regular functions</summary>

The C++ standard inserts an implicit `return 0;` only at the end of `main()`. Every other non-`void` function causes undefined behaviour if control reaches its closing `}`.

</details>

**4. What happens if you write** `long long area(int w, int h) { return w * h; }` **and call** `area(100000, 100000)`?

<details class="answer">
<summary>Check the types of `w` and `h` during `w * h`</summary>

Both `w` and `h` are `int`, so `w * h` overflows 32-bit `int` **before** converting to the `long long` return type! Change the parameters to `long long` (or write `1LL * w * h`).

</details>

**5. You put** `int helper(int x) { ... }` **below** `main()` **and call it from** `main()`. **What single line above** `main()` **makes it compile?**

<details class="answer">
<summary>Include return type, name, parameter type, and semicolon</summary>

`int helper(int x);`, a declaration. The compiler reads from top to bottom and must know name, parameters and return type before the call. The body may come later.

</details>

**6. Inside** `bool hasZero(const vector<int>& a)`, **write a loop that returns** `true` **on the first** `0` **and** `false` **only after checking every element.**

<details class="answer">
<summary>Decide where `return false;` belongs relative to the loop</summary>

{{code: LNG-09/snippets.cpp region=haszero}}

Putting `else return false;` inside the loop would wrongly give up after inspecting only `a[0]`!

</details>

### Change one thing

Suppose Example 1 must return `-1` for invalid inputs (`w <= 0` or `h <= 0`) and print `"INVALID"` inside `printBox`. What changes?

Change `if (w <= 0 || h <= 0) return -1;` in `area`. Then check `long long a = area(w, h); if (a < 0) cout << "INVALID\n"; else cout << w << 'x' << h << " -> " << a << '\n';` in `printBox`. Notice `area` still stays free of `cout`! (If `0` were also valid, `-1` acts as a clean sentinel because real areas are never negative.)
