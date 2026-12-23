---
id: LNG-19.01
title: "auto"
level: L3
hard: false
prereqs: [ADH-01]
cues: ["auto", "auto deduces the type", "auto x = 0 overflows", "auto and size_t", "unsigned subtraction wraps", "auto& versus auto", "const auto&", "auto copies the element", "vector<bool> proxy with auto", "auto in a range for loop", "decltype(auto)", "auto for iterators and lambdas", "auto total = 0LL", "auto with braces is an initializer_list", "which type did auto pick"]
---

> [!story] The jacket that was too small
> Mira sums the sizes of the files on a disk. There are three big files of 2,000,000,000 bytes each. She writes the loop the quick way:
>
> `auto total = 0; for (int s : sizes) total += s;`
>
> The program prints -1294967296. The real sum is 6,000,000,000.
>
> Nothing is wrong with the loop. The trouble is the first word. `auto` looked at the starting value, a plain `0`, saw an `int`, and made `total` an `int`. A sum of 6 billion does not fit in an `int`, so it wrapped round. If she had written `0LL`, `auto` would have seen a `long long` and the sum would have been right.
>
> `auto` does not choose a type for you. It **copies the type of what you give it**, and the type of a bare `0` is `int`.

Contest code uses `auto` everywhere: for iterators, for lambdas, for pairs, for the long names of STL types. Used well, it removes noise and prevents some mistakes. Used without thought, it hides three traps: the type of the starting value, the unsigned result of `size()`, and the copy that `auto` makes when you meant a reference. This section shows each trap with real output and gives the habits that avoid them.

### The picture: a tailor's tape measure

> [!picture] A tailor's tape measure
> You hand a tailor a piece of cloth and say "make me a jacket that fits this". The tailor measures the cloth and cuts the jacket to its size. If you hand over a small scrap, you get a small jacket. If you wanted a bigger jacket, you had to hand over bigger cloth. The tailor never asks what you plan to put inside the jacket.
>
> | At the tailor | In C++ |
> |---|---|
> | the piece of cloth | the initialiser, the value on the right of `=` |
> | the tape measure | `auto` |
> | the jacket | the type of the new variable |
> | a small scrap | `0`, an `int` |
> | a wide cloth | `0LL`, a `long long` |
> | a cloth that is a sample of someone else's coat | a reference `auto&`: you get the same coat, not a copy |
> | cutting a second jacket from the same cloth | `auto x = y;` makes a copy of `y` |

![Three pieces of cloth, 0, 0LL and v.size(). auto turns them into the types int, long long and unsigned long. A plain 0 makes a small jacket that overflows.](img/tailor.svg)

### The idea in plain words

`auto` asks the compiler to work out the type of a variable from its initialiser. The rules are short.

1. **The exact type of the value is used.** `auto a = 5;` is an `int`. `auto b = 5LL;` is a `long long`. `auto c = 2.5;` is a `double`. `auto d = 'x';` is a `char`. `auto e = v.size();` is `size_t`, an **unsigned** type.
2. **References and** `const` **are dropped, unless you ask for them.** `auto x = v[0];` copies the element, even if `v[0]` is a reference. To refer to the element, write `auto& x = v[0];`. To refer without changing, write `const auto& x = v[0];`.
3. **The initialiser is required.** `auto x;` does not compile: there is no cloth to measure.
4. **The result of an expression is what it is.** `auto g = 7 / 2;` is the `int` 3. The division happens before `auto` sees the value.

The compiler decides at compile time. There is no cost at run time: `auto` and a spelled-out type give identical machine code.

### A tiny example by hand

A program tried the three traps on tiny inputs and printed the real values.

{{code: LNG-19/auto-traps.run.md}}

Read it top to bottom.

- `a.size() - b.size()` with sizes 0 and 1 gave **18446744073709551615**, not -1. `size()` is unsigned, so "0 minus 1" wraps to the largest 64-bit number. Casting both sizes to `long long` first gives -1.
- The sum of three numbers of 2,000,000,000 overflowed an `int` total. A total started with `0LL` gave 6,000,000,000.
- `vector<bool>` is the odd one out. `auto x = flags[0]` is not a `bool`. It is a 16-byte helper object that remembers where the bit lives. After `flags[0] = true`, the `bool` copy still said 0, but the `auto` copy said 1, because it reads the vector again.

