---
id: LNG-18.09
title: "emplace"
level: L3
hard: false
prereqs: [LNG-18.08]
cues: ["emplace_back versus push_back", "emplace", "try_emplace", "insert_or_assign", "build in place", "avoid a temporary object", "emplace_back with pair", "emplace_back cannot take braces", "m.emplace on a map", "keep the first value for a key", "keep the last value for a key", "structured bindings on insert result", "when emplace is not faster", "explicit constructor and emplace", "operator[] versus try_emplace"]
---

> [!story] The lunchbox
> Two cooks pack lunchboxes. The first cook makes each sandwich on a plate, then lifts it into the box, then washes the plate. The second cook has the ingredients in his hand and makes the sandwich **inside the box**. The sandwiches are the same. The second cook has no plate to carry, no lifting, and no washing up.
>
> For a sandwich the saving is small. For a sandwich that is a very large dish, the saving can be big. And in some kitchens, the plate is so light and the lifting so fast that nobody notices the difference.
>
> `push_back` is the first cook. `emplace_back` is the second. This section is about what they really do, when it matters, and the other `emplace` functions that do something more useful than saving a plate: they let you say "put this in **only if** the key is new".

In contest code you will see both `v.push_back({a, b})` and `v.emplace_back(a, b)`. They usually give the same answer at the same speed. This section tells you when they differ, the small traps in each, and the three map functions (`emplace`, `try_emplace`, `insert_or_assign`) that settle what happens when the key is already there.

### The picture: pack from a plate or cook in the box

> [!picture] Pack from a plate or cook in the box
> The first cook prepares a finished sandwich on a plate, puts it in the box and then clears the plate. The second cook has the ingredients (bread, filling) and assembles the sandwich directly in the box. The result is the same. The first way makes a temporary sandwich that is thrown away. The second way makes none. If the thing to pack is already a finished sandwich in your hand (a variable that exists), both cooks do the same: they put it in the box, either by copying or by moving.
>
> | In the kitchen | In C++ |
> |---|---|
> | ingredients in hand | the constructor arguments: `emplace_back(1, 2)` |
> | a finished sandwich on a plate | a temporary object: `push_back(Segment(1, 2))` |
> | lifting the sandwich into the box | moving (or copying) the object |
> | assembling in the box | constructing the object in place |
> | a sandwich you already hold | an existing variable `p`: `push_back(p)` copies it |
> | the box says "already have one of these" and refuses | a `map` or `set` refusing a duplicate key |

![Two rows. The first row shows three steps for push_back: build a temporary, move it into the box, throw the temporary away. The second row shows one step for emplace_back: build the object inside the box from the arguments.](img/lunchbox.svg)

### The idea in plain words

`push_back(x)` takes an **object**. If you have only the ingredients (the arguments for a constructor), the compiler first builds a temporary object, and then `push_back` moves it into the container. The temporary is then destroyed.

`emplace_back(args...)` takes the **ingredients**. The container builds the object directly in its own storage, with `args` as constructor arguments. No temporary exists.

For the common contest types the saving is a few machine instructions: `pair<int,int>` and small structs of ints are cheap to move. It matters for objects with heavy parts, such as strings or vectors, where moving is cheaper than copying but still not free.

Other containers have the same pair: `emplace` for sets and maps, `emplace_front` and `emplace_back` for deques, and `emplace_back` for vectors.

### A tiny example by hand

The program below counts how many objects were built from arguments, copied and moved, for each way of adding an item. A `Probe` is a small class that counts its own construction, copy and move.

{{trace: LNG-18/emplace-count.trace.md}}

Read the first two rows. `push_back(Probe(1, 2))` builds one object and **moves** it once. `emplace_back(1, 2)` builds one object and moves nothing. Row 3 shows that `push_back(p)` with an existing variable **copies**, and row 4 that `std::move(p)` turns that copy into a move.

Row 5 is a lesson in its own right. Three `emplace_back` calls into a vector with no reserved space built 3 objects but **moved 3**. When the vector runs out of room it allocates a bigger block and moves the old objects across. Emplacing does not help with growth: only `reserve` does.

The last four rows are about maps, which come next.

### The precise version

**A struct with a constructor.**

{{code: LNG-18/snippets.cpp region=emplace-vec}}

`v.push_back(Segment(1, 2))` names the type and builds a temporary. `v.emplace_back(3, 4)` passes the arguments on. Both calls end with the same vector.

