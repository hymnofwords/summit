---
id: REF-02.001
title: "The memory model of C: objects and bytes"
level: L2
book: MC
pages: [56, 88]
---

In C, everything is made of **bytes**, and a type is the reading instruction for them. Whoever knows this understands pointers, casts and many crashes. For C++ readers: nearly everything here holds there too.

### Objects

An **object** is a piece of memory with an address, a size and a type. `sizeof(x)` gives its size in bytes. The bytes can be looked at: `unsigned char* p = (unsigned char*)&x;`. This reading through `unsigned char` is always allowed.

### Worked example: the number 1000

`1000 = 3·256 + 232`, in hexadecimal `0x000003E8`. An `int` has four bytes. On usual computers (x86, ARM), the **lowest** byte comes first (little-endian):

| Address | `p[0]` | `p[1]` | `p[2]` | `p[3]` |
|---|:---:|:---:|:---:|:---:|
| content | `E8` | `03` | `00` | `00` |

In network formats it is the other way round (big-endian). Whoever writes numbers byte by byte into a file must fix the order.

### Alignment and gaps

An `int` usually lies at an address divisible by 4, a `double` and a pointer at one divisible by 8. For this, the compiler inserts gaps into structures:

| `struct A { char c; double d; int i; };` | `struct B { double d; int i; char c; };` |
|---|---|
| 1 + 7 empty + 8 + 4 + 4 empty = **24** | 8 + 4 + 1 + 3 empty = **16** |

The rule: put large members first. For 10^6 elements, that saves 8 MB.

Two structures must not be compared with `memcmp`: the gaps contain anything.

### Effective type and aliasing

An object may only be read through its own type (or the signed or unsigned version of it, or a character type). `float f = 1.0f; int i = *(int*)&f;` is **undefined**. The compiler assumes that an `int*` and a `float*` never point to the same place, and rearranges the accesses.

Right: `memcpy(&i, &f, sizeof i);`. The compiler turns this into a single instruction. The result is `0x3F800000`. In C++20: `bit_cast<int>(f)`.

### Unions

In a `union`, all members lie at the same address, and the size is that of the largest one. In C one may write one member and read another: the bytes are reinterpreted. In **C++** this is undefined: there, only the member written last may be read. Use `bit_cast` or `variant`.

### Values that are no values

Uninitialised local variables contain whatever was there before. Reading them is an error, even if one "only looks". Global and `static` variables begin with 0.

> [!watch] `sizeof` of a parameter
> `void f(int a[100]) { sizeof a; }` gives 8 and not 400. An array as a parameter is a pointer.
