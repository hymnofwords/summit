---
id: REF-01.007
title: "Moving, copying and value categories"
level: L3
book: EMC
pages: [164, 195]
---

Copying a vector of a million numbers copies a million numbers. **Moving** it only hands over the pointer. Lesson: [[LNG-19.07]].

### Three questions about an expression

| Expression | Has a name or address? | Can be emptied? | Called |
|---|:---:|:---:|---|
| `v` | yes | no | lvalue |
| `move(v)` | yes | yes | xvalue |
| `f()`, `v + w`, `42` | no | yes | prvalue |

"Can be emptied" means: nobody will miss the content. The last two together are called **rvalues**. A parameter `T&&` accepts only them, `const T&` accepts everything, and `T&` only lvalues without `const`.

**`move` moves nothing.** It is only a cast: "treat this as an rvalue". The real move is done by the constructor or the assignment that receives it.

### Worked example: counting

Take a vector `v` with 10^6 numbers of type `int`, about 4 MB.

| Code | What is copied |
|---|---|
| `auto w = v;` | 4 MB |
| `auto w = move(v);` | three pointers, 24 bytes; `v` is empty afterwards |
| `vector<int> f() { vector<int> r(1'000'000); return r; }` and `auto w = f();` | nothing: `r` is built directly in `w` |
| `q.push(v);` | 4 MB |
| `q.push(move(v));` | 24 bytes |
| `swap(v, w);` | three moves, 72 bytes |

The third line is why one may return vectors without fear. Do **not** write `return move(r);`: this prevents the direct construction.

### Where it matters in contests

- **Rows of a DP:** `prev = move(cur);` or `swap(prev, cur);` in place of `prev = cur;`.
- **Small to large:** `swap(a, b)` before inserting the smaller one ([[TR-06]]).
- **Large states in a queue:** `auto s = move(q.front()); q.pop();`. For a `priority_queue`, `top()` is `const`, so a copy is made.
- **Passing on:** `void add(vector<int> x) { all.push_back(move(x)); }`: the caller decides whether to copy or to move.

### After moving

The object still exists and is valid, but its content is not specified. You may assign something new to it or destroy it. For `vector` the content is empty in practice.

### Own classes

If your class manages nothing itself (no `new`, no open file), write none of the five special functions: copy and move constructor, copy and move assignment, destructor. The compiler makes the right ones. This is the **rule of zero**. If you need one of them, you usually need all five.

A move constructor should be marked `noexcept`. Otherwise `vector` copies its elements when it grows, for safety's sake.

### Reference to reference

In a template, `T&&` for a deduced `T` accepts **both** kinds. It is called a **forwarding reference**. `forward<T>(x)` passes `x` on as it came. The rule behind it: `& &`, `& &&` and `&& &` become `&`, and only `&& &&` stays `&&`.

> [!watch] Used after moving
> `auto w = move(v); cout << v[0];` reads from an empty vector.

> [!watch] `const` prevents moving
> `const vector<int> v; auto w = move(v);` copies, without any message. What is `const` cannot be emptied.
