---
id: LNG-09.05
title: "Default arguments"
level: L1
hard: false
prereqs: ["LNG-09.04"]
cues: ["default arguments", "optional parameters", "rightmost rule", "default + overload ambiguity", "redefinition of default argument", "formatPadded", "default vs overload"]
---

> [!story] The missing argument stuck in the middle
> A programmer wants `x` to default to `1` and `pad` to default to `'0'`, while keeping `width` required. They write `int bad(int x = 1, int y)`. GCC rejects the very first line before `main()` even runs!
>
> {{code: LNG-09/default-gap-bug.cpp}}

{{trace: LNG-09/default-gap-bug.diag.md}}

Because C++ matches arguments strictly by **position** (left to right), leaving a required parameter *after* a defaulted one makes calling impossible without guessing which slot the caller skipped! So C++ enforces one firm rule: **default arguments must sit together at the rightmost end of the parameter list.**

A **default argument** lets you write a fallback value right in the function's parameter list (`TOUR` §3.4.1). When a caller omits that trailing argument, the compiler silently plugs in the fallback value at the call site.

### The picture

> [!picture] A café order form with pre-ticked boxes at the bottom
> Imagine a short printed order slip:
> 1. Drink name: **_______** *(must fill in)*
> 2. Cup size: *(pre-ticked: **Medium**)*
> 3. Sugar cubes: *(pre-ticked: **0**)*
>
> If you write only *"Latte"*, the barista uses **Medium** and **0** sugar. If you write *"Latte, Large"*, the barista uses **Large** and **0** sugar. You cannot skip line 2 ("Cup size") and still specify line 3 ("Sugar") by position alone — there is no blank column on a plain comma-separated call!
>
> | On the order slip | In C++ |
> |---|---|
> | Drink name (required) | `long long x` |
> | Pre-ticked cup size (optional) | `int width = 4` |
> | Pre-ticked sugar (optional) | `char fill = '0'` |
> | Writing only `"Latte"` | `formatPadded(7)` → `formatPadded(7, 4, '0')` |
> | Writing `"Latte, Large"` | `formatPadded(42, 6)` → `formatPadded(42, 6, '0')` |
> | Trying to pre-tick line 1 while leaving line 2 blank | Compile error (`default-gap-bug.cpp`) |

![Two rows showing legal rightmost defaults format(x, width = 4, pad = "0") where trailing arguments may be omitted, versus illegal gap format(x = 1, width, pad = "0") rejected by the compiler.](img/defaults.svg)

Look at `img/defaults.svg`. Move any required parameter to the left, and every optional parameter to the right.

### Example 1 · Padding signed integers with defaults

**The task.** Write one helper `formatPadded(x, width = 4, fill = '0')` that pads `x` on the left so the total string length (including `'-'` if negative!) is at least `width`. Padding characters go **after** the minus sign (so `-7` padded to width `5` with `'0'` prints `-0007`, never `000-7`!).

Handle `LLONG_MIN` safely by converting magnitude into `unsigned long long` (`0ULL - (unsigned long long)x`, avoiding signed negation overflow!):

{{code: LNG-09/format.teach.cpp region=format}}

> [!pause] Trace all three lines of `format.in`
> What does `formatPadded(7)` return? `formatPadded(42, 6)`? `formatPadded(-7, 5, '.')`?

{{trace: LNG-09/format.run.md}}

Notice one clean detail: all three call shapes (`1` arg, `2` args, `3` args) share **one single function body**. Zero duplicated logic (`TOUR` §3.4.1).

The contest version tightens the return line:

{{code: LNG-09/format.contest.cpp region=format}}

Both versions agreed with a brute-force character-inserting oracle across 1,000 random queries and 3 edge bundles (including `0`, negative numbers, `width < digits.size()`, and `LLONG_MIN = -9223372036854775808`!).

### Every legal call shape expanded

For `string formatPadded(long long x, int width = 4, char fill = '0')`, trace all possible calls:

