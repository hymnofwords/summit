---
id: REF-01.011
title: "Effective Modern C++: all 42 items in one line each"
level: L4
book: EMC
pages: [1, 320]
---

Scott Meyers' book gives 42 pieces of advice for C++11 and C++14. Here is the core of each, and whether you need it in contests. ● means often, ○ sometimes, – hardly ever.

### Types that are deduced (1–6)

| Item | Core | |
|---:|---|:---:|
| 1 | In templates, reference and outer `const` are dropped for a parameter by value; arrays become pointers. | ○ |
| 2 | `auto` works by the same rules, but `auto x = {1, 2}` is an `initializer_list`. | ○ |
| 3 | `decltype(x)` gives the declared type; `decltype((x))` gives a reference. | – |
| 4 | Let the compiler show you a deduced type, for example by a deliberate error. | ○ |
| 5 | Prefer `auto`: nothing uninitialised, no hidden conversion. | ● |
| 6 | If `auto` gives a proxy, state the type: `auto b = vb[0]` for `vector<bool>` is not a `bool`. | ● |

### Modern habits (7–17)

| Item | Core | |
|---:|---|:---:|
| 7 | `()` and `{}` differ: `vector<int>(3, 7)` is 7 7 7, `vector<int>{3, 7}` is 3 7. | ● |
| 8 | `nullptr`, not `0` or `NULL`. | ● |
| 9 | `using ll = long long;` rather than `typedef`; works with templates too. | ● |
| 10 | `enum class`: names do not leak and do not become numbers by themselves. | ○ |
| 11 | Forbid functions with `= delete`. | – |
| 12 | Mark overriding functions with `override`. | – |
| 13 | Use `const_iterator` where nothing is changed (`cbegin`). | – |
| 14 | `noexcept` where nothing can be thrown; it makes `vector` growth faster. | – |
| 15 | `constexpr` where possible: tables calculated at compile time. | ○ |
| 16 | `const` functions must be safe with several threads. | – |
| 17 | Know when the compiler generates copy and move functions by itself. | ○ |

### Smart pointers (18–22)

| Item | Core | |
|---:|---|:---:|
| 18 | `unique_ptr` for exactly one owner; costs nothing extra. | ○ |
| 19 | `shared_ptr` for several owners; counts, costs more. | – |
| 20 | `weak_ptr` for looking without owning; breaks circles. | – |
| 21 | Prefer `make_unique` and `make_shared` to `new`. | ○ |
| 22 | With Pimpl, write the special functions in the source file ([[REF-15.008]]). | – |

### Moving and passing on (23–30)

| Item | Core | |
|---:|---|:---:|
| 23 | `move` and `forward` move nothing, they only convert. | ● |
| 24 | `T&&` with a deduced `T` accepts everything; otherwise only rvalues. | ○ |
| 25 | `move` for rvalue references, `forward` for forwarding ones; not on local variables in `return`. | ● |
| 26 | Do not overload functions that have forwarding references: they grab nearly everything. | – |
| 27 | Ways out: other names, `const T&`, by value, or conditions on the type. | – |
| 28 | Reference to reference collapses: only `&& &&` stays `&&`. | – |
| 29 | Moving is not always there and not always cheap: `array`, short strings. | ○ |
| 30 | Forwarding fails for `{…}`, `0` as a pointer, bit fields and overloaded names. | – |

### Lambdas (31–34)

| Item | Core | |
|---:|---|:---:|
| 31 | Avoid `[&]` and `[=]` if the lambda lives longer than its surroundings. | ○ |
| 32 | Move objects in: `[p = move(p)]`. | ○ |
| 33 | `decltype(x)` for forwarding in generic lambdas. | – |
| 34 | Lambdas rather than `bind`. | ● |

### Several threads (35–40), see [[REF-15.008]]

| Item | Core | |
|---:|---|:---:|
| 35 | Tasks (`async`) rather than threads. | – |
| 36 | State `launch::async` if it must run at the same time. | – |
| 37 | Before its end, every `thread` must be joined or detached. | – |
| 38 | The destructor of a `future` sometimes waits. | – |
| 39 | A one-time signal: `promise<void>`. | – |
| 40 | `atomic` for threads, `volatile` for special memory. | – |

### Fine points (41–42)

| Item | Core | |
|---:|---|:---:|
| 41 | Take by value if you copy anyway and moving is cheap. | ○ |
| 42 | `emplace_back` can be faster than `push_back`, but also permits unwanted conversions. | ● |

### Worked example: items 6 and 7 together

`vector<bool> seen{3, true};` does this give three times `true`? No. The braces are read as a list: two elements, `3` and `true`. And 3 would have to be converted to `bool` with a loss, so it is an error. Right: `vector<bool> seen(3, true);`.

Then `auto s = seen[0]; seen[0] = false; cout << s;` prints 0. `s` is no `bool` but a stand-in that points to the bit. With `bool s = seen[0];`, the output is 1. For `vector<int>`, `auto` would have copied. This exception has cost many people an evening.
