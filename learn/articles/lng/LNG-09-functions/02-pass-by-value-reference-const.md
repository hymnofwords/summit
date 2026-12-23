---
id: LNG-09.02
title: "Pass by value, reference and const&"
level: L1
hard: false
prereqs: ["LNG-09.01"]
cues: ["pass by value", "pass by reference", "const reference", "const&", "vector copy O(n)", "swap bug", "rvalue reference error", "cannot bind non-const lvalue reference", "aliasing f(a, a)"]
---

> [!story] The swap that changed nothing
> A beginner writes a helper `badSwap(int a, int b)` to exchange two integers. It swaps them using `tmp`, returns to `main()`, and prints `3 8` — completely unchanged!
>
> {{code: LNG-09/swap-bug.cpp region=bug}}

{{trace: LNG-09/swap-bug.run.md}}

An `int` parameter passed **by value** receives its own copy of the integer (`PAPS` Listing 2.17 [[book:PAPS:53|(PAPS, pp. 41–42)]], `TOUR` §3.4.1). Inside `badSwap`, `a` and `b` are brand-new local copies holding `3` and `8`. The function dutifully swaps those two copies — and throws both away when it returns! Back in `main()`, `x` and `y` were never touched.

That single default hides **two** huge traps:
1. When you **want** a function to modify the caller's variable, copying silently drops your edit.
2. When you pass a `vector<int>` or `string` of size `10^5` inside a loop, copying duplicates all `10^5` elements on **every single call** — turning an `O(n)` program into `O(n^2)` TLE!

C++ gives you three parameter modes to solve both cleanly: **value** (`T`), **reference** (`T&`), and **const reference** (`const T&`).

### The picture

> [!picture] Photocopy, original document, or locked glass case
> Imagine handing a report to a colleague at work.
> - **Pass by value (**`T x`**)** hands them a **photocopy**. They can scribble all over their copy, and your original stays untouched — though photocopying a 500-page binder takes time.
> - **Pass by reference (**`T& x`**)** hands them your **original document**. Zero copying, and every pen mark edits your original directly.
> - **Pass by** `const` **reference (**`const T& x`**)** puts your original behind a **locked glass display case**. Zero copying, and the glass stops them from altering a single letter!
>
> | At the office | In C++ | Cost for `vector` of size `n` | Can modify caller? |
> |---|---|---:|---|
> | Photocopying the binder | `vector<int> v` | `O(n)` time and memory | No |
> | Handing over the original | `vector<int>& v` | `O(1)` (zero copy) | **Yes** |
> | Locked glass display case | `const vector<int>& v` | `O(1)` (zero copy) | No (compile error!) |

![Three side-by-side panels comparing pass by value (makes a private copy, caller untouched), pass by reference T& (aliases caller variable, edits caller directly), and pass by const reference const T& (no copy, read-only, rejects edits).](img/passing.svg)

Look at the bottom line of `img/passing.svg`. As `TOUR` §3.4.1 recommends, keep one simple habit: **pass small types (**`int`**,** `long long`**,** `double`**,** `char`**,** `bool`**) by value. Pass large containers (**`vector`**,** `string`**,** `set`**,** `map`**) by** `const&` **— or by** `&` **when you intend to modify them.**

### Example 1 · Modifying callers with `&` and reading safely with `const&`

**The task.** Read `n` accounts with starting balances `bal[0]..bal[n - 1]` and `q` transfer queries `(u, v, amt)`. For each query with `u != v` and `0 <= amt <= bal[u]`, transfer `amt` from account `u` to account `v`. Print the count of successful transfers, the total balance across all accounts, and the final balances.

Notice how naturally the two reference modes work together:
- `tryTransfer` **needs** to change both accounts, so it takes `long long& from` and `long long& to`.
- `totalBalance` only **reads** the vector, so it takes `const vector<long long>& bal`. Zero copy, and the compiler blocks any accidental `bal[0] = 0;` typo!

{{code: LNG-09/transfer.teach.cpp region=transfer}}

> [!pause] Trace all three queries on `[100, 40, 10]`
> Which query gets rejected, and why does the total sum remain `150` after every step?

{{trace: LNG-09/transfer.trace.md}}

And on `transfer.in`:

{{trace: LNG-09/transfer.run.md}}

