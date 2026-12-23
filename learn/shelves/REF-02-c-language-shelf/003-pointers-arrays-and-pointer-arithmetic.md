---
id: REF-02.003
title: "Pointers, arrays and pointer arithmetic"
level: L2
book: MC
pages: [175, 194]
---

A **pointer** is a variable that contains an address. An **array** is a row of objects without gaps. The two are related, but not the same. See also [[LNG-13.01]] and [[LNG-13.02]].

### The five basic rules

1. `&x` is the address of `x`, and `*p` is the object at the address `p`.
2. `p + k` moves by `k` **elements**, not bytes. For `int*`, that is `4k` bytes.
3. `a[i]` means `*(a + i)`. That is why counting begins with 0.
4. `p − q` for two pointers into the same array gives the number of elements between them.
5. An array becomes a pointer to its first element in nearly every expression. Exceptions: `sizeof a`, `&a`.

### Worked example

`int a[5] = {10, 20, 30, 40, 50}; int* p = a + 1; int* q = &a[4];`

| Expression | Value | Why |
|---|---:|---|
| `*p` | 20 | element 1 |
| `p[2]` | 40 | `*(p + 2)`, element 3 |
| `*(p + 1) + 1` | 31 | first the element, then the addition |
| `q − p` | 3 | elements, not bytes |
| `*p++` | 20 | takes 20, afterwards `p` points to 30 |
| `sizeof a / sizeof a[0]` | 5 | only where `a` is a real array |

### What is allowed

A pointer may point into the array or **one place behind its end**. It may be compared with this end, but must not be read there. `a + 6` for five elements is already undefined, even without reading. Comparing with `<` is only allowed within the same array.

### Reading declarations

Begin at the name, first to the right, then to the left.

| Declaration | Read as |
|---|---|
| `int* p[10]` | array of 10 pointers |
| `int (*p)[10]` | pointer to an array of 10 numbers |
| `int* f(int)` | function that returns a pointer |
| `int (*f)(int)` | pointer to a function |
| `const int* p` | the number must not be changed through `p` |
| `int* const p` | the pointer must not be changed |

### Two-dimensional arrays

`int g[3][4]` is one block of 12 numbers, row by row. `g[2][1]` lies at place `2·4 + 1 = 9`. `int** p` is something different: a pointer to a row of pointers. A function for `g` needs the width: `void f(int g[][4])`.

### Function pointers

`qsort(a, n, sizeof *a, cmp)` gets a function of the form `int cmp(const void* x, const void* y)`. The usual mistake: `return *(int*)x − *(int*)y;` overflows for large numbers. Right: `return (u > v) − (u < v);`.

> [!watch] Pointers after growing
> `realloc` and `vector::push_back` can move the block. All old pointers are then invalid.
