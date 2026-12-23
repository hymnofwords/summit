---
id: LNG-19.03
title: "Structured bindings"
level: L3
hard: false
prereqs: [LNG-19.02]
cues: ["structured bindings", "auto [a, b] = pair", "unpack a tuple", "unpack a struct", "for (auto& [k, v] : m)", "auto [it, inserted]", "tie and ignore", "name the parts of a pair", "first and second are unclear", "get<0> is unreadable", "binding to a reference", "bindings in a lambda capture", "unused binding warning", "minmax_element pair", "rank ties in a scoreboard"]
---

> [!story] Which one was .second?
> Dana is reading her own solution from last week. It has the line
>
> `if (best.second.first > cur.second.second) best = cur;`
>
> She stops. Which `second` is the cost and which is the time? She checks the declaration: `pair<int, pair<int, int>>`. After five minutes she works it out. Then she finds the same shape in two other places, and in one of them she had swapped the two `second` parts by mistake. That was the bug.
>
> The line she wanted to read was
>
> `auto [id, cost, time] = best;`
>
> and then `if (cost > curCost) ...`. Names say what the numbers mean. Structured bindings give them to you for free.

A structured binding unpacks a pair, a tuple, an array or a plain struct into separate variables with names you choose, in one line. It does not change what the program does. It changes how easy it is to read the program, and in contests that is how you avoid the silent mix-up of `first` and `second`. This section shows the forms, the one dial that matters (`auto`, `auto&`, `const auto&`, the same dial as in [[LNG-19.02]]), and the places where bindings are less magic than they look.

### The picture: a parcel with a packing slip

> [!picture] A parcel with a packing slip
> A parcel arrives with three compartments. Without a slip you must say "the first compartment", "the second compartment", "the third". The sender then attaches a slip that names each compartment: "invoice", "gift", "receipt". From then on you say "the gift", and nobody mixes up the order. The slip does not change the contents. If the slip names the compartments of the parcel on your table, a note you write on a named compartment changes the real parcel. If the slip names compartments of a photocopy, it does not.
>
> | At the post office | In C++ |
> |---|---|
> | the parcel | a pair, tuple, array or struct |
> | the three compartments | the parts: `get<0>`, `get<1>`, `get<2>` (or the members) |
> | the packing slip | `auto [invoice, gift, receipt]` |
> | looking at the real parcel | `auto& [a, b, c]`: the names refer to the original parts |
> | looking at a photocopy | `auto [a, b, c]`: the parts are copied first |
> | a slip with the wrong number of lines | a compile error: the count must match |

![A parcel with three compartments holding 7, seven and 7.5. A packing slip names them n, word and x.](img/parcel.svg)

### The idea in plain words

`auto [a, b, c] = thing;` creates three names for the three parts of `thing`.

- For a `pair`, there are two names: the `first` and the `second`.
- For a `tuple`, one name per element, in order.
- For a plain `struct`, one name per data member, in the order they are declared.
- For a C array or a `std::array`, one name per element.

The number of names must match the number of parts. You cannot skip one in the middle. If you do not need a part, name it anyway and tell the compiler that it may stay unused with `[[maybe_unused]]`, or use `tie` with `ignore` for variables that already exist.

The dial is the same as for loops. `auto [a, b] = p;` makes a **copy** of `p` first and names the copy's parts. `auto& [a, b] = p;` names the parts of `p` itself, so assigning to `a` changes `p.first`. `const auto& [a, b] = p;` names them read-only, without a copy.

### A tiny example by hand

Take `tuple<int, string, double> t = {7, "seven", 7.5};`.

- `auto [n, word, x] = t;` gives `n = 7`, `word = "seven"`, `x = 7.5`. They are copies. Changing `n` leaves `t` alone.
- `auto& [n, word, x] = t;` gives the same values, but `n = 8;` now changes `get<0>(t)` to 8.
- `pair<int,int> p = {3, 4}; auto [a, b] = p;` gives `a = 3` and `b = 4`.

The function `unpack` in the snippet below does exactly this and builds the string `"seven14!"`: `word` is "seven", `n + a + b` is 7 + 3 + 4 = 14, and `x > 7` is true, so the mark is `!`.

