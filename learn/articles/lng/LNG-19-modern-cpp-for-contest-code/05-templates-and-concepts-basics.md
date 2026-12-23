---
id: LNG-19.05
title: "Templates and concepts basics"
level: L3
hard: false
prereqs: [LNG-19.04]
cues: ["template", "function template", "class template", "template <class T>", "template argument deduction", "concept", "requires clause", "integral auto", "variadic template", "fold expression", "if constexpr", "static_assert on a type", "compile error is 200 lines long", "generic code for int and long long", "bisection template for any integer type"]
---

> [!story] Two copies of the same function
> Leila has a function that finds the largest number in a `vector<int>`. A week later she needs the same thing for a `vector<long long>`, then for a `vector<string>`, then for `vector<double>`. She copies the function four times and changes one word in each copy. Then she finds a bug in the loop, fixes it in one copy, and forgets the other three.
>
> A template is the cure. She writes the function **once**, with a blank where the type goes, and the compiler fills the blank each time she uses it. One loop, one bug fix, four types.

Templates are the way C++ writes code that does not care about a type. The standard library is built from them: `vector<int>`, `sort`, `lower_bound`. For contest code you need three things: to **read** a template error without panic, to **write** a short generic function when the same code is needed for `int` and `long long`, and to **constrain** it with a concept so a wrong type gives a clear message. This section covers those three, and the few advanced forms (variadic templates, `if constexpr`) that appear in real contest libraries.

### The picture: a form letter with blanks

> [!picture] A form letter with blanks
> A form letter reads "Dear ____, your order of ____ has shipped." The sender never writes the letter by hand. For each customer, a clerk fills in the blanks and prints a finished letter. Every customer gets a separate printed letter, but all letters came from one form. If a customer's name is "42 apples" the clerk may notice the blank was meant for a name, and refuse. That refusal is a **concept**: the form says what kind of thing may go in each blank.
>
> | At the office | In C++ |
> |---|---|
> | the form letter | a template: `template <class T> ...` |
> | a blank | a template parameter `T` |
> | filling the blanks | instantiation: `largest<int>`, `largest<string>` |
> | a printed letter | the function the compiler writes for those types |
> | the clerk guessing the blank from the order form | argument deduction: `largest(v)` finds `T` from `v` |
> | the rule on the form "name must be text" | a concept: `template <Number T>` |
> | one form letter, many printed copies | the program contains a separate copy of the code for each type used |

![A form letter template with a blank T. Filling the blank with int, double and string gives three finished copies. A concept refuses the type vector.](img/formletter.svg)

### The idea in plain words

A template is code with type parameters. You write

`template <class T> T largest(const vector<T>& v) { ... }`

and the name `T` stands for a type to be decided at each use. When you call `largest(vec)` with a `vector<int>`, the compiler **deduces** that `T` is `int`, writes a copy of the function with `int` in place of `T`, and compiles that copy. A call with a `vector<string>` makes a second copy.

Three kinds of template matter here.

1. **Function templates** such as `largest`, `swap`, `max`.
2. **Class templates** such as `vector<T>`, `pair<A, B>`, or your own `Fenwick<T>`.
3. **Variable and alias templates**, for example `template <class T> using Grid = vector<vector<T>>;`.

A **concept** is a named test on a type, checked at compile time. A template may say "only types that satisfy this": `template <integral T>` accepts `int` and `long long` and refuses `double` or `string` with a short message.

### A tiny example by hand

The trace below shows `largest` and `addMixed` called with different arguments, and the type that the compiler deduced.

{{trace: LNG-19/templates.trace.md}}

`largest` was instantiated three times, once for each element type. For `addMixed(1, 2.5)` the two parameters have different types (`int`, `double`), and the return type `auto` is whatever `a + b` produces: `double`. `addMixed(1, 2LL)` returns a `long long`, because the wider type wins. `addMixed('a', 1)` returns 98: a `char` plus an `int` is an `int`.

### The precise version

**A function template.**

{{code: LNG-19/snippets.cpp region=tpl-function}}

`largest` needs `<` on `T`, nothing more. `addMixed` has two type parameters and uses `auto` for the return type, which the compiler works out from `a + b`.

