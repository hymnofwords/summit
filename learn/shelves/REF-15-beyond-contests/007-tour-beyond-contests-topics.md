---
id: REF-15.007
title: "A Tour of C++ beyond contests: coroutines, modules, classes with virtual functions, and history"
level: L8
book: TOUR
---

> [!pause] Not needed for contests
> Large programs live for years and are read by many people. These features help there. In a contest file of 60 lines they mostly cost time.

Bjarne Stroustrup's tour shows the whole language. Here are the stops that the articles leave out. All examples were compiled with GCC 15.2 and `-std=c++23`.

> [!picture] A town beyond your daily way
> You know the way from home to school. The town has more quarters.
>
> | Town | Language |
> |---|---|
> | Your daily way | Vectors, sorting, maps |
> | The harbour, where many ships load at once | Threads |
> | A museum with a guide who pauses and goes on | Coroutines |
> | New town halls instead of old archives | Modules instead of headers |
> | The old town | History, and why some things look odd |

### Coroutines: functions that pause

A normal function runs to its end. A coroutine can hand out a value, sleep, and continue at the same place. `co_yield a;` hands out `a`. With `std::generator<int>` a function can describe an endless sequence:

```pseudo
generator of int fibo():
    a = 0, b = 1
    repeat for ever:
        co_yield a
        a, b = b, a + b
```

`for (int x : fibo())` with a `break` after eight values prints `0 1 1 2 3 5 8 13`. Nothing is computed in advance. The local variables `a` and `b` stay alive between the calls, stored in a small block on the heap. That is also the price: each start may need memory. Other uses: programs that wait for thousands of network connections without one thread for each (`co_await`).

### Modules instead of headers

`#include <vector>` copies tens of thousands of lines of text into your file, for each file again. Macros from one header can change the next. `import std;` loads a prepared description instead. Order does not matter, macros do not leak, and building becomes faster. A module of your own starts with `export module shapes;`, and only what is marked `export` is visible. Tools and compilers are still catching up. On contest sites you go on using `#include`. The idea is still worth knowing, because more and more library code is written this way.

### Threads, promises, tasks

`std::jthread t(f);` starts a thread and waits for it by itself at the end. `std::mutex` with `std::scoped_lock` guards shared data; the lock opens by itself at the end of the block, even after an exception. For single results it is easier to think in **tasks**: `auto r = std::async(std::launch::async, f);` and later `r.get()`. More on the traps in [[REF-15.008]]. What a race looks like stands in [[REF-15.006]].

Many library algorithms can also split their work themselves: `std::sort(std::execution::par, a.begin(), a.end())`. The word `par` is a permission, not an order. Your comparison function must then be safe when several threads call it at once. For small vectors it is slower, since starting threads costs more than the sorting saves. The span of such an algorithm limits what it can gain, as explained in [[REF-15.001]].

### Classes with virtual functions

Sometimes a list shall contain different kinds of things: squares, circles. A base class states what all can do:

- `struct Shape { virtual double area() const = 0; virtual ~Shape() = default; };`
- `struct Square : Shape { … double area() const override { return a * a; } };`

`= 0` means: no general answer, each kind must give its own. `override` makes the compiler check that the function really exists in the base. With `vector<unique_ptr<Shape>>` you go through all shapes and call `p->area()`; the right function runs each time.

**How it works.** Each object carries a hidden pointer to a table of its functions. So a square with one `double` is 16 bytes long, not 8. The call goes through the table and can hardly be inlined.

**Why the virtual destructor?** `delete` through a pointer to `Shape` must call the destructor of `Square`. Without `virtual` the behaviour is undefined.

### Values that may be missing or vary

**`std::optional<int>`** holds a number or nothing. A search returns `nullopt` if nothing was found, and nobody has to agree on "−1 means not found". `find(…).value_or(-1)` gives a replacement.

**`std::variant<int, string>`** holds exactly one of several types and knows which. `std::visit` calls the matching function. For "abc" our function for texts returned 3. It takes the room of the largest type plus a mark: 40 bytes here. Compared with virtual functions: the set of types is fixed, but no pointers are needed and values lie next to each other.

### Tools in the library

**Regular expressions.** `regex re(R"((\d{4})-(\d\d)-(\d\d))")` finds dates. In "on 2026-12-23 at" the first group is 2026, the second 12. Handy, but slow: for contest input a loop is better.

**Files.** `filesystem::path("a/b/task.cpp").extension()` is `.cpp`, `.stem()` is `task`. Listing folders, sizes, copying: all the same on every system.

**`valarray`** calculates with whole arrays: `a * b + 1` for `{1, 2, 3}` and `{10, 20, 30}` gives `{11, 41, 91}`, sum 143. Rarely used today, since loops and ranges are as good.

**`source_location::current()`** as a default argument tells a log function from which line it was called. It replaces the macro `__LINE__`. Our test printed `hello line 13 in int main()`.

### A short history, because it explains the oddities

- **1979** Stroustrup adds classes to C. Old C programs shall still compile. That is why C arrays and pointers are still there.
- **1994** the STL joins the coming standard; **1998** the first standard: templates, containers, exceptions.
- **2011** a second start: `auto`, lambdas, move, threads, `unordered_map`.
- **2014 and 2017** smaller steps: better lambdas, `optional`, structured bindings.
- **2020** four large things: concepts, ranges, coroutines, modules.
- **2023** rounds it off: `print`, `generator`, `import std`.

The guiding thought never changed: "What you do not use, you do not pay for." That is why `v[i]` does not check bounds and `v.at(i)` does.

### Example: one task, three ways

Total area of 2 × 2 squares and circles with radius 1, with `π ≈ 3` for easy checking. One of each: 7.

1. **Virtual functions:** new kinds can be added in other files without touching old code.
2. **Variant:** all kinds known, compact and fast; a new kind makes the compiler show every place that must change.
3. **Two vectors,** one for squares, one for circles: fastest and simplest, as long as the order does not matter. In a contest take this.

**1. Understanding.** Why does a class with a virtual function get larger?

<details class="answer">
<summary>Answer</summary>

Each object stores a pointer to the function table of its kind. That is 8 bytes on a 64-bit system, plus possible padding.

</details>

**2. Transfer.** Which would you use for "a JSON value is a number, a text, a list or empty"?

<details class="answer">
<summary>Answer</summary>

A variant. The kinds are fixed, and every user must handle all of them. The compiler reminds you if one is missing.

</details>

> [!watch] Building class trees in a contest
> Four classes, a base, a factory: twenty minutes gone, and the DP is not written. A `struct` with public data and two free functions is enough.