### The precise version

**Pairs and tuples.**

{{code: LNG-19/snippets.cpp region=sb-pair-tuple}}

**Plain structs.** A struct works if all its data members are public, and the names follow the order of the declaration. No special support is needed.

{{code: LNG-19/snippets.cpp region=sb-struct}}

The loop `for (const auto& [u, v, w] : edges)` names the three members of each `Edge` as `u`, `v` and `w`, without a copy. This is the neatest way to loop over a vector of edges.

**Writing through the bindings.** With `auto&` the names are references to the original parts.

{{code: LNG-19/snippets.cpp region=sb-ref-write}}

The first loop adds the length of each key to its count, in place. The second loop swaps the two parts of each pair in the vector. Both would silently do nothing if the declaration were `auto [..]` without the `&`.

**Results of insert and try_emplace.** `insert`, `emplace` and `try_emplace` on a map or set return a `pair<iterator, bool>`. A binding gives each half a name.

{{code: LNG-19/snippets.cpp region=sb-insert-result}}

`fresh` says whether the key was new, and `it` is an iterator to the entry, so `++it->second` works in both cases. [[LNG-18.09]] explains the three insert functions.

`tie` **for variables you already have.** A structured binding **declares** new variables. `tie` assigns to variables that already exist, and it can build a tuple of references to compare several fields at once.

{{code: LNG-19/snippets.cpp region=sb-tie}}

`lessByTwo` compares `(a1, b1)` with `(a2, b2)` as a pair, field by field, which is the quickest way to write a correct `operator<` for a struct. `minMax` unpacks the two iterators that `minmax_element` returns. `swapViaTie` swaps two variables by assigning a tuple of references.

**What bindings cannot do.** They cannot be declared `static` or `constexpr`. They cannot be used in a lambda's capture list before C++20 (GCC accepts it in C++20 mode). The number of names must equal the number of parts. A binding has no type of its own: write `decltype(name)` if you need it.

### Why it works

For a struct or a pair, the compiler creates a hidden variable `e` that holds a copy of (or a reference to) the object, and then makes each name an alias for one member of `e`: `a` for `e.first`, `b` for `e.second`. For a tuple it uses `get<0>(e)`, `get<1>(e)` and so on. The names are **not** separate variables. That is why `auto&` can change the original: the hidden `e` is a reference, and the names are aliases of its members.

So `auto [a, b] = p;` is "copy `p` into a hidden variable, then name its parts", and `auto& [a, b] = p;` is "name the parts of `p` directly". It is the same dial as `auto x = v[0]` against `auto& x = v[0]` in [[LNG-19.01]].

**Check on the tiny example.** With `auto& [n, word, x] = t;` the hidden variable refers to `t`, `n` is an alias for `get<0>(t)`, and `n = 8;` writes into `t`. With `auto [n, word, x] = t;` the hidden variable is a new tuple, and `n = 8;` writes into that tuple, leaving `t` as it was.

### What it costs

| Form | Cost |
|---|---|
| `auto [a, b] = p;` | one copy of the whole pair, even if you read only `a` |
| `auto& [a, b] = p;`, `const auto& [a, b] = p;` | nothing: aliases |
| `auto [a, b] = f();` | the return value is moved or built in place |
| `tie(a, b) = ...` | nothing extra: a tuple of references |

For small pairs of ints a copy costs less than one cache miss. For a pair holding a string or a vector, use `const auto&` when you read.

### Example problem E1: the scoreboard

> **Problem.** n teams each have a name, a number of problems solved and a penalty. Order the teams so that more solved problems come first. If solved counts are equal, the smaller penalty comes first. If both are equal, the names are in alphabetical order. Print each team as `rank name solved penalty`. The rank of a team is **1 plus the number of teams that are strictly better** (more solved, or the same solved and a smaller penalty), so teams that tie on solved and penalty share a rank.
>
> Limits: n up to 2·10^5; names are lowercase words of up to 20 letters and are all different; penalties up to 10^12.

