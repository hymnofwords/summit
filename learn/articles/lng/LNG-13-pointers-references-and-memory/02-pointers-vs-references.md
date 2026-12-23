---
id: LNG-13.02
title: "Pointers vs references"
level: L1
hard: false
prereqs: [LNG-13.01, LNG-09.02]
cues: ["pointers vs references", "int*", "dereference", "*p", "nullptr", "->", "swap with pointers", "pass by pointer", "pointer arithmetic", "const int*", "null pointer"]
---

### Two ways to reach someone else's variable

A function gets copies of its arguments unless you say otherwise. Sometimes a copy is wrong. A swap must change the caller's two variables. A search should hand back the real element, so that you can change it. In both cases the function must reach an object that it does not own.

C++ has two tools for that. A **reference** is a second name for an existing object. You met it in [[LNG-09.02]]. A **pointer** is a variable that stores an address. They look similar, they often compile to the same machine code, and they are easy to mix up.

In contest code you will write references nearly every day and pointers rarely. You still need to read pointers. They appear in older solutions, in tree code, in error messages, and behind iterators such as `a.begin()`. This section shows what each one does and how to choose.

> [!picture]
> **Everyday picture: a card with a house address, and a nickname for the house.** You can write a house's address on a card. The card is a thing of its own. You can copy it, cross the address out and write another one, or leave it blank. A nickname is different. If the family calls their house "the Nest", the nickname is no separate object. Painting the Nest means painting the house.
>
> | Card and nickname | In C++ |
> |---|---|
> | The house | An object, for example `int x` |
> | A card with its address | A pointer: `int* p = &x;` |
> | Going to the address on the card | Dereferencing: `*p` |
> | Writing a different address on the card | `p = &y;` |
> | A blank card | `nullptr` |
> | Copying the card | `int* q = p;`: two cards, still one house |
> | The nickname "the Nest" | A reference: `int& r = x;` |
> | Painting the Nest blue | `r = 7;` changes `x` |

![Left: pointer p is a box holding the address of x and can be moved to y. Right: reference r is a second label on the box of x](img/pointer-reference.svg)

### The idea in plain words

With a pointer there are two objects: the card and the house. So there are two things you can change. `p = ...` changes the card. `*p = ...` changes the house.

With a reference there is only one object. Whatever you do to `r`, you do to the house. There is no card that you could rewrite.

Everything else in this section follows from that difference.

### The three symbols

The same characters do several jobs, so here they are side by side.

| You write | Where | Meaning |
|---|---|---|
| `int* p` | in a declaration | `p` is a pointer to an `int` |
| `int& r = x` | in a declaration | `r` is a reference to `x` |
| `&x` | in an expression | the address of `x` |
| `*p` | in an expression | the object that `p` points to |
| `p->y` | in an expression | member `y` of the struct that `p` points to |

`&` and `*` undo each other: following the address of `x` brings you back to `x`. Reading a pointer declaration aloud helps: "`p` is a pointer to int".

### A tiny example by hand

Follow five lines on paper.

| Line | `x` | `y` | `p` holds | `*p` |
|---|---:|---:|---|---:|
| `int x = 10, y = 20;` | `10` | `20` | — | — |
| `int* p = &x;` | `10` | `20` | address of `x` | `10` |
| `*p = 11;` | `11` | `20` | address of `x` | `11` |
| `p = &y;` | `11` | `20` | address of `y` | `20` |
| `*p += 5;` | `11` | `25` | address of `y` | `25` |

Line 3 changes the house. Line 4 changes the card, and neither `x` nor `y` notices. Line 5 changes a house again, but a different one.

### Example 1: the line that looks the same and is not

Here is the difference in one program. The pointer and the reference both start at `x`. Then each is "assigned" `y`.

{{code: LNG-13/value-or-ref.cpp}}

{{code: LNG-13/value-or-ref.run.md}}

After `p = &y`, the variable `x` still holds `10`. Only the card changed. After `r = y`, the variable `x` holds `20`. The reference did not move to `y`. It copied the value of `y` into the object it has always named. Its address still equals the address of `x`.

A reference is tied to its object once, at its declaration, and stays there for life. That is also why `int& r;` without an object does not compile.

### Example 2: swapping, both ways

Here is the same swap written with each tool.

{{code: LNG-13/snippets.cpp region=swap-pointers}}

{{code: LNG-13/snippets.cpp region=swap-references}}

The bodies do the same work. The calls differ: `swapByPointer(&a, &b)` against `swapByReference(a, b)`. The pointer version needs a star at every use and an ampersand at every call. Swap `p` and `q` themselves, without the stars, and you swap two cards inside the function, which changes nothing outside.

The reference version reads like ordinary code. For parameters that must always exist, prefer it. In real programs, call `std::swap`.

A slightly bigger version moves three values in a circle. The order of the assignments matters, because each one overwrites something.