The contest version updates the success counter by reference (`int& ok`) too:

{{code: LNG-09/transfer.contest.cpp region=transfer}}

Both versions agreed on 1,000 random banks and 5 edge cases (including `q = 0`, `u == v`, negative `amt`, exact drain `amt == bal[u]`, and `10^12` balances).

### Why `reset(4)` fails for `int&`

Try passing a raw literal `4` to a function taking `int& x` (`PAPS` Exercise 2.23 [[book:PAPS:55|(PAPS, p. 43)]]):

{{code: LNG-09/rvalue-ref-bug.cpp}}

{{trace: LNG-09/rvalue-ref-bug.diag.md}}

GCC prints: `cannot bind non-const lvalue reference of type 'int&' to an rvalue of type 'int'`. Why? Because `x = 0;` promises to modify a real named variable in the caller. A bare number `4` is a temporary value — there is no variable holding `4` to modify!

By contrast, `const int& x` **does** accept `4`, because `const` promises not to mutate it.

### Two sneaky reference details

1. **Aliasing when the same variable is passed twice (**`f(a, a)`**).** Look back at `transfer.teach.cpp`: why did `main()` guard `if (u != v)`? Even with `u == v`, `tryTransfer(bal[0], bal[0], 30)` subtracts `30` and adds `30` back (safe here, though it would wrongly count a self-transfer as succeeded!). In other functions — like `a -= a; b += a;` — passing the same variable for both `int& a` and `int& b` zeroes both out! Always think about what happens if two `&` parameters point to the **same** variable.
2. **Range-for loops use the exact same rule.** Writing `for (string s : words)` copies every string! Writing `for (const string& s : words)` reads every string with zero copy. Writing `for (long long& x : bal) cin >> x;` lets you read input straight into the vector (`transfer.contest.cpp` line 19)!

> [!why] Why passing `vector<int>` by value inside a loop turns `O(n)` into `O(n^2)`
> Suppose `v` has `n = 100000` integers (`400 KB`). You call `int get(vector<int> v, int i) { return v[i]; }` inside a `for` loop from `i = 0` to `n - 1`.
>
> - Even though the body touches only **one** element `v[i]`, C++ obeys the signature `vector<int> v` and allocates and copies all `100,000` integers before entering the function!
> - Repeating that `100,000` times performs $100000 \times 100000 = 10^{10}$ integer copies (~`40 GB` moved!). That hits **TLE** instantly.
> - Changing one character — adding `&` to make `const vector<int>& v` — copies only a single 8-byte address per call. Total work drops from `10^10` to `10^5` (`100,000×` faster!).

### Choosing the right mode in two seconds

Run down this quick table whenever you add a parameter to a helper function or range-for loop:

| Question | Answer | Write |
|---|---|---|
| Must the function modify the caller's variable? | Yes | `T& x` |
| Is the type small (`int`, `long long`, `double`, `char`, `bool`)? | Yes (read-only) | `T x` |
| Is the type large (`vector`, `string`, `set`, `map`, `struct`)? | Yes (read-only) | `const T& x` |
| Do you need a fresh modifiable copy inside the function? | Yes (rare) | `T x` |

Apply the exact same table to range-for loops (`for (auto ... : container)`):
- `for (int x : a)` — fast for `int` or `long long` when reading only.
- `for (int& x : a)` — **required** when modifying (`cin >> x;` or `x *= 2;`).
- `for (const string& s : words)` — **required** to avoid copying every string in the list.
- `for (string& s : words)` — when editing every string in place (for example, lowercasing).

### Measured copy cost: `vector<int>` by value vs `const&`

Suppose a query helper reads one element `v[i]` from a `vector<int>` of length `n`, called `n` times in a loop:

| Array size `n` | By value `vector<int> v` (copies) | By `const vector<int>& v` (refs) | Approx. memory moved (by value) |
|---:|---:|---:|---:|
| `10` | `100` | `10` | `400 B` |
| `1,000` | `1,000,000` | `1,000` | `4 MB` |
| `100,000` | `10,000,000,000` | `100,000` | `40 GB` (`TLE`!) |