**Pairs.** For `pair<int, string>` there is one more difference.

{{code: LNG-18/snippets.cpp region=emplace-pair}}

`push_back({1, "one"})` uses braces: the compiler works out the type from the parameter. `emplace_back({2, "two"})` with braces **does not compile**, because a brace list has no type of its own, and `emplace_back` takes its arguments as a template pack. Write the arguments **without** braces: `emplace_back(2, "two")`. This is the most frequent small error with emplace.

**Maps: three ways to put a value in.** What should happen when the key is already there? Three functions give three answers.

| Call | Key is missing | Key is already there |
|---|---|---|
| `m.emplace(k, v)` | inserts | does nothing (but it may have built the pair first) |
| `m.try_emplace(k, args...)` | constructs the mapped value from `args` | leaves the existing value alone. The arguments are still evaluated |
| `m.insert_or_assign(k, v)` | inserts | **overwrites** the old value with v |
| `m[k] = v` | inserts, after default-building a value | overwrites (needs a default constructor) |

{{code: LNG-18/snippets.cpp region=emplace-map}}

`countWords` shows the idiom for counting: `try_emplace(w, 0)` puts the key in with 0 if it is new, and returns an iterator either way, so `++it->second` works in both cases. The structured binding `auto [it, fresh]` unpacks the result pair: the iterator, and a flag that is true when the insert took place. `setLatest` uses `insert_or_assign`, which stores v whether or not w was there.

The last two rows of the counting table show the difference between `emplace` and `try_emplace`. When the key is already there, `m.try_emplace(1, 3, 4)` built **0** objects, and `m.emplace(1, Probe(3, 4))` built **1**, because the caller's `Probe(3, 4)` is created before the call and thrown away. This is the reason to prefer `try_emplace` when the value is costly to build.

**An existing element and** `operator[]`. `m[k]` builds a default value when the key is missing and then lets you assign to it. It needs a default constructor, it inserts a key whenever it is *read*, and it cannot tell "new" from "old". `try_emplace` and `insert_or_assign` are cleaner when the answer to "was it there?" matters. [[LNG-18.03]] shows the growth trap of `operator[]`.

**When emplace is not faster.** The Effective Modern C++ book gives three conditions that make emplacement worth it. [[book:EMC:311|(pp. 294–295)]]

1. The value is **constructed** into the container, not assigned. It holds for `emplace_back` on a vector and for node-based containers such as `set` and `map`. It fails for `vs.emplace(vs.begin(), x)` in the middle of a vector, where an existing slot is overwritten.
2. The argument types **differ** from the element type. If you pass a `Segment` to a `vector<Segment>`, there is no temporary to save.
3. The container is **unlikely to reject** the value as a duplicate. A `set` or `map` often builds a node first and throws it away if the key exists, so `emplace` can waste work. Use `try_emplace`, which checks first.

The book's advice for the rest is to benchmark both. For contest code with ints and pairs, the difference is not worth a bug, so use whichever you can write without errors.

**One more trap: explicit constructors.** A constructor marked `explicit` refuses implicit conversions, so `push_back(nullptr)` on a vector of regular expressions fails to compile. But `emplace_back(nullptr)` compiles, because it calls the constructor directly, and the result is undefined behaviour [[book:EMC:315|(pp. 298–300)]]. Emplace removes a safety check: type the arguments with care.

### Why it works

A container's `emplace_back` is a template with a **parameter pack**: `template <class... Args> void emplace_back(Args&&... args)`. The `&&` after a deduced type is a *forwarding reference*, so the arguments are passed on with their value category (a temporary stays a temporary, a variable stays a variable). Inside, the container allocates room for one element and runs `new (location) T(std::forward<Args>(args)...)`: **placement new**, which builds the object at an address that already exists.

`push_back(x)` has two versions: one taking `const T&` (which copies) and one taking `T&&` (which moves). When you write `push_back({1, 2})`, the compiler builds a `T` from the braces, a temporary, and then picks the `T&&` version. The moved-in object is made at the final address by the move constructor, and the temporary goes away.

**When is construction skipped?** With `m.try_emplace(1, 3, 4)`, the map checks the key before constructing a `Probe` from `3` and `4`. If you pass `Probe(3, 4)` instead, the caller has already built that object. The same applies to a function call used as an argument.

**Why growth moves.** The elements of a vector live in one block. When the block is full the vector allocates a larger block and has to place each existing element there. It uses a move if the move constructor is declared `noexcept`, and a copy otherwise.