{{code: LNG-13/snippets.cpp region=rotate-three}}

Save the value that will be overwritten first, which is `c`. Then each value has moved to safety before its old place is reused. With `1, 2, 3` in `a, b, c`, the result is `3, 1, 2`.

### When a pointer says something a reference cannot

A reference must name an object. A pointer may be blank. The blank value is written `nullptr`, and it is a good way to say "there is none".

{{code: LNG-13/snippets.cpp region=find-pointer}}

The loop variable is `int& v`. That matters. With `int v` the function would return the address of a copy that dies at the end of the loop step. With the reference, `&v` is the address of the real element in the caller's vector.

A typical call looks like this: `if (int* p = findFirst(a, 7)) *p = 70;`. A pointer in a condition counts as true when it is not null. So the assignment only happens when something was found.

Reading or writing through `nullptr` has undefined behaviour. A crash is possible, but its absence tells you nothing about pointer validity. For example, after a search that returns `nullptr` on failure, check `if (p != nullptr)` before reading `*p`. Test the missing-key case as well as a successful search.

### Pointers to structs

When a pointer leads to a struct, you want its members. `(*p).x` works, but it needs brackets, because the dot binds tighter than the star. The arrow is the short form.

{{code: LNG-13/snippets.cpp region=arrow}}

`p->x` means "follow the pointer, then take member `x`". The function also accepts `nullptr` and does nothing then. A reference parameter could not offer that choice.

### Walking through an array

A pointer to an array element can move to its neighbours. `p + 1` is the next element, and `++p` moves the pointer there. The compiler multiplies by the element width, so you never count bytes yourself.

{{code: LNG-13/snippets.cpp region=pointer-walk}}

Here it runs on `4 7 1 9 3`, from position `1` up to position `4`, where position `4` is not included:

{{trace: LNG-13/walk.trace.md}}

The pair `first, last` describes a **half-open range**: `first` is included, `last` is not. The length is `last - first`, and an empty range has `first == last`. You already use this pattern in `sort(a.begin(), a.end())`. Iterators were designed to behave like these pointers, and `sort(arr, arr + n)` on a plain array really does pass two pointers.

A pointer may legally stand **one past the end** of an array. You may compare with it. You may not read from it. Moving further than that is undefined behaviour, even if you never read.

> [!why]
> **Why indexing and pointer walking are the same thing.** For a pointer `a` to the first element, `a + i` is defined as a pointer to the element `i` places further on. Its address is `start + i * sizeof(element)`, as [[LNG-13.01]] showed. The star then reads the object there. Indexing `a[i]` asks for precisely that object, and the language defines it as a short way to write `*(a + i)`. A plain array turns into a pointer to its first element in such an expression. That explains why `sort(arr, arr + n)` compiles, and why an array handed to a function forgets its length.

### Reading `const` with pointers

Two things could be constant, the card or the house. The position of `const` tells you which.

| Declaration | May you change `*p`? | May you change `p`? |
|---|---|---|
| `int* p` | yes | yes |
| `const int* p` | no | yes |
| `int* const p = &x` | yes | no |
| `const int* const p = &x` | no | no |

Read from right to left: `const int* p` is "`p` is a pointer to an int that is const". The second row is the common one. `sumRange` uses it to promise that it only looks. A `const int&` gives the same promise for references.

### Choosing between them

1. The object always exists, and you want to change it: `T&`.
2. The object always exists, and you only read it: `const T&` for big types, a plain copy for small ones.
3. "No object" is a real possibility: `T*`, with `nullptr` for none. An index with `-1` also works, and is more common in contests.
4. You must switch to another object later, as when walking along a list: a pointer or an index.

### Example problem: lowest and highest at once

Read `n` numbers and report the lowest and the highest, using one function. A function returns one value, so let it fill two variables of the caller: `void minMax(const vector<int>& a, int& lo, int& hi)`. The vector is read through a `const` reference. The results go out through two references.

The call `minMax(a, lo, hi)` does not show that `lo` and `hi` will change. That is the main argument against references for output. With pointers the call would be `minMax(a, &lo, &hi)`, which announces it. In a short contest program, either is fine. Returning a `pair<int,int>` is often the cleanest ([[LNG-14]]).

### What it costs

A pointer takes 8 bytes. Following it is one memory read. A reference parameter is normally passed as an address too, so both cost the same. Neither copies the object.

The hidden cost is where the target lives. Walking an array with a pointer reads neighbours, which the cache likes. Following a chain of pointers to scattered objects may wait for main memory at every step. That can be many times slower per element, with the same `O(n)`.

### Where the picture breaks

A card can only say where a house is. A C++ pointer also has a type, so it knows how wide the house is and how to read what is inside. An `int*` and a `long long*` with the same number on them are not interchangeable.

The nickname is also a little too innocent. If the house is demolished, people stop using its name. A reference to a dead object still compiles and may still print something. [[LNG-13.06]] covers that.