### The precise version

**The deduction table.** These lines were compiled with `static_assert`, so the compiler itself confirmed each type.

{{code: LNG-19/snippets.cpp region=auto-deduce}}

The last line is the one beginners miss: `auto g = 7 / 2` is `3`, an `int`, so `auto` cannot rescue a division that was already truncated.

`auto`, `auto&` **and** `const auto&`. In a loop over elements, the three spellings behave differently.

{{code: LNG-19/snippets.cpp region=auto-ref}}

`for (auto s : v)` copies each string. The change `s += "!"` is made on the copy and thrown away. `for (auto& s : v)` binds `s` to the element, so the change sticks. `for (const auto& s : v)` reads the element without a copy and without permission to change it. The habit: `const auto&` **for reading,** `auto&` **for changing,** `auto` **only for small types such as** `int`, `char`, `double` **and iterators.** [[LNG-19.02]] goes through this for range loops.

**The unsigned size.** Every container's `size()` returns an unsigned number. Mixing it with signed numbers causes two kinds of trouble: subtraction wraps (shown in the output above), and comparing a signed `int` with an unsigned size makes the signed one convert, so `-1 < v.size()` is false.

{{code: LNG-19/snippets.cpp region=auto-size-trap}}

The fix is to convert **before** you compute: `(long long)a.size() - (long long)b.size()`, or `int n = (int)a.size();` at the top of the function. C++20 offers `ssize(v)`, which returns a signed size.

**The starting value sets the type.** `auto total = 0;` is an `int`, and `auto total = 0LL;` is a `long long`. Always look at the initialiser when the variable will be a sum, a product or a counter.

{{code: LNG-19/snippets.cpp region=auto-sum-trap}}

A plausible result from `sumInt` can hide signed overflow. Build with `-fsanitize=undefined` to diagnose it on a failing input. A wider destination alone cannot repair an overflowing addition. Use a wide accumulator from the first step.

`vector<bool>` **and other proxies.** A `vector<bool>` stores bits, so `operator[]` returns a small object, not a `bool&`. `auto first = flags[0]` makes a copy of that object, which still refers to the vector.

{{code: LNG-19/snippets.cpp region=auto-vecbool}}

Meyers calls this the "explicitly typed initializer idiom": write the type you want, `bool first = flags[0];` or `static_cast<bool>(flags[0])`, so the proxy is read once and turned into a real value [[book:EMC:59|(pp. 42–47)]].

**Braces and** `auto`. `auto x = {1, 2, 3};` makes `x` a `std::initializer_list<int>`, not a vector. `auto n = {5};` is also an `initializer_list`. Since C++17, `auto n{5};` (no `=`) is a plain `int`. Avoid the braces form with `auto` unless you mean the list.

**Where** `auto` **shines.** For iterators: `auto it = s.lower_bound(x);` instead of `set<int>::iterator it = ...`. For lambdas: every lambda has a unique type, so the only way to store one is `auto f = [](int x) { ... };`. For structured bindings: `auto [it, fresh] = m.try_emplace(k, v);` ([[LNG-19.03]]). For function return types: `auto f(int x) { return x * 2.5; }` returns `double`. For lambda parameters: `[](const auto& a, const auto& b) { return a < b; }` is a lambda that works for any type ([[LNG-19.04]]).

### Why it works

The rules for `auto` are the rules for template argument deduction, with one exception (braces). When you write `auto x = expr;`, the compiler acts as if there were a function template `template <class T> void f(T param)` and you called `f(expr)`. The type it deduces for `T` becomes the type of `x`.

Since `param` is passed by value, the template deduction **drops** references and top-level `const`: if `expr` has type `const int&`, `T` is `int`. That is why `auto x = v[0];` copies and loses the reference. With `auto& x = expr;` the model is `template <class T> void f(T& param)`: `T` keeps any `const` that `expr` has, and `param` is a reference.

**Check on the tiny example.** `auto first = flags[0];` calls `f(flags[0])`, where `flags[0]` has the proxy type `vector<bool>::reference`. `T` is that proxy type, so `first` is a proxy: 16 bytes in the output above, against 1 byte for a `bool`. The model predicted both facts.

### What it costs

