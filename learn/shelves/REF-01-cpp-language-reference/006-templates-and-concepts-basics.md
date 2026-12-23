---
id: REF-01.006
title: "Templates and concepts, the basics"
level: L3
book: TOUR
---

A **template** is a pattern for code. The compiler fills in the types and produces a separate version for each. Lesson: [[LNG-19.05]].

### Function templates

`template <class T> T largest(const vector<T>& v) { T best = v[0]; for (const T& x : v) if (best < x) best = x; return best; }`

- `largest(vector<int>{3, 7, 5})` gives 7: `T` is recognised from the argument.
- `max(3, 4LL)` fails: `T` would have to be both `int` and `long long`. Repair: `max<long long>(3, 4LL)`.
- Requirements are found only when used: `largest` needs `<`. If it is missing, a long error message appears.

Shorter since C++20: `auto twice(auto x) { return x + x; }`.

### Class templates

`template <class T> struct Fenwick { vector<T> t; Fenwick(int n) : t(n + 1) {} … };`, used as `Fenwick<long long> f(n);`.

Values can also be parameters: `template <int MOD> struct Mint { … };`. Then `Mint<998244353>` and `Mint<1000000007>` are two different types, and `% MOD` becomes a multiplication, as the compiler knows the number.

### Any number of arguments

`template <class... A> auto sum(A... a) { return (a + ...); }`: `sum(1, 2, 3)` is 6.

`template <class... A> void read(A&... a) { (cin >> ... >> a); }`: `read(n, m, k);`.

The expression `(a + ...)` is called a **fold**: the operator is placed between all arguments.

### Choosing at compile time

`if constexpr (is_integral_v<T>) { … } else { … }`: only the matching branch is compiled. With a normal `if`, both would have to be valid for every `T`.

### Concepts: say what is required

A **concept** is a named condition for a type.

`template <class T> concept Addable = requires(T a, T b) { { a + b } -> convertible_to<T>; };`

`template <Addable T> T total(const vector<T>& v) { T s{}; for (auto& x : v) s = s + x; return s; }`

If the type does not fit, the message says "constraint not satisfied", at the place of the call. Without a concept, the error appears deep inside the template.

Ready-made in `<concepts>`: `integral`, `floating_point`, `same_as<T>`, `convertible_to<T>`, `invocable<Args…>`, `totally_ordered`.

### Worked example: a segment tree for any operation

`template <class T, auto op, auto e> struct Seg { … t[p] = op(t[2*p], t[2*p+1]); … };`

With `int mn(int a, int b) { return min(a, b); }` and `int inf() { return INT_MAX; }`, the type is `Seg<int, mn, inf>`. The function is part of the **type**, so the compiler can insert it directly. This is exactly how `atcoder::segtree` works ([[DS-08]]).

### When not to

In a contest, an own copy with `long long` is usually written faster than a general template. Templates pay off in your **library**, where the same code is used a hundred times.

> [!watch] `v.size()` inside a template
> Types inside `T` need the word `typename`: `typename T::value_type x;`. Without it, the compiler assumes a value.

> [!watch] Splitting into header and source file
> The compiler needs the full template wherever it is used. So the whole body belongs in the header.
