---
id: LNG-09.04
title: "Overloading"
level: L1
hard: false
prereqs: ["LNG-09.01"]
cues: ["function overloading", "same name different parameters", "overload resolution", "ambiguous call", "cannot overload by return type", "std collision min count", "implicit conversion trap"]
---

> [!story] The ambiguous call that stopped the compiler
> A programmer writes two `show` helpers: one taking `(int, double)` and one taking `(double, int)`. Both compile cleanly on their own. The instant `main()` calls `show(0, 0)`, GCC refuses to build the program!
>
> {{code: LNG-09/ambig-bug.cpp}}

{{trace: LNG-09/ambig-bug.diag.md}}

Neither overload is a better match for `(int, int)`. Picking the first requires converting the second argument (`int` to `double`). Picking the second requires converting the first argument (`int` to `double`). Because both cost the exact same tie-break score, the compiler refuses to guess and flags the call **ambiguous**.

**Function overloading** lets you define two or more functions with the **exact same name**, as long as their **parameter lists differ** in count or types (`TOUR` §1.3). You already use overloading every day: `cout << 42`, `cout << 3.14`, and `cout << "hi"` all call different `<<` overloads selected by the right-hand type!

### The picture

> [!picture] One labelled button that fits different plugs
> Think of a smart charging station with one label: **Charge**. It has two sockets — one round socket for small earbuds (`shapeArea(side)`), and one wide two-pin socket for laptops (`shapeArea(w, h)`). You do not have to remember separate names like `chargeEarbuds` and `chargeLaptop`. The plug shape in your hand decides automatically which socket handles it.
>
> | At the charging station | In C++ overloading |
> |---|---|
> | One label on the box ("Charge") | Shared function name (`shapeArea`, `printVal`) |
> | Number and shape of pins on the plug | **Parameter count and types** (`(long long)` vs `(long long, long long)`) |
> | Plugging into the matching socket | Compile-time **overload resolution** |
> | A universal plug that fits two sockets equally badly | **Ambiguous call** error (`ambig-bug.cpp`) |
> | Expecting the wall electricity coming *out* to pick the socket | Illegal **return-type-only** overloading (`rettype-bug.cpp`) |

![Three function calls printVal(42), printVal(3.14), and printVal("hi") routing to three distinct overloads, while ambiguous printVal(0, 0) fails to compile.](img/overload.svg)

Look at `img/overload.svg`. The compiler picks the matching function at **compile time** — before your program ever runs.

### Example 1 · One `shapeArea` name for squares and rectangles

**The task.** Read `q` queries. Type `1 s` asks for the area of a square of side `s`. Type `2 w h` asks for the area of a rectangle of width `w` and height `h`. Negative or zero sides give area `0`.

Both jobs mean the exact same concept (*area of a box*), so overloading `shapeArea` with 1 parameter vs 2 parameters reads cleanly (`TOUR` §1.3 emphasises keeping the **same meaning** across overloads!):

{{code: LNG-09/areaov.teach.cpp region=overload}}

> [!pause] Which overload runs for each line of `areaov.in`?
> Check `1 5` and `2 3 7`. Does the choice happen while running, or while compiling?

{{trace: LNG-09/areaov.run.md}}

Notice the choice happens completely at **compile time**. Line `shapeArea(s)` binds directly to the 1-parameter function, and line `shapeArea(w, h)` binds directly to the 2-parameter function.

The compact contest version keeps both signatures identical:

{{code: LNG-09/areaov.contest.cpp region=overload}}

Both versions agreed on 1,000 random query batches and 3 edge cases (`0`, negatives, and `10^9` sides giving `10^18`).

### What can (and cannot) distinguish overloads

C++ compares **only the function name and parameter types** (called the *signature*):

| Pair of declarations | Legal overload? | Why |
|---|---|---|
| `f(int)` and `f(double)` | **Yes** | Different parameter type |
| `f(int)` and `f(int, int)` | **Yes** | Different parameter count |
| `f(int)` and `f(int x)` | No (same!) | Parameter names are ignored |
| `int f()` and `double f()` | **No (error!)** | Return type alone never distinguishes overloads |
| `f(int)` and `f(const int)` | No (same!) | Top-level `const` on a **value** parameter is ignored |
| `f(string&)` and `f(const string&)` | **Yes** | `const` on a reference **does** differ |

