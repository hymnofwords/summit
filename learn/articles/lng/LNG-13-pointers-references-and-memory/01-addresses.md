---
id: LNG-13.01
title: "Addresses"
level: L1
hard: false
prereqs: [LNG-04.01, LNG-10.01]
cues: ["addresses", "&x", "address-of operator", "sizeof", "memory address", "0x", "bytes", "contiguous", "row-major", "pointer value"]
---

### Two variables that look the same

Two people stand in front of you. Both are called Alex and both are twenty years old. Are they the same person? Their names and ages cannot tell you. You need to know whether they are standing in the same spot.

Variables have the same question. If `x` is `5` and `y` is `5`, then `x == y` is true. That compares what they hold. It does not say whether they are one variable or two. To ask that, you compare where they live in memory. That "where" is called an **address**.

You have used addresses since your first array, without seeing them. `a[3]` is fast because the computer works out an address. A `vector<int>&` parameter is cheap because only an address travels. This section makes the idea visible. The next ones use it to explain crashes, memory limits and dangling references.

> [!picture]
> **Everyday picture: house numbers on a very long street.** Memory is one street with billions of plots. Each plot holds one byte and has a number. A variable is a building that covers one or more plots next to each other. Its address is the number of its first plot.
>
> | On the street | In C++ |
> |---|---|
> | One plot of land | One byte of memory |
> | The plot's number | An address |
> | A building four plots wide | An `int`, which covers 4 bytes |
> | The number on the front door | `&x`, the address of the first byte of `x` |
> | What is inside the building | The value of `x` |
> | A terrace of equal houses, wall to wall | An array: elements side by side, no gaps |
> | Asking for the house three doors along | `a[3]`: start address plus three house widths |

![Four ints at addresses 1000, 1004, 1008 and 1012, with a pointer holding 1008, the address of a at index 2](img/addresses.svg)

### The idea in plain words

Every byte in memory has a number. Every variable sits in some bytes, so every variable has a first byte, and that byte's number is the variable's address. Writing `&x` asks for it.

The type decides how many bytes the variable covers. A `char` covers one. An `int` covers four with the compilers used here. A `long long` and a `double` cover eight.

An array puts its elements directly next to each other. So if you know where element `0` starts and how wide one element is, you can work out where any element starts.

### A tiny example by hand

Suppose an `int` array `a` starts at address `1000`. Real addresses are far bigger, but small ones are easier to add.

| Element | Starts at | Covers plots |
|---|---:|---|
| `a[0]` | `1000` | `1000` to `1003` |
| `a[1]` | `1004` | `1004` to `1007` |
| `a[2]` | `1008` | `1008` to `1011` |
| `a[3]` | `1012` | `1012` to `1015` |

Where does `a[25]` start? At `1000 + 25 · 4 = 1100`. You did not have to look at elements `1` to `24`. That single multiplication and addition is the reason indexing costs the same for element `0` and element `999 999`.

Now change the type. If `b` is an array of `long long` that starts at `1000`, then `b[25]` starts at `1000 + 25 · 8 = 1200`. The formula is the same. Only the width changed.

### The precise version

For an object `x`, the expression `&x` gives a **pointer** to `x`: a value that holds the address of its first byte and remembers the type. If `x` is an `int`, the type of `&x` is written `int*`. The next section is about pointers as variables. Here they are only answers to "where?".

Four rules cover almost everything you need:

1. **Every object has an address, and it does not change while the object exists.** You can ask for it as often as you like.
2. **Two different variables that are alive at the same time have different addresses.** So `&a == &b` is true exactly when `a` and `b` name one object. (A struct and its first member do share a first byte, but they have different types, so you will not compare them by accident.)
3. **The** `sizeof` **operator gives the width in bytes.** You can write `sizeof(int)` for a type or `sizeof x` for a variable.
4. **Array elements are contiguous.** Element `i` starts exactly `i * sizeof(element)` bytes after element `0`.

The first two rules give a small function that tells twins apart:

{{code: LNG-13/snippets.cpp region=address-of}}

Calling it with `x` and a reference to `x` gives `true`. Calling it with `x` and a separate `y` that holds the same number gives `false`. The parameters must be references here. If they were plain `int` values, the function would compare the addresses of its own two copies, and those always differ.

### Example: watching the bytes between elements

This trace measures how far each element is from the start of its array. The three arrays have five elements each, of type `int`, `long long` and `char`.

{{trace: LNG-13/offsets.trace.md}}

Read down the columns. The `int` column grows by `4`, the `long long` column by `8`, and the `char` column by `1`. The index is the same in every row. The width of the type does the rest.

The same calculation as a function:

{{code: LNG-13/snippets.cpp region=byte-offset}}

There is a detail in it that surprises people. Subtracting two pointers into one array gives the number of **elements** between them, not the number of bytes. `&a[3] - &a[0]` is `3`. To get bytes you multiply by `sizeof(int)`, which gives `12`. C++ counts in houses, not in plots, whenever the pointer's type is known.

> [!why]
> **Why elements sit side by side with no gaps.** The language promises that an array of `n` elements of type `T` takes exactly `n * sizeof(T)` bytes. If there were a gap of `g` bytes after each element, the total would be `n * (sizeof(T) + g)`, which is larger unless `g = 0`. So there are no gaps between elements. From that, the start of element `i` must be `start + i * sizeof(T)`, because exactly `i` full elements stand in front of it. Check with the table: `a[3]` has three elements of 4 bytes before it, so it starts at `1000 + 12 = 1012`.

### What a real address looks like

Print `&x` and you get something like `0x4a9ebffd3c`. The `0x` in front means the number is written in base 16, whose digits are `0` to `9` and then `a` to `f`. It is an ordinary whole number in unusual clothes.

Here are the four elements of one `int` array from a real run on the computer used for this article:

```output
0x4a9ebffd40
0x4a9ebffd44
0x4a9ebffd48
0x4a9ebffd4c
```

Only the last digit changes: `0`, `4`, `8`, `c`. In base 16, `c` is twelve. So the steps are four bytes, as the table promised.

Run the same program again and the numbers will usually be different. Operating systems move things around on purpose, for security. So never write code that depends on a particular address, and never print one in an answer. Differences within one array are dependable. Absolute values are not.

### Example problem: a table stored as one long row

A cinema has `rows` rows with `cols` seats each, numbered from `0`. Seats are stored in one long array, row after row. Where is the seat in row `r`, position `c`?

In front of it stand `r` complete rows, so `r * cols` seats, and then `c` seats of its own row. The index is `r * cols + c`.

{{code: LNG-13/snippets.cpp region=grid-offset}}

With `5` seats per row, row `2`, seat `3` is at index `2 · 5 + 3 = 13`. Count it out on paper: row 0 has indices `0` to `4`, row 1 has `5` to `9`, and row 2 starts at `10`.

This is exactly how C++ stores a two-dimensional array such as `int g[3][5]`. Rows follow one another. The word for this is **row-major order**. Two facts follow:

- The neighbour on the right, `g[r][c + 1]`, is 4 bytes away. The neighbour below, `g[r + 1][c]`, is a whole row away.
- Looping over `r` outside and `c` inside walks memory in order. Swapping the loops jumps a full row at each step.

The second fact matters for speed. A processor does not fetch one `int` at a time. It fetches a small stretch of neighbouring bytes, commonly 64, into fast memory called the **cache**. Walking in order uses everything that was fetched. Jumping wastes most of it. On a large table the jumping version can be several times slower, although both do the same number of additions.

### What it costs

Taking an address costs nothing worth counting. The computer already knows where the variable is. Computing `start + i * width` is one multiplication and one addition, often a single instruction. So array access is `O(1)`, whatever the index.

Storing an address costs 8 bytes on a 64-bit system, whatever it points to. The address of a `char` and the address of a million-element array have the same size. That is why passing a big vector by reference is cheap ([[LNG-09.02]]).

### Where the picture breaks

On a real street, knocking on the door of a house that does not exist gets no answer. In memory, reading `a[n]` one past the end often gets an answer: whatever the next building happens to contain. The street has no fences. C++ does not check that you stayed on your own land.

Houses also do not move, and real house numbers last for decades. A local variable's address is only meaningful while the variable exists. After the function returns, the same plots are given to somebody else. [[LNG-13.06]] is about what goes wrong then.

Last, the street suggests one giant physical row. What your program sees is a private view arranged by the operating system. Two programs can both use the same address and mean different bytes. You cannot read another program's memory by guessing a number. You will most likely get a crash instead.

### Common mistakes

> [!watch]
> **Confusing the two meanings of the ampersand.** Symptom: you read `int& r = x;` as "address of". Cause: after a type, `&` declares a reference. In front of an existing variable inside an expression, `&x` asks for its address. Fix: look at what stands to the left. A type name means a reference. An equals sign, a comma or an opening bracket means address-of.

> [!watch]
> **Comparing addresses when you meant values.** Symptom: `&a == &b` is false although both hold `5`. Cause: two separate variables never share an address. Fix: write `a == b` for equal contents. Use addresses only for the question "is this the very same object?".

> [!watch]
> **Printing the address of a** `char` **variable.** Symptom: `cout << &c` prints a letter followed by rubbish. Cause: `cout` treats a `char*` as the start of a text and prints until it meets a zero byte. Fix: write `cout << (void*)&c` while debugging.