Notice how sneaky that bug is! On small sample tests (`n = 5` or `n = 10`), passing by value looks completely instant. On the judge's hidden test (`n = 100,000`), it silently moves **40 gigabytes** of memory and hits **Time Limit Exceeded**. Adding `const` and `&` fixes it in one second.

### What about `swap(a, b)` and returning multiple results?

Remember `badSwap(int a, int b)` from the opening story. Once you add `&`, your helper works on any two integer variables — and C++'s built-in `std::swap(x, y)` already uses references under the hood:

{{code: LNG-09/snippets.cpp region=goodswap}}

Pass-by-reference also lets a helper hand back **two** values before you learn `pair` or `struct` (`LNG-14`). For example, `void minMax(const vector<int>& a, int& mn, int& mx)` reads `a` with zero copy and writes both answers straight into the caller's `mn` and `mx`. (Check that `a` is non-empty before reading `a[0]`!)

### Reading `const` references with expressions and `auto`

Beginners often ask two quick follow-up questions about references:
1. **Can** `const T&` **bind to a temporary result like** `sumVec(getList())`? Yes! In C++, a `const` reference keeps a temporary object alive until the call finishes. You get zero copying and full safety. A plain `T&` cannot bind to a temporary because mutating something about to vanish is almost always a bug.
2. **What does** `for (auto x : v)` **do versus** `for (const auto& x : v)`? Plain `auto` strips references and `const`. Writing `for (auto s : words)` still copies every single `string` in `words`! Writing `for (const auto& s : words)` keeps the reference and avoids every copy.

Check that distinction on `vector<string>` with `100,000` strings of length `100`:
- `for (auto s : words)` copies `10 MB` of text just to read lengths!
- `for (const auto& s : words)` reads every length in place with **zero** allocations.

### A subtle trap: storing a reference locally

You can also create a local alias inside a function, such as `long long& cur = bal[u];`. That saves repeating `bal[u]` five times when updating one account. Be careful when the vector resizes! If you call `bal.push_back(...)` after creating `cur`, the vector may move to a bigger block of memory ([[LNG-10.02]]), leaving `cur` dangling into freed memory. Only hold a local reference to a vector element when the vector's size stays fixed.

### What it costs

| Parameter type | Copy size per call | Best used for |
|---|---:|---|
| `int`, `long long`, `double`, `char`, `bool` | 1–8 bytes (`O(1)`) | Pass **by value** (matches CPU registers!) |
| `T&` | 8-byte address (`O(1)`) | Modifying caller's variable (`swap`, input fill) |
| `const vector<T>&`, `const string&` | 8-byte address (`O(1)`) | Reading any container or string safely |
| `vector<T>`, `string` (by value) | Entire contents (`O(n)`) | Only when you deliberately want a private copy to mutate |

### Where the picture breaks

- **Handing over a real paper document leaves you empty-handed until it comes back.** In C++, both you and the reference parameter access the exact same memory cell.
- **A glass display case stops someone from writing on the page.** In C++, `const vector<int>&` stops accidental edits at compile time — yet if another `&` reference (alias) points to the same vector simultaneously, modifying the non-const alias *still* changes what the `const&` view sees!
- **Photocopying a single Post-it note** (`int`) **is actually** *slower* **via glass.** For tiny built-in types (8 bytes or less), pass by value (`int x`) so the compiler keeps `x` in a fast CPU register.

### Seven small failures

> [!watch] Forgetting `&` on a mutating helper like `swap`
> In `swap-bug.cpp`, `void badSwap(int a, int b)` swapped only local copies and printed `3 8` unchanged. Use `int& a, int& b` (or built-in `std::swap`).

> [!watch] Passing `vector` or `string` by value in a query loop
> `int query(vector<int> a, int i)` copies the whole vector on every call, turning `O(n)` into `O(n^2)` TLE. Write `const vector<int>& a`.

> [!watch] Trying to pass a literal or expression to `T&`
> `rvalue-ref-bug.cpp` called `reset(4)` on `void reset(int& x)` and failed to compile. Either pass a real variable or make the parameter `const int&` / `int`.

> [!watch] Putting `&` on a parameter you did not intend to mutate
> `void f(vector<int>& v)` allows an accidental `v.push_back(...)` inside `f` to corrupt the caller's data. Add `const` whenever the function only reads `v`.