| Call you write | Expanded call GCC compiles | Return value |
|---|---|---|
| `formatPadded(7)` | `formatPadded(7, 4, '0')` | `"0007"` |
| `formatPadded(7, 6)` | `formatPadded(7, 6, '0')` | `"000007"` |
| `formatPadded(7, 6, '.')` | `formatPadded(7, 6, '.')` | `".....7"` |
| `formatPadded(-7, 5, '.')` | `formatPadded(-7, 5, '.')` | `"-...7"` |
| `formatPadded(12345)` | `formatPadded(12345, 4, '0')` | `"12345"` |
| `formatPadded()` | **Compile error!** | Required `x` missing |
| `formatPadded(7, , '.')` | **Compile error!** | Cannot skip middle slot |

### Prototype + definition split (the once-only rule)

When splitting declaration and definition, put the defaults **only** on the forward declaration above `main()`:

{{code: LNG-09/snippets.cpp region=splitproto}}

Putting `= 4` in both places triggers a compile error (`default argument given for parameter 2`). Leaving `= 4` only on the bottom definition makes `main()` fail with `too few arguments` because the compiler reads top to bottom!

### Another handy contest helper with defaults

A tiny vector printer uses default separator `" "` so one function prints space-separated, comma-separated, or one-per-line output:

{{code: LNG-09/snippets.cpp region=printvec}}

Call `printVec(a)` for normal contest output, `printVec(a, "\n")` for one number per line, or `printVec(a, ", ")` for quick local debugging. Notice `const vector<long long>&` avoids copying `a` ([[LNG-09.02]])!

### Worked example 2 · A reusable `clampVal` helper with defaults

A range clamp is useful in nearly every simulation problem (`LNG-08.03`). Give it sensible fallback bounds `[0, 100]` using defaults:

{{code: LNG-09/snippets.cpp region=clamppct}}

Watch how clean every call reads:
- `clampPct(135)` clamps to `[0, 100]` and returns `100`.
- `clampPct(-5)` returns `0`.
- `clampPct(12, 10)` clamps to `[10, 100]` and returns `12`.
- `clampPct(12, 10, 11)` clamps to `[10, 11]` and returns `11`.

Notice how the **order** of parameters matters! Put the **most frequently changed** parameter first (`x`), the second most common next (`lo`), and the least frequently changed last (`hi`). That lets callers omit the rare knobs while keeping common calls ultra-short.

### Default arguments with `const&` parameters

Can a default value be a `string` or `vector`? Yes — when passed by `const&`!
- `void printVec(const vector<long long>& a, const string& sep = " ")` is completely valid because `const string&` can bind to the temporary `string(" ")` created at the call site.
- Dropping `const` (`string& sep = " "`) fails to compile for the exact reason taught in [[LNG-09.02]]: a non-const reference cannot bind to a temporary!

### A quick check on evaluation time

Remember one subtle fact: **a default expression is evaluated on every call that omits it**, not once at program start. Passing a simple constant (`0`, `4`, `'0'`, `true`, `""`, `" "`) is free. Never put an expensive function call like `int limit = computeBigThing()` inside a default argument!

### Combining overloading with defaults safely

Look at how `formatScore` in this article's Practice assignment combines both tools without ambiguity:

{{code: LNG-09/snippets.cpp region=combo}}

Why does **every** call resolve cleanly with zero clash?
- If the **first** argument is a number (`formatScore(7)`, `formatScore(7, 6)`, `formatScore(-7, 5, '.')`), only overload 1 accepts a number first.
- If the **first** argument is a `string` (`formatScore("P1", 7)`, `formatScore("P1", 7, 6, '_')`), only overload 2 accepts a string first.
- The first parameter alone partitions every possible call into two disjoint sets!

By contrast, `add(int)` and `add(int, int = 1)` overlapped on single-argument `add(5)` and failed to compile. Before mixing defaults and overloads, always test the **shortest** legal call of each overload in your head and verify only one candidate can accept it!

### Quick checklist for writing default arguments