| Question | Answer |
|---|---|
| Does `auto` slow the program? | No. The type is decided at compile time and the code is the same. |
| Does it slow the compile? | Not in a way you can measure. |
| What does `auto x = v[i];` cost for a `vector<string>`? | One string copy per use. A string of 1,000 characters is a 1,000-byte copy. |
| What does `const auto& x = v[i];` cost? | Nothing: it is a pointer to the element. |
| Size of `int`, `long long`, `size_t` here | 4, 8 and 8 bytes. |

Meyers makes the case that `auto` can also be **faster** than a spelled-out type, because a wrong explicit type can force a hidden conversion: `unsigned sz = v.size();` is a narrowing on 64-bit systems, and `pair<string, int> p = *it;` over a `map` iterator copies the string, because the real type is `pair<const string, int>` [[book:EMC:54|(pp. 37–42)]].

### Example problem E1: above the mean

> **Problem.** You get n numbers. Print their sum, then how many of them are strictly above the mean.
>
> Limits: n up to 2·10^5, values between −10^9 and 10^9. The sum can be as large as 2·10^14.

**Plan.**
1. The sum needs 64 bits. Start the total with `0LL` so `auto` makes it a `long long`.
2. "Above the mean" means `x > sum / n` as real numbers. Dividing loses the fraction, so multiply instead: `x · n > sum`.
3. `x · n` can be as large as 10^9 · 2·10^5 = 2·10^14, which fits in a `long long` but not in an `int`. Make `n` a `long long` **before** the multiplication, so `int · long long` is computed in 64 bits.
4. `a.size()` is unsigned. Convert it with `static_cast<long long>` once, at the top.

{{code: LNG-19/abovemean.teach.cpp region=solve}}

Each `auto` was chosen on purpose. `auto total = 0LL` fixes the sum type. `for (auto x : a)` copies an `int`, which is cheap. `auto n = static_cast<long long>(a.size())` converts the unsigned size once. `for (const auto& x : a)` is the reading loop. The comparison `x * n > total` stays in 64 bits because `n` is a `long long`.

The program was checked against a brute-force program that works from the floor of the mean (an integer `x` exceeds the mean exactly when it exceeds the floor), on 1,000 random small inputs and 7 hand-made inputs. The random inputs used four modes: small numbers around zero, numbers over the whole range, numbers near 10^9, and numbers near −10^9. The hand-made inputs cover one number, an exact mean, four equal maximum values, four equal minimum values, a mean between two integers, a negative fractional mean, and the two extremes together.

**Cost.** One pass for the sum and one for the count: O(n).

**Contest version.** Reads straight into `long long` values, so no cast is needed, and counts with `count_if`.

{{code: LNG-19/abovemean.contest.cpp region=snippet}}

The same tests passed. Making the vector `long long` costs 8 bytes per number instead of 4, about 1.6 MB here, which is no problem.

### Where the picture breaks

- **A tailor sees the cloth and the size of the person.** `auto` sees only the initialiser, not how you will use the variable. It cannot know that a sum will be large.
- **A tailor can make a second jacket from the same cloth.** `auto x = y;` copies `y`. A reference is the way to reuse the original.
- **The cloth is always made of one material.** A `vector<bool>` element is a window onto a bit, and `auto` copies the window.
- **A tailor measures once, in the shop.** `auto` is decided at compile time. It does not adapt to the input.

### Mistakes and misconceptions

> [!watch] A sum that starts as plain 0
> `auto total = 0;` is an `int`. A sum past 2,147,483,647 overflows. Use `0LL`, or write `long long total = 0;`. Smallest case: two numbers of 2,000,000,000.

> [!watch] Subtracting two sizes
> `a.size() - b.size()` wraps to 18,446,744,073,709,551,615 when `b` is longer. Convert to `long long` first, or compare before you subtract.

> [!watch] Comparing a signed number with size()
> On this platform, comparing `-1` with `v.size()` converts the negative operand to a large unsigned value. Subtracting 1 from an empty vector’s size also wraps before assignment to `int`. To scan backwards, use `for (size_t i = v.size(); i > 0; --i)` and read `v[i - 1]`. An empty vector skips the loop, and a one-element vector visits index 0 once.

> [!watch] Expecting auto to copy a reference
> `auto x = v[0];` copies the element. A change to `x` does not change `v`. Write `auto& x = v[0];` if you want the element itself.

> [!watch] Copying a big element in a loop
> `for (auto s : strings)` copies every string. Use `const auto&` when you only read.