**A class template.**

{{code: LNG-19/snippets.cpp region=tpl-struct}}

`Accumulator<ll>` keeps a `long long` total and `Accumulator<int>` keeps an `int`. The initialiser `T total{};` starts the total at zero for any numeric type. The sum of `2000000000` twice is `4000000000` in the first, and overflows in the second.

**Concepts.** A concept is a compile-time yes/no question about a type. The standard library has many, in `<concepts>`: `integral`, `floating_point`, `totally_ordered`, `invocable`, `same_as`, `copyable`. You can combine them or write your own.

{{code: LNG-19/snippets.cpp region=tpl-concept}}

`Number` is a concept made of two standard ones with `||`. `squared` accepts only numbers: `squared(7)` and `squared(1.5)` work, `squared(string("x"))` is refused with a message that says the constraint `Number<std::string>` was not satisfied. The `requires` clause on `clampTo` says "the type must be totally ordered", so `<` must exist and behave. Without these lines, a wrong call still fails, but with a message that points deep inside the function body.

**Explicit arguments.** When no argument shows the type, name it in angle brackets, and use `if constexpr` to choose code per type at compile time.

{{code: LNG-19/snippets.cpp region=tpl-explicit}}

`parseAs<int>("42")` calls `stoll`, and `parseAs<double>("2.5")` calls `stold`. `if constexpr` throws away the branch that does not apply, so the `stold` line is never compiled for `int`.

**Several arguments in a row.** A variadic template takes any number of arguments, and a fold expression combines them.

{{code: LNG-19/snippets.cpp region=tpl-variadic}}

`sumAll(1, 2, 3)` is `1 + 2 + 3` = 6. `countArgs` returns how many arguments were passed, via `sizeof...`.

**Abbreviated templates.** In C++20 `auto` in a parameter list makes a function a template, and a concept can stand in front: `void f(integral auto x)` is the short form of `template <integral T> void f(T x)`.

**Reading an error.** A template error prints the whole chain of instantiations, which can be hundreds of lines. Read it like this: find the **first** line with the word "error", then the line that mentions **your file** and the template arguments (`[with T = std::string]`). The rest is context. With a concept, the first error is usually the one you need: "constraints not satisfied".

### Why it works

The compiler handles a template in two steps.

1. **When it reads the template**, it checks the parts that do not depend on `T`: syntax, names, and so on.
2. **When you use it with a type**, it substitutes that type for `T` everywhere, and compiles the result as an ordinary function. This is **instantiation**. If the result does not compile (no `<` for the type, say), you get an error at that point.

Because each type gets its own compiled copy, a template has **no run-time cost**: `largest<int>` is as fast as a hand-written `int` function. The price is paid at compile time, and in the size of the program.

A concept changes only step 2. Before instantiating, the compiler asks the concept's question. If the answer is no, it stops at once and reports which requirement failed. A concept never changes what the code does.

**Check on the tiny example.** The calls to `largest` with three element types led to three separate copies. The compiler deduced `T = int` from `vector<int>{3, 9, 2}`, so in that copy `T best = v[0];` really is `int best = v[0];`.

### What it costs

| Question | Answer |
|---|---|
| Run-time cost of a template function | none beyond the code itself |
| Compile time | grows with the number of different instantiations |
| Program size | one copy of the code for each type used |
| Cost of a concept | none at run time; a small compile-time check |
| `std::function` against a template parameter for a callable | the template is inlined; `std::function` is an indirect call |

Heavy template libraries slow the compiler. On a judge with a short compile limit, a header-only template library of a few hundred lines is fine, but one with deep recursion can time out in the compile stage.

### Example problem E1: integer square and cube roots

> **Problem.** You are given q numbers x, each between 0 and 10^18. For each, print the integer square root and the integer cube root of x, that is, the largest r with r² ≤ x and the largest c with c³ ≤ x, on one line.
>
> Limits: q up to 10^5.