1. Place required parameters on the left and defaulted parameters on the right (no gaps).
2. Order optional parameters from *most frequently changed* to *rarely changed*.
3. When splitting prototype and body, put `= val` on the prototype **only**.
4. Use cheap constants (`0`, `-1`, `""`, `' '`, `true`), never slow function calls.
5. For `string` or `vector` defaults, accept by `const T&` so temporary defaults bind cleanly.
6. Test the **shortest** call of every overload when defaults and overloads live in the same file.

Even built-in library functions use default arguments quietly behind the scenes. For example, `string(n, '0')` fills with `'0'`, `vector<int>(n)` defaults every element to `0` (`vector<int>(n, -1)` overrides it!), and `substr(pos)` defaults the length to the end of the string. Recognising that pattern makes reading C++ documentation effortless.

### Default arguments vs overloading

When should you pick a default argument over an overload (`TOUR` §3.4.1)?

| Situation | Better tool | Why |
|---|---|---|
| Same algorithm, common fallback values (`base = 10`, `width = 4`, `fill = '0'`) | **Default argument** | One body, zero duplication, easy to maintain |
| Different code needed for different types (`int` vs `string` vs `vector`) | **Overloading** | Parameter types genuinely differ |
| Calling with **both** optional args set in arbitrary order | Distinct names or `struct` options | C++ lacks named arguments |

Count the arguments, then compare their types. With `f(int)` and `f(double, int = 0)`, the call `f(3)` selects the exact `int` match. If both first parameters are `int`, the default lets both candidates match equally well. Here is what GCC reports for that tie.

{{code: LNG-09/default-ambig-bug.cpp}}

{{trace: LNG-09/default-ambig-bug.diag.md}}

Both `add(int)` and `add(int, int = 1)` can match `add(5)` equally well, so the call is **ambiguous**.

### Two more exact C++ rules for defaults

1. **Write the default value only ONCE** when using a prototype. Put `= 4` on the **forward declaration** above `main()`, and omit it on the definition below (`string formatPadded(long long x, int width, char fill) { ... }`). Writing `= 4` in both places is a **redefinition compile error**!
2. **Default arguments are NOT part of the function's type.** The compiler pastes each fallback literal into the call site during compilation. If you change a default value, every caller gets the new value on the next compile.

> [!why] Why positional defaults eliminate duplicated overload wrappers
> Compare writing three overloads vs one default-argument function:
>
> - Three overloads: `f(x)` calls `f(x, 4)`, `f(x, w)` calls `f(x, w, '0')`, and `f(x, w, ch)` does the real work.
> - One defaulted function: `f(long long x, int width = 4, char fill = '0')` does the real work directly.
> - When the compiler sees `f(7)`, it literally compiles `f(7, 4, '0')` — **zero** extra wrapper function, **zero** extra call frame, and only **one** signature to update if the default ever changes.

### What it costs

Default arguments cost **zero** runtime and **zero** extra memory. At compile time, omitted trailing slots are filled in verbatim before generating machine code.

### Where the picture breaks

- **On a real order slip, you can leave line 2 blank and still fill in line 3 ("Latte, [blank], 2 sugars").** In C++, `formatPadded(7, , '.')` is a **syntax error** — you can omit parameters only from the right end inward.
- **On a form, changing a pre-ticked box is visible right on the paper.** At a C++ call site `formatPadded(7)`, the `4` and `'0'` are invisible unless you check the function header!
- **Pre-ticked boxes are fixed constants.** Default expressions rarely depend on earlier parameters (writing `void f(int a, int b = a)` is **illegal** in C++!).

### Seven small failures

> [!watch] Putting a default before a required parameter
> In `default-gap-bug.cpp`, `int bad(int x = 1, int y)` failed to compile. Move required parameters to the left and defaulted parameters to the right.

> [!watch] Combining a default argument with a matching shorter overload
> In `default-ambig-bug.cpp`, `add(int)` and `add(int, int = 1)` made `add(5)` ambiguous. Delete the shorter overload and keep one defaulted function.

> [!watch] Repeating `= defaultVal` in both prototype and definition
> Writing `int f(int x = 0);` above `main()` and `int f(int x = 0) { ... }` below fails with `default argument given for parameter 1`. Keep `= 0` only on the prototype.