**Plan.**
1. Store each team as a `tuple<int, long long, string>` (solved, penalty, name).
2. Sort with a lambda comparator. Inside, bind both rows with structured bindings so that the code says `sa > sb` and `pa < pb`, not `get<0>(a) > get<0>(b)`.
3. Walk the sorted list once. A row starts a new rank when it differs from the previous row in solved or penalty. The new rank is its position in the list (1-based), so ties skip numbers: 1, 2, 2, 4.
4. Penalties need `long long`.

{{code: LNG-19/scoreboard.teach.cpp region=solve}}

The comparator's two `const auto& [..]` lines are the whole idea: they turn two opaque tuples into six named values. Compare that with `get<0>(a)`, `get<1>(a)`, `get<2>(a)`: it is easy to write `get<1>` where you meant `get<0>` and the compiler will not complain.

The program was checked against a brute-force program that repeatedly picks the best remaining team and counts better teams directly for the rank, on 1,000 random small inputs and 5 hand-made inputs. The random inputs include a run where all teams have the same solved count and one with penalties near 10^12. The hand-made ones cover one team, three teams that differ only in name, ties in the middle of the list, penalties of 10^12 and 10^12 − 1, and a mix of solved counts.

**Cost.** One sort, O(n log n), and one pass.

**Contest version.** Puts the three fields into the key of a `map`, with the solved count negated so the map's ascending order is the board order. The loop unpacks the key with a binding.

{{code: LNG-19/scoreboard.contest.cpp region=snippet}}

It passed the same tests. A map keeps the rows sorted as they arrive, so no separate sort is needed. The negated count trick works because `-s` ascending is `s` descending.

### Choosing the form in a hurry

When you are short of time, use this rule. For **reading** a pair, tuple or struct, write `const auto& [a, b] = x;`. For **changing** it, write `auto& [a, b] = x;`. For a small value that you want to keep after the original changes, write `auto [a, b] = x;`. In a loop over a map, the same three choices apply to each entry.

One more habit pays off in long programs. When a pair has more than two values, or when `first` and `second` stand for different things in different places, replace it with a small struct that has named members. A structured binding then gives you the best of both: the struct documents the meaning, and the binding gives short local names.

### Where the picture breaks

- **A packing slip is printed on paper.** A binding exists only in the scope where you declare it. Outside that block the names are gone.
- **A slip names every compartment.** A binding must name **all** the parts. You cannot say "I only care about the second".
- **The sender decides the order.** For a struct the order of the names is the order of the members. If someone later reorders the members, your names silently point at different parts. Keep the order in mind when you change a struct.
- **A parcel always has a fixed number of compartments.** A `vector` is not unpackable. Bindings work on a fixed shape known at compile time.

### Mistakes and misconceptions

> [!watch] Forgetting the ampersand when you want to write
> `for (auto [name, count] : m) count++;` increments a copy. Write `auto& [name, count]`.

> [!watch] Copying a big pair
> `auto [name, list] = *it;` copies the string and the vector. Use `const auto& [name, list] = *it;` to read.

> [!watch] The wrong number of names
> `auto [a, b] = tuple(1, 2, 3);` does not compile: there are three parts and two names. For a part you do not need, give it a name such as `unused`. The number of names must fit exactly.

> [!watch] Unused names
> A binding you never use gives an "unused variable" warning in a strict build. Mark it `[[maybe_unused]]`, or use `tie` with `ignore`, or avoid the binding and use `.first`.

> [!watch] Changing the struct order
> Bindings follow the declaration order of the members. If you reorder `struct Edge { int from, to; long long cost; }`, every `auto [u, v, w] = e;` still compiles and now names the wrong fields.

> [!watch] Using a binding in a lambda in C++17
> A structured binding cannot be captured by a lambda before C++20. If your judge uses C++17, copy the value to an ordinary variable first.

> [!watch] Binding to a temporary and keeping a reference
> `const auto& [it, fresh] = m.try_emplace(k, v);` is allowed, because the temporary pair lives as long as the reference. But `auto& [..] = f();` does not compile for a temporary, so use `auto` or `const auto&`.

### Check yourself

**The update that looks permanent** A vector holds pairs (2, 7) and (3, 9). A loop uses `for (auto [id, score] : rows)` and increments score. What will a second loop print for the scores?

<details class="answer">
<summary>Show the reasoning</summary>