Watch the return-type-only rule fail directly:

{{code: LNG-09/rettype-bug.cpp}}

{{trace: LNG-09/rettype-bug.diag.md}}

Why does C++ ban overloading on return type? Because callers are allowed to ignore return values! If someone writes `pick();` on its own line, the compiler has no clue whether they meant `int pick()` or `double pick()`.

### How the compiler ranks candidates (the short version)

When you call `f(arg)`, the compiler prefers candidates in roughly this order:
1. **Exact match** (no conversion needed: `int` → `int`).
2. **Promotion** (`char` / `short` → `int`, `float` → `double`).
3. **Standard conversion** (`int` → `double`, `int` → `long long`, `double` → `int`).

For `f(long long)` and `f(double)`, calling `f(1)` requires a conversion of the same rank either way. Neither wins, so the call is ambiguous. Write `f(1LL)` or `f(1.0)` to give one candidate an exact match. More complex overload sets have additional tie-breaking rules.

And watch out for one sneaky competitive-programming collision: `using namespace std;` brings hundreds of overloaded standard names into global scope (`min`, `max`, `count`, `distance`, `rank`, `next`, `prev`, `hash`). Defining a global variable or helper with one of those names can collide with `std::` overloads in surprising ways! Give your helpers specific names (`myGcd`, `cntVal`, `gridDist`).

> [!why] Why overloading has zero runtime cost ("name mangling")
> You might wonder whether having two `shapeArea` functions forces the program to run an `if` check at every call. It does not!
>
> - During compilation, GCC encodes each overload's parameter types straight into its internal machine symbol name (for example, `shapeArea(long long)` vs `shapeArea(long long, long long)` become completely distinct names in the object file).
> - That step is called **name mangling**.
> - By the time the executable is built, the two functions are as separate as `squareArea` and `rectArea`!
> - Zero lookup table, zero branch, zero slowdown.

### Eight calls through the overload ladder

Suppose a file defines these four overloads:
- `void tag(int x)`
- `void tag(double x)`
- `void tag(const string& x)`
- `void tag(bool x)`

Trace which overload GCC picks on eight concrete calls:

| Call | Chosen overload | Rule used |
|---|---|---|
| `tag(42)` | `tag(int)` | Exact match |
| `tag(3.14)` | `tag(double)` | Exact match |
| `tag('A')` | `tag(int)` | Integral promotion (`char` → `int`) |
| `tag(3.5f)` | `tag(double)` | Floating promotion (`float` → `double`) |
| `tag(true)` | `tag(bool)` | Exact match |
| `tag(string("hi"))` | `tag(const string&)` | Exact match |
| `tag("hi")` | `tag(bool)` (**surprise!**) | Built-in pointer-to-`bool` beats user-defined `std::string` conversion! |
| `tag(5LL)` | **Ambiguous error!** | `long long` converts equally to `int`, `double`, and `bool` |

Read those last two rows twice!
1. Never pair `f(bool)` with `f(const string&)` if someone might pass `"hi"`. Add `f(const char*)` or pass `string("hi")` (`"hi"s`).
2. Whenever you see `ambiguous`, check if a literal like `0`, `5`, or `5LL` sits halfway between two numeric overloads (`int`, `long long`, `double`).

### Safe naming under `using namespace std;`

Most competitive-programming templates write `using namespace std;`. That imports dozens of overloaded standard functions into global scope. Avoid naming your own helpers or global variables after these common collisions:

| Risky name | Already used by `std::` | Safer helper name |
|---|---|---|
| `count` | `std::count` (iterator range count) | `cnt`, `freqCount` |
| `distance` | `std::distance` (iterator gap) | `dist`, `gridDist` |
| `next` / `prev` | `std::next` / `std::prev` | `nxt` / `prv` |
| `rank` | `std::rank` (type trait) | `rnk`, `posRank` |
| `hash` | `std::hash` (hash functor) | `hval`, `strHash` |
| `data` / `size` | `std::data` / `std::size` (C++17) | `arr`, `len`, `sz` |
| `min` / `max` | `std::min` / `std::max` | `myMin`, `bestVal` |

Picking clear domain names prevents bizarre 40-line template error messages inside `<bits/stdc++.h>`.

### When to overload — and when to pick distinct names