> [!watch] Leaving out an argument in the middle
> `f(7, , '.')` is a syntax error. Default values are filled only from the **end**. If you want the third one, you must also give the second: `formatPadded(7, 4, '.')`. Put the argument that changes most often in front.

> [!watch] Forgetting the minus sign in `width` calculation
> In `format.teach.cpp`, counting only `digits.size()` instead of `sign.size() + digits.size()` prints `-00007` (width `6`) instead of `-0007` (width `5`).

> [!watch] Negating `LLONG_MIN` directly with `-x`
> `-(-9223372036854775808LL)` overflows signed `long long` (UB)! Convert via `0ULL - (unsigned long long)x` (`format.teach.cpp` line 9).

> [!watch] Referring to another parameter inside a default (`void f(int a, int b = a)`)
> C++ forbids using one parameter as the default of another (evaluation order is unspecified). Use an overload or sentinel (`int b = -1; if (b == -1) b = a;`).

### Check yourself

**1. Given** `string formatPadded(long long x, int width = 4, char fill = '0');`, **what does each call return?**
- (a) `formatPadded(7)`
- (b) `formatPadded(7, 6)`
- (c) `formatPadded(-7, 5, '_')`
- (d) `formatPadded(12345, 3)`

<details class="answer">
<summary>Plug in missing defaults from the right, and include `'-'` in total length</summary>

(a) `"0007"`. (b) `"000007"`. (c) `"-___7"` (1 sign + 3 pads + 1 digit = 5). (d) `"12345"` (already wider than `3`, so zero padding!).

</details>

**2. Which declaration is legal?**
- (A) `void log(int x, int base = 10, bool nl = true);`
- (B) `void log(int x, int base = 10, bool nl);`
- (C) `void log(int x = 0, int base, bool nl = true);`

<details class="answer">
<summary>Check for any required parameter sitting to the right of a default</summary>

Only **(A)** is legal! Both (B) and (C) put a required parameter after a defaulted one.

</details>

**3. You write** `int f(int x = 5);` **above** `main()` **and** `int f(int x = 5) { return x * 2; }` **below** `main()`. **Why does GCC reject it?**

<details class="answer">
<summary>Remember the once-only rule for prototypes + definitions</summary>

A default argument may be specified only **once** in a given scope (on the forward declaration). Remove `= 5` from the definition line below `main()`.

</details>

**4. Why does** `add(5)` **fail to compile when both** `int add(int a);` **and** `int add(int a, int b = 1);` **exist?**

<details class="answer">
<summary>Ask how many arguments each candidate accepts</summary>

Both functions accept a single `int` argument (`add(int)` directly, `add(int, int = 1)` using its default `b = 1`). Neither beats the other, so the call is ambiguous.

</details>

**5. You want** `int lo = 0, int hi = n` **where** `hi` **defaults to a vector's size** `n`**. Since** `int hi = n` **is illegal, what clean pattern works?**

<details class="answer">
<summary>Pass a sentinel like `-1` inside the default, then assign inside the body</summary>

Use `int hi = -1`, then put `if (hi == -1) hi = (int)a.size();` on line 1 of the function body (or write a 1-line overload).

</details>

**6. How many bytes of runtime overhead does omitting a default argument add compared to passing it explicitly?**

<details class="answer">
<summary>Ask when the default value is filled in</summary>

Zero bytes and zero extra CPU cycles. The compiler inserts the default literal right at the call site while compiling.

</details>

### Change one thing

Suppose Example 1 must also support **right-padding** (so `"42"` with `width = 5, fill = '.', leftPad = false` prints `"42..."`). How do you add that option cleanly **without breaking** any existing 1-, 2-, or 3-argument call?

Append a fourth default parameter on the **right**: `bool leftPad = true`! All existing calls (`formatPadded(7)`, `formatPadded(42, 6)`, `formatPadded(-7, 5, '.')`) still compile unchanged because `leftPad` defaults to `true`. When `leftPad` is `false`, return `sign + digits + string(width - total, fill)`.
