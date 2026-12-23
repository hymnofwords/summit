---
id: LNG-19.02
title: "Range-for"
level: L3
hard: false
prereqs: [LNG-19.01]
cues: ["range-based for loop", "for (auto x : v)", "for (auto& x : v)", "for (const auto& x : v)", "loop over a 2D vector", "loop over a map", "modify elements in a loop", "erase inside a loop", "iterator invalidation in range for", "loop with an index and a range", "views::iota", "views::reverse", "loop over a string", "loop over an array", "for with init-statement"]
---

> [!story] The doubling that did nothing
> Jonas has a list of prices and wants to double each one. He writes:
>
> `for (auto p : prices) p *= 2;`
>
> He runs it. The prices do not change.
>
> The loop did exactly what it said. `auto p` is a **new variable** in each round, a copy of the price. The loop doubled the copy, then threw it away. The vector never heard about it. With one character added, `for (auto& p : prices) p *= 2;`, `p` becomes another name for the element itself, and the doubling sticks.

The range-based `for` loop is the shortest way to visit every element of a container, an array or a string. It removes the index, the iterators and most off-by-one mistakes. It has one dial that you must set on purpose: **does the loop variable copy the element, refer to it, or refer to it read-only?** This section is about turning that dial correctly, the loops over grids and maps, the one thing you must never do inside the loop (change the container's size), and the C++20 additions that make the loop even shorter.

### The picture: stamping library books

> [!picture] Stamping library books
> A librarian has a shelf of books and a stamp that says "checked". Three ways to work:
>
> One: she photocopies each book, stamps the photocopy, and throws it away. The shelf looks the same as before.
>
> Two: she takes each real book off the shelf, stamps it, and puts it back. The books carry the stamp.
>
> Three: she takes each real book off the shelf and reads the title, but has been told not to stamp it.
>
> | In the library | In C++ |
> |---|---|
> | the shelf | the container |
> | visiting each book in order | the range-for loop |
> | the photocopy | `for (auto b : shelf)`: a copy |
> | the real book, stampable | `for (auto& b : shelf)`: a reference |
> | the real book, read only | `for (const auto& b : shelf)` |
> | a photocopy of a very thick book | a copy of a big string or vector: slow |
> | the librarian adding a book to the shelf while walking along it | `push_back` inside the loop: the shelf moves under her feet |

![A shelf of three books. With auto and no ampersand the librarian stamps photocopies. With auto and an ampersand she stamps the real books. With const auto and an ampersand she only reads them.](img/stamps.svg)

### The idea in plain words

`for (declaration : container) body` runs the body once for every element, from first to last. The declaration before the colon is the loop variable. It is created fresh for each element and initialised from it.

Three declarations cover almost every case.

- `for (auto x : v)`: **a copy** of each element. Use it only for cheap types: `int`, `long long`, `char`, `double`.
- `for (auto& x : v)`: **the element itself**. Changing `x` changes the container.
- `for (const auto& x : v)`: **the element itself, read only**. No copy and no permission to change. This is the default for anything that is not a plain number.

The loop works on every container (`vector`, `set`, `map`, `array`, `string`, `deque`), on plain C arrays, and on braced lists: `for (int d : {1, 2, 4, 8})`. It visits a `set` or `map` in sorted order and an `unordered_map` in no useful order.

### A tiny example by hand

A program counted how many times the element's copy constructor ran for each loop header over four elements.

{{trace: LNG-19/rf-copies.trace.md}}

The copying loops (`auto p` and `auto kv` over a map) ran the copy constructor once per element. The reference loops ran it **never**. A `Probe` here is a small class, and a copy is cheap. Replace it with a string of 1,000 characters and each copy is a 1,000-byte copy: 10^5 elements make 100 MB of copying for no reason.

Note the last two rows. A map entry is a `pair<const Key, Value>`, so `auto kv` copies both key and value. The structured binding `const auto& [k, p]` names the parts and still binds by reference. It is the loop to use for maps ([[LNG-19.03]]).

### The precise version

**Copy, change, read.** The three loops on one vector:

{{code: LNG-19/snippets.cpp region=rf-copy-vs-ref}}

The first loop doubles a copy and does nothing to `v`. The second doubles every element. The third reads the doubled values for the sum. For `{1, 2, 3}` the sum is 12.

**Grids.** For a vector of vectors, the outer loop variable must be a reference too. If the outer loop wrote `auto row`, each row would be copied and the inner loop would change the copy.

{{code: LNG-19/snippets.cpp region=rf-2d}}

**Maps.** An entry of a map has type `pair<const Key, Value>`. The key is `const` because changing a key would break the order. Loop with a reference, and let a structured binding name the parts.

{{code: LNG-19/snippets.cpp region=rf-map}}

**A counter next to the loop (C++20).** Range-for has no index. Before C++20 you declared one above the loop and incremented it inside. Now the loop may start with an **init-statement**.

{{code: LNG-19/snippets.cpp region=rf-init-stmt}}

The variable `i` lives only inside the loop. `i++` runs once per element, so the pairs are `(0, x0)`, `(1, x1)`, and so on. If you need to skip or step by two, an ordinary `for (int i = 0; i < n; i += 2)` is the right tool.

**Ranges and views (C++20).** `std::views` makes a lazy sequence that is never stored.

{{code: LNG-19/snippets.cpp region=rf-views}}

`views::iota(1, 5)` is 1, 2, 3, 4 (the end is excluded, as always). `views::reverse(v)` walks `v` from the back without making a reversed copy. Use them where they make the loop shorter. They need `<ranges>` and a C++20 compiler.

**Never change the size inside the loop.** The loop keeps an iterator to the current element. `push_back` can move the whole vector to a new place, and `erase` removes an element from under the iterator. Either one makes the iterator **invalid**, and the next step reads garbage. A checking build catches it:

{{code: LNG-19/rf-erase.run.md}}

The message says "attempt to increment a singular iterator": the iterator no longer points at a valid element. The safe ways to remove elements are an iterator loop that takes the value returned by `erase`, or `erase_if`.

{{code: LNG-19/snippets.cpp region=rf-erase-safe}}

In `dropEven`, `it = v.erase(it)` removes the element and hands back the iterator to the next one, so `++it` is not run in that branch. `erase_if(v, pred)` (C++20) does the same job in one line.

### Why it works

The compiler turns `for (D : c) body` into this loop (simplified):

`auto&& range = c; for (auto it = begin(range); it != end(range); ++it) { D = *it; body }`

So the declaration `D` is initialised from `*it`, the element the iterator points at. If `D` is `auto x`, the value is copied. If it is `auto& x`, `x` is bound to the element. The loop calls `end(range)` **once** at the start, so a loop that grows the vector keeps comparing against an old end. That is the reason for the rule against changing the size.

For a map, `*it` is a `pair<const Key, Value>`. `auto kv` copies the pair. `const auto& [k, v]` binds to the pair without a copy and then names its two members.

**Check on the tiny example.** `for (auto kv : m)` initialises `kv` from `*it` four times, so four copy-constructor calls. `for (const auto& kv : m)` binds a reference four times, so none. The table showed 4 and 0.

### What it costs

| Loop | Cost per element |
|---|---|
| `for (auto x : v)` with `int` | one 4-byte copy: nothing |
| `for (auto s : v)` with `string` of length L | a copy of L bytes, plus a possible allocation |
| `for (auto row : g)` with a row of m numbers | a copy of m numbers: O(m) extra per row |
| `for (const auto& x : v)` | O(1), a pointer |
| `for (auto& [k, v] : m)` | O(1) |

The loop itself is as fast as an index loop with the optimiser on. It does no bounds check in a release build, and a checking build checks the iterators.

### Example problem E1: clamp, then summarise

> **Problem.** You are given n numbers and two bounds lo ≤ hi. Replace each number by the nearest value in [lo, hi] (a number below lo becomes lo, a number above hi becomes hi). Then print the sum of the new numbers and the number of **different** values among them.
>
> Limits: n up to 2·10^5, values and bounds between −10^9 and 10^9. The sum can reach 2·10^14.

**Plan.**
1. Loop over the vector with `int&` and write the clamped value back. This is the one loop that must be a reference.
2. Loop again for the sum. Reading an `int` by copy is fine. Use a `long long` total.
3. For the distinct count, insert into a `set<int>` with a `const int&` loop and take its size.
4. `std::clamp(x, lo, hi)` does the clamping in one call.

{{code: LNG-19/clampsum.teach.cpp region=solve}}

The first loop header is the lesson: `for (int& x : a) x = clamp(x, lo, hi);`. With `for (int x : a)` the vector would keep its old values, and the sum would be of the unclamped numbers. The second loop copies `int`s, which costs nothing. The third uses `const int&` out of habit: for an `int` there is no difference, but the habit protects you the day the element is a string.

The program was checked against a brute-force program that clamps with explicit `if` statements and counts distinct values by comparing each element with the earlier ones, on 1,000 random small inputs and 6 hand-made inputs. The random inputs include a run with `lo = hi` (everything collapses to one value) and a run with bounds near ±10^9. The hand-made ones cover one element, numbers inside, below and above the bounds, a range of ±10^9, `lo = hi`, and two equal numbers.

**Cost.** Three passes and a set: O(n log n) for the set. Sorting would do equally well.

**Contest version.** Clamps while reading, sums with `accumulate`, and counts distinct values by sorting and `unique`.

{{code: LNG-19/clampsum.contest.cpp region=snippet}}

It passed the same tests. `unique` returns the new end, so subtracting `a.begin()` gives the count of distinct values.

### Reading a loop header like a sentence

A good habit is to read the header aloud as a sentence. `for (const auto& s : words)` says "for each word, by reference, read only". `for (auto& s : words)` says "for each word, by reference, may change it". `for (auto s : words)` says "for each word, make my own copy". If the sentence does not match what the body does, the header is wrong.

Three quick tests follow from that. If the body assigns to the variable and you expect the container to change, there must be an `&`. If the body only reads and the element is not a plain number, there should be `const auto&`. If the body adds or removes elements of the same container, a range loop is the wrong tool.

### Where the picture breaks

- **A librarian can see the shelf change.** A loop cannot. If you add or remove books while walking, the loop's iterator is not told, and it reads the wrong place.
- **A photocopy of a thin leaflet is free.** For an `int` the copy costs nothing, so `for (auto x : v)` is a fine choice. The picture's warning applies to big books.
- **A shelf has books in a fixed order.** An `unordered_map` has no useful order, so the loop visits entries in an order that can change between runs.
- **A librarian can go back.** Range-for goes forward only. For a backward walk use `views::reverse` or an iterator loop.

### Mistakes and misconceptions

> [!watch] Changing a copy
> `for (auto x : v) x *= 2;` doubles a copy in each round, and `{1, 2}` stays `{1, 2}`. The compiler has nothing to complain about. Write `for (auto& x : v)`. For reading large elements take `const auto&`.

> [!watch] Copying big elements
> `for (auto s : strings)` copies every string, and `for (auto row : grid)` copies every row. Use `const auto&` to read, `auto&` to change.

> [!watch] Inserting or erasing inside the loop
> A range-for saves the vector’s end iterator before the first iteration. Even with spare capacity, `push_back` invalidates that saved end. Reallocation also invalidates the current iterator. Erasing invalidates iterators at and after the erased position. To remove elements as you go, use an explicit loop with `it = v.erase(it)` and increment only when you keep an element.

> [!watch] A reference to a temporary
> `for (auto& x : makeVector())` is allowed (the temporary lives for the whole loop). But `for (auto& x : makeVector().front())` is a bug: `front()` returns a reference to an element of a temporary that is already gone. Store the result in a variable first.

> [!watch] A non-const reference to a map key
> The key in `pair<const K, V>` cannot be changed. `for (auto& [k, v] : m) k++;` does not compile. Erase and insert instead.

> [!watch] Needing an index
> Range-for has no index. Do not add a counter by hand inside the loop and forget to increment it on a `continue`. In C++20, use the init-statement form, or use an index loop.

> [!watch] Iterating a `vector<bool>` with auto&
> `for (auto& b : flags)` over a `vector<bool>` does not compile, because the elements are proxies. Use `for (auto b : flags)` or `for (bool b : flags)`, or `for (auto&& b : flags)`.

### Check yourself

**1. Predict the output.**
`vector<int> v = {1, 2, 3}; for (auto x : v) x += 10; for (auto& x : v) x += 1; for (int x : v) cout << x << ' ';`

<details class="answer">
<summary>Show answer</summary>

`2 3 4`. The first loop changes copies. The second adds 1 to each element. The third prints.

</details>

**2. Find the bug.**
A program removes every zero with `for (int x : v) if (x == 0) v.erase(find(v.begin(), v.end(), x));`. What goes wrong, and how do you fix it?

<details class="answer">
<summary>Show answer</summary>

`erase` changes the vector under the loop's iterator, so the loop's next step is undefined. Fix: `v.erase(remove(v.begin(), v.end(), 0), v.end());` or, in C++20, `erase_if(v, [](int x) { return x == 0; });`.

</details>

**3. Choose the header.**
You loop over a `map<string, vector<int>>` and want to print the size of each vector. Which header is best?

<details class="answer">
<summary>Show answer</summary>

`for (const auto& [name, list] : m)`. It binds by reference, so neither the key nor the vector is copied, and it names the two parts.

</details>

**4. True or false, with a reason.**
`for (auto& row : grid) for (auto cell : row) cell = 0;` sets every cell to 0.

<details class="answer">
<summary>Show answer</summary>

False. The outer loop refers to the real rows, but the inner loop copies each cell with `auto cell`, so the zero goes to a copy. The inner header must be `auto& cell`.

</details>

**5. Complexity.**
A grid has 1,000 rows of 1,000 numbers. What does `for (auto row : grid)` cost, compared with `for (const auto& row : grid)`?

<details class="answer">
<summary>Show answer</summary>

The copying loop copies 1,000 rows of 1,000 numbers: 10^6 numbers, 4 MB of copying plus 1,000 allocations, on top of the real work. The reference loop copies nothing.

</details>

**6. Write it.**
Write a loop that prints each element of `v` with its position, using the C++20 init-statement.

<details class="answer">
<summary>Show answer</summary>

`for (int i = 0; const auto& x : v) cout << i++ << ": " << x << '\n';`. The counter `i` is declared in the loop head and incremented once per element.

</details>

### Variants and extensions

- **Loop over a string.** `for (char c : s)` visits each character. `for (char& c : s) c = toupper(c);` changes them.
- **Loop over a braced list.** `for (int d : {1, 2, 4, 8}) ...` visits the listed numbers.
- **Neighbour directions.** `for (auto [dx, dy] : {pair{0, 1}, pair{1, 0}, pair{0, -1}, pair{-1, 0}})` is the short way to visit the four neighbours of a grid cell.
- **A loop over two containers.** There is no built-in way before C++23 (`views::zip`). Use an index loop.
- **Iterating by index.** When you must change the size, or need `i` and `i + 1`, use `for (size_t i = 0; i + 1 < v.size(); ++i)`.

### What to practise next

- **Drill 1:** write the double-loop that adds 1 to every cell of a grid, with the right reference in both headers. Then break it on purpose by deleting one `&` and see what the grid looks like.
- **Drill 2:** loop over a `map<string, int>` with `const auto& [k, v]` and print `k = v` for each entry.
- **Drill 3:** write `dropEven` with an iterator loop and with `erase_if`, and test both on `{2, 4, 6}`.

### Quick recap

- `for (auto x : v)` copies, `for (auto& x : v)` changes the element, `for (const auto& x : v)` reads without a copy.
- Read big things with `const auto&`. Change elements with `auto&`. Copy only cheap types.
- For a grid, use a reference in **both** loops. For a map, use `const auto& [key, value]`.
- Never `push_back` or `erase` inside the loop. Use `it = v.erase(it)` or `erase_if`.
- C++20 gives `for (int i = 0; auto& x : v)` and `views::iota`, `views::reverse`.
- A map entry is `pair<const Key, Value>`: the key cannot be changed.