Overloading shines when the caller thinks of **one single action** across different inputs. Good examples:
- `shapeArea(side)` and `shapeArea(width, height)` — both compute the area of a rectangular box.
- `printVal(int)`, `printVal(double)`, and `printVal(const string&)` — all display a value on screen.
- `readVec(vector<int>& a)` and `readVec(vector<long long>& a)` — both fill a vector from `cin`.

Avoid overloading when two versions differ subtly in **meaning** or **units**. For instance:
- `dist(x, y)` (from the origin) vs `dist(x1, y1, x2, y2)` (between two points) is clear.
- `angle(deg)` vs `angle(rad)` — **bad**! Both take a single `double`, so you cannot tell units apart at the call site. Use `fromDeg(double)` and `fromRad(double)` instead.

### Tracing a subtle ambiguity: `0` and numeric literals

In C++, bare `0` has type `int`, `0LL` has type `long long`, `0.0` has type `double`, and `0.0f` has type `float`. Whenever two numeric overloads exist, write the exact suffix for the literal you want:

| Literal | Exact C++ type | Matches directly |
|---|---|---|
| `5` | `int` | `f(int)` |
| `5LL` | `long long` | `f(long long)` |
| `5.0` | `double` | `f(double)` |
| `5.0f` | `float` | `f(float)` |
| `'5'` | `char` (value `53`) | `f(char)` (promotes to `int` if missing) |
| `"5"` | `const char[2]` | `f(const char*)` (beats `std::string`!) |

Notice how `'5'` (single quotes, one character with ASCII code `53`) and `"5"` (double quotes, a string literal) hit completely different overloads!

### Real contest example: overloading `operator<<` preview

Even `cout << x` is built from overloading! Every built-in type (`int`, `long long`, `double`, `char`, `string`) has its own `operator<<` overload in `<iostream>`. Later, when you define your own `struct Point` (`LNG-14`), you can overload `operator<<` so `cout << p` prints points naturally too!

### Quick overload check before compiling

When GCC refuses an overloaded call, run down these three questions in ten seconds:
1. **Did two overloads differ** *only* **in return type?** Rename one (`pickInt` vs `pickDouble`).
2. **Did an argument sit halfway between two numeric types** (`int` vs `double` vs `long long`)? Add a literal suffix (`5LL`, `5.0`) or an explicit cast (`(long long)x`).
3. **Did a string literal** `"hi"` **hit** `f(bool)` **instead of** `f(const string&)`? Pass `string("hi")` or add an overload `f(const char*)`.

Remember also that **namespaces** isolate identical names cleanly (`TOUR` §3.3). That is why `std::count` never clashes with `myHelper::count` unless you write `using namespace std;`! In contest templates, keeping `using namespace std;` saves typing, so pick specific helper names (`myGcd`, `cntPairs`, `boxArea`) and move on. When a compiler prints a long overload list saying *candidate 1, candidate 2, ...*, read the **last** line of each candidate message first — it names the exact parameter type that mismatched or tied.

### What it costs

Overloading costs **zero** bytes of memory and **zero** nanoseconds at runtime. The only real cost is human readability: if two overloads do *unrelated* things (for example, `f(int)` prints a prime factor while `f(double)` formats a currency string), readers get confused quickly. Follow `TOUR` §1.3: **overload only when both versions implement the exact same idea.**

### Where the picture breaks

- **A universal plug physically jams into the wrong socket if you force it.** In C++, implicit conversions (`int` to `double`, `char` to `int`) silently redirect calls to an unexpected overload! Watch `f(long long)` vs `f(int)`: calling `f(3.5)` is **ambiguous** because `double` converts equally badly to both `int` and `long long`.
- **Two outlets on a real wall run independently.** Two C++ overloads share a name, so adding a new overload can suddenly break an **old** call site that used to compile cleanly by making it ambiguous.
- **Renaming a plug does not change its shape.** In C++, renaming a parameter (`f(int a)` vs `f(int b)`) changes nothing.

### Seven small failures

> [!watch] Calling `show(0, 0)` with `(int, double)` and `(double, int)` overloads
> In `ambig-bug.cpp`, both overloads need one `int`-to-`double` conversion, causing an ambiguity error. Cast one argument (`show(0, 0.0)`) or add an explicit `(int, int)` overload.