**Check on the tiny example.** `three emplace_back, no reserve` built 3 objects and moved 3: the first insert needed room for 1, the second reallocated to 2 (one move), the third reallocated to 4 (two moves), a total of 3 moves.

### What it costs

| Call | Extra work compared with the direct build |
|---|---|
| `push_back(T(args))` | one move (or copy) and one destruction of a temporary |
| `emplace_back(args)` | none |
| `push_back(p)` with a variable | one copy |
| `push_back(std::move(p))` | one move |
| `m.emplace(k, T(args))`, key present | one built and destroyed object |
| `m.try_emplace(k, args)`, key present | none |
| vector growth without `reserve` | about n moves in all, spread over log n reallocations |

For `pair<int,int>` and similar small types, every row above costs less than a dozen instructions. For a `vector<string>` or a `vector<vector<int>>`, a move is a few pointer copies and a copy is a full duplicate of the contents: the difference can be a factor of 100 for long strings.

### Example problem E1: first and last score for each name

> **Problem.** There are n records, each a name and a score. For every distinct name, in alphabetical order, print the name, the **first** score recorded under it, and the **last** one.
>
> Limits: n up to 2·10^5, names up to 20 characters, scores between −10^9 and 10^9.

**Plan.**
1. Keep a map from the name to a small record with two numbers: `first` and `last`.
2. For each record, call `try_emplace(name, Span{score, score})`. If the name is new, the entry is stored with both numbers equal to this score. If it exists, nothing is stored and the call hands back the existing entry.
3. The call returns the iterator and a flag. If the flag says "not new", update `last` only. The `first` number stays as it was.
4. Print the map in order: a map keeps its keys sorted, so the alphabetical order is free.

{{code: LNG-18/firstlast.teach.cpp region=solve}}

The structured binding `auto [it, fresh]` unpacks the result. `fresh` is true for a name seen for the first time. The two cases are explicit, so a reader sees which number moves when.

The program was checked against a brute-force program that scans all the records for each distinct name, on 1,000 random small inputs and 6 hand-made inputs. The random ones draw from a small pool of names, including `Zed` and `zed` (to test the case of letters) and `m1` (a name with a digit). The hand-made ones include one record, the same name twice, scores at plus and minus 10^9, and names that differ only in capitals.

**Cost.** One tree search per record: O(n log n) comparisons of strings, about 3.6 million at 18 levels, each comparing up to 20 characters.

**Contest version.** Two maps. `first.emplace(buf, s)` does nothing for a name already there, so the first score stays. `last[buf] = s` overwrites each time, so the last score wins.

{{code: LNG-18/firstlast.contest.cpp region=snippet}}

It passed the same tests. This version is shorter and has one more lookup per record. The teaching version does one lookup per record, and makes the "new or old" decision visible.

### Where the picture breaks

- **A lunchbox has room for any sandwich.** A container can refuse: a set rejects duplicates, and a map with `emplace` keeps the first value for a key. The cooking is wasted if the box says no.
- **Sandwiches are not built twice.** A vector that grows moves all its elements. The cook in the picture never has to move the sandwiches when the box is too small.
- **The cook knows what he is making.** `emplace_back(nullptr)` builds whatever the constructor allows, with no check that you meant it.
- **Small sandwiches do not matter.** For ints and pairs the saving is invisible. Avoid cleverness that costs a bug.

### Mistakes and misconceptions

> [!watch] Passing braces to emplace_back
> `v.emplace_back({1, 2})` does not compile. Write `v.emplace_back(1, 2)`. `push_back({1, 2})` is the one that accepts braces.

> [!watch] Expecting that `emplace_back` never moves anything
> When the memory is full, all elements move to a new block, no matter which of the two functions you call. A reference to `v[0]` is invalid afterwards. If you know the size, call `v.reserve(n)` first.

> [!watch] Using emplace on a map when the key may exist
> Both `m.emplace(k, expensive())` and `m.try_emplace(k, expensive())` run `expensive()` before the map sees the key. Pass constructor arguments to `try_emplace` when you can. If the expensive step is a function call, check for the key before calling it.

> [!watch] Expecting emplace to overwrite
> `emplace`, `try_emplace` and `insert` do nothing for an existing key. To overwrite, use `insert_or_assign` or `m[k] = v`.

> [!watch] Using operator[] to test and insert
> `m[k]` inserts a default value when k is missing, even if you only read. Use `try_emplace` (insert if new) or `find` (look only).