It prints 7 and 9. Each iteration decomposes a copy. Change the loop to `for (auto& [id, score] : rows)` and the names now refer to the stored fields, so the second loop sees 8 and 10. Printing inside the first loop would have hidden the difference.

</details>

**1. Predict the output.**
`pair<int,int> p = {1, 2}; auto [a, b] = p; a = 10; cout << p.first;` What is printed?

<details class="answer">
<summary>Show answer</summary>

1. `auto [a, b]` copies `p` first, so `a = 10` changes the copy. With `auto& [a, b]` the output would be 10.

</details>

**2. Find the bug.**
`for (auto [k, v] : m) v += 1;` is meant to add 1 to every value in `map<string,int> m`. It does nothing. Why, and what is the fix?

<details class="answer">
<summary>Show answer</summary>

The loop variable is a copy of each pair, so the addition goes to a copy. The fix is `for (auto& [k, v] : m) v += 1;`. The key stays `const`, which is fine: only `v` is written.

</details>

**3. Count the names.**
`struct P { int x, y, z; }; P p{1, 2, 3};` How do you name the three members, and what happens with `auto [a, b] = p;`?

<details class="answer">
<summary>Show answer</summary>

`auto [a, b, c] = p;` names them in the order x, y, z. With only two names, the compiler reports an error: the number of names must match the number of members.

</details>

**4. Choose the form.**
You have a `vector<tuple<int,int,int>> v` and want to print the sum of each triple without copying. Write the loop header.

<details class="answer">
<summary>Show answer</summary>

`for (const auto& [a, b, c] : v) cout << a + b + c << '\n';`. It binds by reference, names the three parts, and cannot modify the tuple.

</details>

**5. Compare tuples.**
Write `operator<` for `struct Item { int w; int h; };` so that items are ordered by `w`, then by `h`, using `tie`.

<details class="answer">
<summary>Show answer</summary>

`bool operator<(const Item& o) const { return tie(w, h) < tie(o.w, o.h); }`. `tie` builds a tuple of references and the tuple comparison is lexicographic. In C++20, `auto operator<=>(const Item&) const = default;` does the same.

</details>

**6. Spot the order trap.**
Someone changes `struct Edge { int from, to; long long cost; };` to `struct Edge { long long cost; int from, to; };`. What happens to `auto [u, v, w] = e;`?

<details class="answer">
<summary>Show answer</summary>

It still compiles, but now `u` is the cost, `v` is `from` and `w` is `to`. The names are assigned by position, so the meaning silently changes. Read every binding of a struct when its members change.

</details>

### Variants and extensions

- **Bindings in** `if` **and** `switch` **(C++17).** `if (auto [it, fresh] = s.insert(x); fresh) { ... }` declares and tests in one line.
- `std::tie` **with** `ignore`. `tie(a, ignore, c) = t;` assigns the first and third parts and skips the second.
- **Arrays.** `int arr[2] = {5, 6}; auto [lo, hi] = arr;` names the elements. Useful for `array<int,2>` returned from a function.
- **A function that returns several values.** Return a struct or a tuple and unpack it at the call: `auto [ok, value] = tryParse(s);`.
- **Comparing with** `<=>`. In C++20 a defaulted `operator<=>` lets you compare structs field by field without writing the comparison.

### What to practise next

- **Drill 1:** rewrite a loop that uses `.first` and `.second` on a `map<string, vector<int>>` with a structured binding.
- **Drill 2:** write a function that returns the minimum, maximum and sum of a vector as a tuple, and unpack it at the call site.
- **Drill 3:** write `operator<` for a struct of three fields with `tie`, then use it as a key of `set`.

### Quick recap

- `auto [a, b] = x;` names the parts of a pair, tuple, array or plain struct. The count must match.
- It is the same dial as `auto`: `auto` copies, `auto&` changes the original, `const auto&` reads without a copy.
- Use `const auto& [k, v]` for maps, and `auto& [k, v]` when you write the value.
- `insert` and `try_emplace` return a pair: `auto [it, fresh] = ...`.
- Names follow the member order of a struct, so reordering members silently changes the meaning.
- `tie(a, b) < tie(c, d)` is the shortest correct lexicographic comparison.