**Plan.**
1. Both answers are the largest value that passes a yes/no test that is true for small numbers and false for large ones. That is the shape for binary search ("bisection").
2. Write the bisection once. For `lastTrue(lo, hi, ok)`, use a true prefix followed by a possibly empty false suffix on `[lo, hi]`. Require `ok(lo)` to be true and `hi - lo + 1` to fit the arithmetic type. The result is the largest value in the true prefix.
3. Constrain the types with concepts: the numbers must be `integral`, and the test must be `invocable` with that type.
4. For square roots, test `m == 0 || m <= x / m`. Zero qualifies for every non-negative input, and the short circuit prevents division by zero. For positive `m`, the division tests `m² <= x` without multiplying. For cube roots, `m <= 10^6` keeps `m * m * m` at most `10^18`, which fits in `long long`.

{{code: LNG-19/roots.teach.cpp region=solve}}

The template line `template <integral T, invocable<T> Pred>` is the whole contract: `T` is an integer type, and `Pred` can be called with a `T`. Calls such as `lastTrue<ll>(0, 1000000000, ...)` fix `T` as `long long`, so the numeric arguments are converted to it. In the loop, `mid = lo + (hi - lo + 1) / 2` rounds **up**: if it rounded down, `lo = mid` could leave `lo` unchanged and the loop would never end.

The program was checked against a brute-force program that estimates with `sqrtl` and `cbrtl` and then corrects the estimate exactly with 128-bit products, on 1,000 random small inputs and 5 hand-made inputs. The random inputs mix small numbers, perfect squares and cubes minus 0 or 1, and numbers at the top of the range. The hand-made inputs cover 0, 1, 7, 8, 9, and the values 10^18, 10^18 − 1 and 10^18 − 2.

**Cost.** About 30 steps for the square root and 20 for the cube root per query: 5·10^6 steps in all.

**Contest version.** The same bisection with the power computed in `__int128`, so there is no overflow worry for any exponent.

{{code: LNG-19/roots.contest.cpp region=snippet}}

It passed the same tests. A contest solution seldom needs the concept lines: they are for catching your own mistakes while you write.

### Where the picture breaks

- **A clerk fills in each letter once.** The compiler writes a copy of the template **for every different type you use**. A program that uses a template with twenty types contains twenty copies.
- **A form letter can be read before it is filled.** A template with an error that depends on `T` may compile happily until the day someone uses it with a type that triggers it.
- **A blank on a form is always text.** A template parameter can be a **number** too: `template <int N> struct Buffer { int a[N]; };`. The picture covers only types.
- **The clerk sees all the letters at once.** The compiler needs to see a template's full definition at the place of use, so templates live in headers, or in the same file above the code that uses them.

### Mistakes and misconceptions

> [!watch] A template that needs an operator the type lacks
> `largest` needs `<`. Calling it with a struct that has no `operator<` fails inside the template, with a long error. Add the operator, or put a `requires totally_ordered<T>` on the template for a short message.

> [!watch] Mixing types in deduction
> `max(1, 2.5)` does not compile: the two arguments deduce `T` as `int` and as `double`, which disagree. Write `max<double>(1, 2.5)` or `max(1.0, 2.5)`.

> [!watch] Rounding down in a bisection
> When `lo = 5` and `hi = 6`, a lower midpoint gives 5. Updating `lo = mid` leaves the interval unchanged. Use the upper midpoint for this loop. The template uses `lo + (hi - lo + 1) / 2` on small enough bounds. For a wider integer range, C++20’s `std::midpoint(hi, lo)` rounds towards `hi` without overflowing.

> [!watch] Overflow in the test
> `m * m <= x` overflows `long long` if `m` can reach 4·10^9. Use `m <= x / m`, or a wider type.

> [!watch] Forgetting that auto parameters make a template
> A lambda or function with an `auto` parameter is a template. It is compiled once per type of argument, and an error inside it is reported at the call, not at the definition.

> [!watch] Hiding a template in another source file
> The header contains only `template<class T> T best(T, T);`, the body stands in a second `.cpp`. The linker reports "undefined reference". The compiler must see the body where it is used. In a contest, put everything above `main`.