> [!watch]
> **Counting bytes where C++ counts elements.** Symptom: `&a[3] - &a[0]` gives `3` and you expected `12`. Cause: pointer differences are measured in elements. Fix: multiply by `sizeof(a[0])` when you really want bytes.

> [!watch]
> **Using** `sizeof` **on a vector to count its data.** Symptom: `sizeof v` is `24`, whether `v` holds ten numbers or ten million. Cause: the vector object is a small handle, and its elements live elsewhere. Fix: use `v.size()` for the count and `v.size() * sizeof(v[0])` for the bytes.

> [!watch]
> **Expecting the same address on the next run.** Symptom: a debugging note such as "the bug is at `0x7ff6a0`" is useless a minute later. Cause: the operating system picks new places. Fix: note the index or the variable name, not the number.

> [!watch] **Reading** `*` **as a multiplication.** Symptom: `a * *p` or `int* p` looks like nonsense. Cause: the sign has three jobs. In a declaration it means "pointer to", in front of a pointer it means "the value there", and between two numbers it multiplies. Fix: ask where it stands. `6 * *p` with `*p = 7` is 42.


### Check yourself

1. **Q1:** An array of `double` starts at address `2000`. Where does element `7` start?

<details class="answer">
<summary>Show answer</summary>

On the platform used here, `sizeof(double)` is 8 bytes. Index 7 lies seven element widths from index 0, so its starting address is `2000 + 7 · 8 = 2056`.

</details>

2. **Q2:** `int x = 4; int& r = x; int y = 4;`. Which of `&x == &r`, `&x == &y` and `x == y` are true?

<details class="answer">
<summary>Show answer</summary>

`&x == &r` is true, because `r` is another name for `x`. `&x == &y` is false, because they are two objects. `x == y` is true, because both hold `4`.

</details>

3. **Q3:** A grid `int g[100][200]` starts at address `10 000`. Where does `g[3][5]` start?

<details class="answer">
<summary>Show answer</summary>

In front of it are `3 · 200 + 5 = 605` ints. That is `605 · 4 = 2420` bytes, so it starts at `12 420`.

</details>

4. **Q4:** Two elements of one `short` array are at addresses `5010` and `5040`. A `short` covers 2 bytes. How many positions apart are they?

<details class="answer">
<summary>Show answer</summary>

The byte difference is `5040 − 5010 = 30`. At two bytes per element that is 15 positions. Subtracting pointers to these elements in the same array already gives the distance in elements, so do not divide that pointer difference by two again.

</details>

5. **Q5:** Why does `sameObject` take its parameters by `const int&` and not by `int`?

<details class="answer">
<summary>Show answer</summary>

By value, each parameter would be a new copy inside the function with its own address. The comparison would always be false, even for `sameObject(x, x)`. A reference parameter names the caller's object, so `&a` is the caller's address.

</details>

6. **Q6:** `int a[4] = {5, 6, 7, 8};`, and `&a[0]` is `1000`. What is `&a[2]`, and what is `*(&a[2])`?

<details class="answer">
<summary>Answer</summary>

`1008`, because two `int`s of 4 bytes lie before it. `*(&a[2])` is the value at this address, 7.

</details>

### Variants and extensions

- **Structs.** Members are stored in the order you declare them, and the compiler may leave unused bytes between them. [[LNG-13.05]] shows how that changes the size.
- **A vector of vectors.** Each inner vector has its own block of elements. Within one row elements are side by side. Two rows may be far apart. A flat vector with `r * cols + c` keeps everything in one block.
- **Alignment.** An `int` normally starts at an address divisible by 4, and a `long long` at one divisible by 8. The compiler arranges this for you.
- **Which comes first?** When you need to know which of two elements comes first in an array, compare their indices. It says the same thing as comparing addresses and is easier to read.

### What to practise next

- **Drill 1:** print `sizeof` for every basic type you know, and write down the results once.
- **Drill 2:** make an `int g[12]` and treat it as a `3 × 4` table. Print the index of every cell with `r * 4 + c`, and predict each number first.
- **Drill 3:** convert an index `k` in a flat array with `cols` columns back into a row and a column, with `/` and `%`.

### Quick recap

- Memory is numbered byte by byte. `&x` is the number of the first byte of `x`.
- Same address means the same object. Same value does not.
- Element `i` of an array starts at `start + i * sizeof(element)`, so indexing is `O(1)`.
- A two-dimensional array is stored row after row: cell `(r, c)` is element `r * cols + c`.
- Pointer differences count elements, and absolute addresses change from run to run.