A blank card is safe to carry. An **uninitialised** pointer is not blank. It holds whatever bits were lying there, like a card with a random address on it. Always start with `= nullptr` or a real address.

### Common mistakes

> [!watch]
> **Assigning to the pointer when you meant its target.** Symptom: the function runs and the caller's variable never changes. Cause: you changed the card, and the card is the function's own copy. Fix: write `*p = value`, or use a reference parameter.

> [!watch]
> **Following a pointer that may be null.** Symptom: an immediate crash, often with exit code `0xC0000005` on Windows or "Segmentation fault" on Linux. Cause: nothing was found and the code used `*p` anyway. Fix: test `if (p != nullptr)` first.

> [!watch]
> **Declaring two pointers with one star.** Symptom: `int* p, q;` gives an error when you write `q = &x`. Cause: the star belongs to `p` only, so `q` is an `int`. Fix: one declaration per line.

> [!watch]
> **Expecting** `r = y` **to re-seat a reference.** Symptom: `x` changes unexpectedly. Cause: assignment to a reference writes into the object it names. Fix: use a pointer or an index when the target must change.

> [!watch]
> **Forgetting the ampersand in a range loop.** Symptom: `for (auto x : a) x *= 2;` leaves the array as it was. Cause: `x` is a copy of each element. Fix: `for (auto& x : a)`.

> [!watch]
> **Reading the one-past-the-end element.** Symptom: rubbish in a sum, or an error from the checking build. Cause: the loop condition was `p <= last`. Fix: stop with `p != last`.

> [!watch] **Changing through a pointer to const.** Symptom: "assignment of read-only location". Cause: `const int* p` promises not to change the target through `p`. The variable itself may still be changed by its own name. Fix: if the function should change the value, take `int* p` or `int& r`; if not, leave the `const`, and correct the line that writes.


### Check yourself

1. **Q1:** `int x = 3; int* p = &x; int* q = p; *q = 8;`. What is `*p`?

<details class="answer">
<summary>Show answer</summary>

`8`. `p` and `q` hold the same address, that of `x`. Whoever writes through one of them changes what the other one sees.

</details>

2. **Q2:** `int x = 3, y = 5; int& r = x; r = y; y = 9;`. What are `x` and `r`?

<details class="answer">
<summary>Show answer</summary>

Both are `5`. `r = y` copied `5` into `x`. The later change to `y` affects neither, because `r` never named `y`.

</details>

3. **Q3:** `int a[5] = {2, 4, 6, 8, 10}; int* p = a + 1; p += 2;`. What are `*p` and `p - a`?

<details class="answer">
<summary>Show answer</summary>

`p` starts at `a[1]` and moves two elements to `a[3]`. So `*p` is `8` and `p - a` is `3`.

</details>

4. **Q4:** Why does `findFirst` return a pointer and not a reference?

<details class="answer">
<summary>Show answer</summary>

The value may be missing. A reference must name an object, so it has no way to say "none". A pointer can be `nullptr`.

</details>

5. **Q5:** What does `const int* p` forbid: `p = &y;` or `*p = 4;`?

<details class="answer">
<summary>Show answer</summary>

It forbids `*p = 4;`. The pointed-to int may not be changed through `p`. Pointing `p` somewhere else is allowed.

</details>

6. **Q6:** `void f(int& r) { r += 1; }` and `void g(int v) { v += 1; }`. `x` is 5. What is `x` after `f(x); g(x);`?

<details class="answer">
<summary>Answer</summary>

6. `f` works on `x` itself. `g` gets its own copy, raises it, and throws it away.

</details>

### Variants and extensions

- **Iterators.** `a.begin()` behaves like a pointer to the first element: `*it`, `++it` and `it != a.end()` work the same way. [[LNG-15]] builds on this.
- **Pointers to pointers.** `int** pp` holds the address of a pointer. You will hardly ever need it in contests.
- **Structured bindings.** `for (auto& [name, score] : players)` gives references to the members, so changes stick ([[LNG-14]]).
- **The word** `this`. Inside a member function, `this` is a pointer to the object it was called on.

### What to practise next

- **Drill 1:** write `rotateThree` with pointer parameters. Test it with `1, 2, 3`.
- **Drill 2:** write `int* maxElement(vector<int>& a)` that returns `nullptr` for an empty vector. Use it to set the maximum to `0`.
- **Drill 3:** solve practice problem 01, "Jars on a shelf", with a reference helper.

### Quick recap

- A pointer is an object that stores an address. A reference is another name for an existing object.
- `p = ...` moves the pointer. `*p = ...` changes its target. `r = ...` always changes the target.
- Only a pointer can be empty (`nullptr`) or be moved to another object.
- `a[i]` means `*(a + i)`, and a range `first, last` never reads `last`.
- Default to references for parameters. Use a pointer or an index when "none" or "move on" is part of the problem.