> [!watch] Using `auto` with `vector<bool>`
> `auto b = flags[i];` does not store true or false, but a small helper that points into the vector. If `flags[i]` changes later, `b` changes as well, and after a `push_back` it may point nowhere. Write `bool b = flags[i];`.

> [!watch] Braces after auto
> `auto v = {1, 2, 3};` is an `initializer_list<int>`. If you wanted a vector, write `vector<int> v = {1, 2, 3};`.

### Check yourself

**1. Predict the output.**
`vector<int> a(2), b(5); auto d = a.size() - b.size(); cout << (d > 1000000);` What is printed?

<details class="answer">
<summary>Show answer</summary>

1. `a.size() - b.size()` is 2 − 5 in unsigned 64-bit arithmetic, which wraps to 18,446,744,073,709,551,613. That is larger than 1,000,000.

</details>

**2. Find the bug.**
A student writes `auto sum = 0; for (int x : v) sum += x;` and gets a negative total for input 2000000000, 2000000000. What is the smallest change that fixes it?

<details class="answer">
<summary>Show answer</summary>

Change `0` to `0LL`. Then `auto` deduces `long long` and the sum is 4,000,000,000. Writing `long long sum = 0;` is equally good.

</details>

**3. True or false, with a reason.**
`auto x = v[0];` makes `x` refer to the first element of `v`.

<details class="answer">
<summary>Show answer</summary>

False. `auto` drops the reference, so `x` is a copy. To refer to the element, write `auto& x = v[0];`.

</details>

**4. Which type?**
Give the type of each: `auto a = 3 / 2;`, `auto b = 3 / 2.0;`, `auto c = 'a' + 1;`, `auto d = 10000000000;`.

<details class="answer">
<summary>Show answer</summary>

`int` (the value 1), `double` (1.5), `int` (98, since `char + int` is `int`), and `long` or `long long` (the literal 10000000000 does not fit in an `int`, so the compiler picks a wider type). On Windows `long` has 32 bits, so the literal is a `long long`.

</details>

**5. Choose the loop header.**
You loop over a `vector<vector<int>> g` and only read the numbers. Which header is best for the outer loop?

<details class="answer">
<summary>Show answer</summary>

`for (const auto& row : g)`. A plain `auto row` would copy every inner vector, which is slow. `auto&` would work too, but `const` documents that the loop only reads.

</details>

**6. Spot the cost.**
`for (auto kv : m)` over a `map<string, int>` with 10^5 entries: what is copied in each step?

<details class="answer">
<summary>Show answer</summary>

The whole `pair<const string, int>`, which includes a copy of the key string. Use `for (const auto& kv : m)`, or `for (const auto& [name, count] : m)`.

</details>

### Variants and extensions

- `decltype(auto)`. Deduces the type exactly as `decltype` would, keeping references. It is used for return types that must forward a reference, and is rare in contest code.
- `auto` **in function parameters (C++20).** `void f(auto x)` is a shorthand for a template function. It makes `f` work for any type, with the checks of [[LNG-19.05]].
- `ssize`. `ssize(v)` returns a signed size, so `for (int i = 0; i < ssize(v); ++i)` has no unsigned trap.
- `auto` **return type.** `auto f() { ... }` lets the compiler work out the return type from the `return` statements. All returns must agree.
- `using` **and** `typedef`. For a type that you use again and again, `using ll = long long;` gives a short name without losing the type.

### What to practise next

- **Drill 1:** write `auto x = ...;` for six different initialisers (`5`, `5u`, `5LL`, `5.0f`, `'a'`, `"hi"`) and predict each type before you check with `static_assert`.
- **Drill 2:** take an old solution and replace each `vector<int>::iterator` with `auto`. Check that the program still passes.
- **Drill 3:** write the three loops of `autoRef` on a `vector<string>` of three words and print the vector after each loop.

### Quick recap

- `auto` copies the type of the initialiser. It never looks at how you will use the variable.
- A sum starts as the type of its start value: use `0LL`, not `0`.
- `size()` is unsigned. Convert to `long long` before subtracting or comparing with a negative number.
- `auto` drops references and `const`. Use `auto&` to refer, `const auto&` to read without copying.
- `vector<bool>` hands out proxies: spell the type, `bool b = flags[i];`.
- `auto` costs nothing at run time, and it is the only way to name a lambda.