> [!watch] Expecting the concept to change behaviour
> A concept only accepts or refuses a type. It does not convert anything. `squared(true)` is accepted by `Number`, because `bool` is an integral type.

### Check yourself

**1. Predict the output.**
`template <class T> T twice(T x) { return x + x; }` What do `twice(3)`, `twice(2.5)` and `twice(string("ab"))` return?

<details class="answer">
<summary>Show answer</summary>

6, 5.0 and `"abab"`. The compiler makes three copies of `twice`, one each for `int`, `double` and `string`.

</details>

**2. Find the bug.**
`template <class T> T larger(T a, T b) { return a < b ? b : a; }` is called as `larger(3, 4.5)`. What happens, and what are two fixes?

<details class="answer">
<summary>Show answer</summary>

It does not compile: `T` is deduced as `int` from the first argument and `double` from the second. Fixes: `larger<double>(3, 4.5)`, or change the template to `template <class T, class U> auto larger(T a, U b)`.

</details>

**3. Why does this loop forever?**
`while (lo < hi) { ll mid = (lo + hi) / 2; if (ok(mid)) lo = mid; else hi = mid - 1; }`

<details class="answer">
<summary>Show answer</summary>

With `lo = 5` and `hi = 6`, `mid` is 5. If `ok(5)` is true, `lo = 5` again, and the loop never moves. For "largest true" round up: `mid = lo + (hi - lo + 1) / 2`.

</details>

**4. Choose the constraint.**
You write a function that must accept `int`, `long long` and `unsigned` but not `double`. Which concept goes in front?

<details class="answer">
<summary>Show answer</summary>

`std::integral`: `template <integral T> T f(T x)`, or `T f(integral auto x)` in the short form.

</details>

**5. Cost.**
A template function is called with 10 different types. What does that do to the compiled program, and to the speed of the code at run time?

<details class="answer">
<summary>Show answer</summary>

The program gets 10 compiled copies of the function. The speed of each copy is the same as a hand-written version for that type. The extra price is compile time and program size.

</details>

**6. Read the error.**
A compile error begins with `error: no match for 'operator<' (operand types are 'Point' and 'Point')` and then 40 more lines. Which line do you fix first?

<details class="answer">
<summary>Show answer</summary>

The first one. It says that `Point` has no `<`, so the template (here, probably `sort` or `largest`) cannot compare two points. Add `operator<` to `Point`, or pass a comparator. The remaining lines show the chain of instantiations.

</details>

### Variants and extensions

- **Number parameters.** `template <int N>` takes a constant, as in `array<int, N>` and `bitset<N>`.
- **Alias templates.** `template <class T> using Grid = vector<vector<T>>;` gives `Grid<int>`.
- **A class template for a data structure.** A Fenwick tree for any numeric type is `template <class T> struct Fenwick { ... };`. The segment trees of [[DS-08]] are often written this way.
- **Concepts of your own.** `template <class F> concept Pred = predicate<F, int>;` names a requirement once and reuses it.
- **Fold expressions.** `(args + ...)`, `(args && ...)` and `(cout << ... << args)` apply an operator to a pack.

For the reading behind this section, see Stroustrup's chapter on templates in A Tour of C++ (ch. 7) and the discussion of concepts in ch. 8.

### What to practise next

- **Drill 1:** write `template <class T> T mx(T a, T b)` and call it with `int`, `long long` and `string`. Then call it with `int` and `long long` together and read the error.
- **Drill 2:** add `requires totally_ordered<T>` to `largest` and call it with a struct that has no `<`. Compare the error with the one without the constraint.
- **Drill 3:** write `firstTrue` (the smallest value for which the test holds) as a template, and use it to find the smallest `m` with `m * m >= x`.

### Quick recap

- A template is code with blanks for types. The compiler writes a separate copy for each type used.
- Deduction fills `T` from the arguments. If two arguments disagree, name the type: `f<double>(...)`.
- A concept names a requirement: `template <integral T>`. It only accepts or refuses.
- `if constexpr` picks code by type at compile time. A fold expression adds up a pack.
- Templates have no run-time cost. The cost is compile time and program size.
- In a bisection, round the middle **up** when the update is `lo = mid`.