> [!watch] Copying where you meant to move
> `v.push_back(p)` with an existing `p` copies it. If `p` is no longer needed, write `v.push_back(std::move(p))`. Do not use `p` afterwards.

> [!watch] Trusting emplace with an explicit constructor
> `emplace_back` calls explicit constructors that `push_back` would refuse, and the compiler stays silent on a wrong argument. Check what you pass.

### Check yourself

**1. Predict the result.**
`vector<pair<int,int>> v; v.emplace_back(1, 2); v.push_back({3, 4}); v.emplace_back({5, 6});` Which line does not compile?

<details class="answer">
<summary>Show answer</summary>

The third. `emplace_back` takes its arguments as a pack, and a brace list has no type to deduce. Write `v.emplace_back(5, 6)`.

</details>

**2. Find the bug.**
A student wants the first score for each name and writes `best[name] = score;` inside the loop. The program prints the last score. Why, and what is the fix?

<details class="answer">
<summary>Show answer</summary>

`m[k] = v` overwrites, so each new record replaces the old one. Use `best.emplace(name, score);` or `best.try_emplace(name, score);`, which do nothing when the key already exists.

</details>

**3. Count the objects.**
From the table: how many objects are built when `m.emplace(1, Probe(3, 4))` is called and the key 1 is already in the map, and how many with `m.try_emplace(1, 3, 4)`?

<details class="answer">
<summary>Show answer</summary>

One and zero. The caller builds `Probe(3, 4)` before `emplace` even runs, and the map throws it away on finding the key. `try_emplace` looks first and builds nothing.

</details>

**4. Choose the call.**
You want to add 1 to the count of a word, inserting the word with count 0 first if it is new. Which call do you write?

<details class="answer">
<summary>Show answer</summary>

`++m.try_emplace(w, 0).first->second;`, or the two-step version with `auto [it, fresh] = m.try_emplace(w, 0); ++it->second;`. Plain `++m[w];` does the same for an int value type and is shorter.

</details>

**5. Complexity.**
A vector of 10^5 strings, each 1,000 characters long, is filled with `push_back(s)` where `s` is a named string you no longer need. What change makes each add cheaper, and by roughly how much?

<details class="answer">
<summary>Show answer</summary>

`push_back(std::move(s))`. The copy duplicates 1,000 characters each time, and the move copies only a pointer and a length. That is roughly a factor of a few hundred for this part of the work. `reserve(100000)` also removes the growth moves.

</details>

**6. When is emplace not faster?**
Give one reason `v.emplace(v.begin(), x)` on a vector is not much faster than `v.insert(v.begin(), x)`.

<details class="answer">
<summary>Show answer</summary>

The new value goes into a slot that is already occupied (after the elements are shifted), so the implementation move-assigns it there, and a move assignment needs an object to move from. That means a temporary, and the edge disappears. Also, inserting at the front costs O(n) shifts whatever you call.

</details>

### Variants and extensions

- `emplace_hint`. A map or set can take a hint iterator near the place where the key belongs, which speeds up inserts of sorted data.
- `emplace_front`. For a deque, the same idea at the front.
- **C++20 aggregates.** A struct without a constructor, such as `struct P { int a, b; };`, accepts `emplace_back(1, 2)` from C++20 on (the compiler builds it with parentheses). Before C++20 it did not compile.
- **Structured bindings on the insert result.** `auto [it, fresh] = s.insert(x);` gives the iterator and a flag in one line.

### What to practise next

- **Drill 1:** write `emplace_back` and `push_back` versions for a `vector<tuple<int,int,int>>` and check the contents match.
- **Drill 2:** change the first-and-last program to keep the **largest** score per name using `insert_or_assign` and a comparison.
- **Drill 3:** run `emplace-count` with your own `Probe` that has a deliberately slow copy and note which rows get slower.

### Quick recap

- `push_back(x)` takes an object, `emplace_back(args)` takes the constructor arguments and builds in place. Both give the same vector.
- No braces in `emplace_back`: write `emplace_back(1, 2)`.
- `emplace` is not faster in the middle of a vector, for a type already of the element type, or when a set or map rejects the key.
- `try_emplace` constructs the stored value only on insertion. `insert_or_assign` inserts or replaces. `m[k]` returns a reference and creates a default value only when the key is missing.
- Reserving room avoids the moves done by growth.
- In contest code, use whichever form you can type correctly. The speed difference is small for ints and pairs.