> [!watch] Forgetting `&` in `for (long long x : bal) cin >> x;`
> Without `&`, `cin >> x` writes into a disposable loop copy and leaves every element of `bal` equal to `0`! Write `for (long long& x : bal)`.

> [!watch] Forgetting aliasing when two `&` parameters match
> Calling `zeroDiff(a, a)` where the body does `a -= b; b += a;` wipes both out if `a` and `b` alias the same variable. Test `u == v` explicitly in pair/transfer functions.

> [!watch] Passing `int` by `const int&` blindly for tiny built-ins
> While valid, `const int&` can force unnecessary indirection compared to plain `int x` when aliasing exists. Pass `int`, `long long`, `double`, and `char` by value.

### Check yourself

**Two names, one caller** A function takes two int references. It adds 1 to the first, then doubles the second. Start x at 3 and pass x for both arguments. Does x finish at 6, 7 or 8?

<details class="answer">
<summary>Show the reasoning</summary>

Both names refer to x. The first statement leaves 4, so the second doubles 4 to 8. If the first parameter were passed by value, the increment would change a private copy and x would finish at 6. Draw one box per object and point each name at its box.

</details>

**1. What does** `swap-bug.cpp` **print on** `x = 3, y = 8`? **What single character fixes it?**

<details class="answer">
<summary>Notice whether `a` and `b` copy or alias `x` and `y`</summary>

It prints `3 8` (unchanged). Adding `&` to both parameters — `void goodSwap(int& a, int& b)` — makes it print `8 3`.

</details>

**2. Which parameter mode fits each function best?**
- (a) `sum(v)` reading a `vector<long long>` of size `2 * 10^5`
- (b) `addTen(x)` modifying a caller's `int`
- (c) `square(x)` computing `x * x` on a `long long`

<details class="answer">
<summary>Match size and whether the caller changes</summary>

(a) `const vector<long long>& v` (large, read-only). (b) `int& x` (must modify caller). (c) `long long x` (tiny, read-only).

</details>

**3. Why does** `reset(4)` **fail to compile for** `void reset(int& x)`, **yet** `printNum(4)` **compiles for** `void printNum(const int& x)`?

<details class="answer">
<summary>Can a function mutate the literal number `4`?</summary>

A non-const `int&` promises permission to modify a real stored variable, which literal `4` does not have. A `const int&` promises read-only access, so C++ allows binding it to a temporary `4`.

</details>

**4. You write** `vector<int> a(5); for (int x : a) cin >> x;`. **What does** `a` **hold afterwards?**

<details class="answer">
<summary>Is `x` a copy or a reference to `a[i]`?</summary>

`a` still holds `{0, 0, 0, 0, 0}`! `cin >> x` wrote into a temporary copy. Use `for (int& x : a) cin >> x;`.

</details>

**5. In** `TOUR` §3.4.1, `test(fib, fib)` **receives** `(vector<int> v, vector<int>& rv)` **and sets** `v[1] = 99; rv[2] = 66;` **on** `{1, 2, 3, 5, 8, 13, 21}`. **What are** `fib[1]` **and** `fib[2]` **afterward?**

<details class="answer">
<summary>Check which parameter copied `fib` and which aliased it</summary>

`fib[1]` is still `2` (`v` was a local copy). `fib[2]` becomes `66` (`rv` aliased `fib` directly).

</details>

**6. A function** `bool isPalin(string s)` **is called** `10^5` **times on the same** `10^5`-**character string. How do you stop it from timing out?**

<details class="answer">
<summary>Stop duplicating the string on every call</summary>

Change the parameter to `const string& s`. Each call now passes an 8-byte address in `O(1)` instead of copying `100,000` bytes.

</details>

### Change one thing

Suppose Example 1 adds a **fee** of `1` unit taken from the sender on every successful transfer (`from` loses `amt + 1`, `to` receives `amt`). What changes in `tryTransfer`?

Update the guard to `if (amt < 0 || amt + 1 > from) return false;`, subtract `from -= amt + 1;`, and add `to += amt;`. Notice `totalBalance` now drops by `1` on each accepted transfer (because the fee leaves the bank!). Always check whether `amt == LLONG_MAX` could overflow `amt + 1` — safer form: `if (amt < 0 || amt > from - 1) return false;`.
