---
id: REF-01.005
title: "Lambdas and captures"
level: L3
book: EMC
pages: [233, 258]
---

A **lambda** is a function without a name, written where it is needed. Lessons: [[LNG-15.03]] and [[LNG-19.04]].

`[captures](parameters) -> result { body }`

The result type can usually be left out, and so can empty parentheses.

### What the brackets mean

| Written | Meaning |
|---|---|
| `[]` | nothing from outside, except global variables |
| `[=]` | everything used, as a **copy** at the moment of creation |
| `[&]` | everything used, as a **reference** |
| `[x, &y]` | `x` as a copy, `y` as a reference |
| `[&, x]` | everything as a reference, but `x` as a copy |
| `[n = v.size()]` | a new variable, calculated at creation |
| `[p = move(p)]` | moved in |
| `[this]` | the members of the present object |

A copy cannot be changed inside the lambda, unless you write `mutable`.

### Worked example: when is a value fixed?

`int k = 2; auto c = [k](int x) { return x * k; }; auto r = [&k](int x) { return x * k; }; k = 10;`

`c(3)` is 6: it carries its own copy, made when `k` was 2. `r(3)` is 30: it looks at `k` when it is called.

With `auto f = [k]() mutable { return k++; };` two calls give 10 and 11, and outside, `k` is still 10. The changing copy lives inside `f`.

### What the compiler makes of it

A lambda becomes a small class with an `operator()`. The captures are its members. So each lambda has its **own type**, and two that look the same have different types. That is why one writes `auto`. The advantage: the compiler knows exactly which function is called, and can insert it directly. `sort` with a lambda is for this reason usually faster than with a function pointer.

`std::function<int(int)>` can hold any lambda with matching types. But each call goes through a pointer, and large captures need memory. Use it only if the type really must be fixed, for example in a `vector` of functions.

### Recursion

A lambda has no name inside itself. Three ways:

1. `function<void(int)> dfs = [&](int u) { … dfs(v); … };` short, but slower.
2. `auto dfs = [&](auto&& self, int u) -> void { … self(self, v); … }; dfs(dfs, 0);` fast.
3. C++23: `auto dfs = [&](this auto&& self, int u) -> void { … self(v); };`

### As a comparator

- `sort(v.begin(), v.end(), [&](int a, int b) { return key[a] < key[b]; });`
- `priority_queue<int, vector<int>, decltype(cmp)> q(cmp);` with `auto cmp = [&](int a, int b) { … };`
- `set<int, decltype(cmp)> s(cmp);`

> [!watch] A reference to something that is gone
> `function<int()> make() { int x = 5; return [&] { return x; }; }` returns a lambda whose `x` no longer exists. If a lambda lives longer than the variables around it, capture copies.

> [!watch] `[=]` and the object
> Inside a member function, `[=]` copies the **pointer** `this`, not the members. If the object disappears, the lambda points to nothing. Name what you need: `[n = n]`.