> [!watch] Trying to overload only by return type
> In `rettype-bug.cpp`, `int pick()` and `double pick()` fail to compile. Give them different names (`pickInt`, `pickDouble`) or different parameters.

> [!watch] Assuming `f(int)` and `f(long long)` handle `f(3.5)` cleanly
> `double` converts to `int` and `long long` at the **same** conversion rank, making `f(3.5)` ambiguous! Pass `3LL` or add a `double` overload.

> [!watch] Colliding with `std::` overloads under `using namespace std;`
> Naming a helper or global `count`, `rank`, `hash`, `next`, `prev`, or `distance` can clash with standard library functions! Use clear prefixes or descriptive names (`totalCnt`, `myDist`).

> [!watch] Passing string literals `"hi"` to `f(bool)` vs `f(string)`
> Surprise C++ quirk! A string literal `"hi"` converts to `bool` (pointer to `bool`, a standard conversion) **faster** than to `std::string` (a user-defined conversion)! So `f("hi")` picks `f(bool)` instead of `f(string)`! Pass `string("hi")` or add `const char*`.

> [!watch] Overloading two functions that mean completely different things
> Using `calc(x)` for factorials and `calc(x, y)` for area hides bugs. Overload only when every version shares the same meaning.

> [!watch] Forgetting `const` differs on references (`&` vs `const&`)
> Defining both `f(vector<int>&)` and `f(const vector<int>&)` is legal, yet surprising if the two bodies accidentally drift apart. Keep one `const&` overload unless mutation genuinely differs.

### Check yourself

**1. Which overload gets called for each call given** `void g(int);`, `void g(double);`, **and** `void g(int, int);`?
- (a) `g(5)`
- (b) `g(2.5)`
- (c) `g(3, 4)`
- (d) `g(5LL)`

<details class="answer">
<summary>Check exact matches first, then notice `long long` in (d)</summary>

(a) `g(int)` exact. (b) `g(double)` exact. (c) `g(int, int)` exact. (d) **AMBIGUOUS!** `long long` converts equally to `int` and `double`!

</details>

**2. Why does** `int pick(); double pick();` **fail to compile?**

<details class="answer">
<summary>Think about a caller writing `pick();` without assigning it</summary>

C++ ignores return types during overload resolution. Only parameter count and types distinguish overloads.

</details>

**3. Given** `void show(int a, double b);` **and** `void show(double a, int b);`, **name two ways to fix** `show(0, 0);`.

<details class="answer">
<summary>Either break the tie at the call site or add a match</summary>

Either cast one argument (`show(0, 0.0)` or `show(0.0, 0)`), or add a third overload `void show(int a, int b)`.

</details>

**4. Why can** `void f(bool)` **beat** `void f(string)` **when you call** `f("hello")`?

<details class="answer">
<summary>Compare `"hello"` (`const char[6]`) converting to `bool` vs `std::string`</summary>

For this one argument, converting a string literal to `bool` uses a standard conversion sequence. Constructing a `std::string` requires a user-defined conversion. The standard sequence wins here. Pass `std::string("hello")` to select the string overload directly.

</details>

**5. Is** `void f(int x)` **plus** `void f(const int x)` **a valid overload pair?**

<details class="answer">
<summary>Remember: by-value parameters copy the argument</summary>

No — top-level `const` on a by-value parameter does not change what callers can pass, so the compiler treats them as identical redefinitions.

</details>

**6. Does overloading slow down a tight loop running** `10^7` **times?**

<details class="answer">
<summary>Ask when overload resolution happens</summary>

No — resolution happens entirely at compile time via name mangling. Runtime speed is identical to giving each function a unique name.

</details>

### Change one thing

Suppose Example 1 adds a **circle** query `3 r` (using `double` radius `r`, returning `double` area `3.14159265358979 * r * r`). Can we overload `shapeArea(double r)` alongside `shapeArea(long long s)`?

Yes — `double` and `long long` are distinct parameter types! **Watch one trap though:** calling `shapeArea(5)` calls the `long long` square overload (`25`), while `shapeArea(5.0)` calls the `double` circle overload (`78.5398...`), and calling `shapeArea((int)5)` becomes **ambiguous** because `int` converts equally to `long long` and `double`! For mixed `int`/`double` math, a distinct name like `circleArea(double r)` is much safer.
