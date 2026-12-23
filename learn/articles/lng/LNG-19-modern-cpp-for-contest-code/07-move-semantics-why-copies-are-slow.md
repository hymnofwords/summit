---
id: LNG-19.07
title: "Move semantics (why copies are slow)"
level: L3
hard: false
prereqs: [LNG-19.06]
cues: ["std::move", "move semantics", "copy versus move", "pass by value and move", "return a vector", "copy elision", "rvalue reference", "moved-from object", "noexcept move", "push_back(std::move(x))", "emplace_back", "swap is cheap", "vector copy is O(n)", "pass by const reference", "why is my solution slow because of copies"]
---

> [!story] Two ways to give someone a flat
> Mia has a flat full of furniture and wants her cousin to have an identical one. She can **build a second flat**: buy a copy of every chair, every shelf, every lamp. This takes weeks and costs ten times as much as the cousin expected. Or she can **hand over the keys**. Handing over takes ten seconds. The furniture stays where it is, and the flat now belongs to the cousin. Mia has no flat, but she planned on moving anyway.
>
> The two ways give the cousin the same flat. The difference is time, and a condition: handing over the keys is only fair when Mia no longer needs the flat.

A `vector<int>` of a million numbers is such a flat. Copying it means allocating a new block and copying a million numbers. **Moving** it means passing three pointers. Contest programs that are "correct but slow" often copy a vector or a string where a move or a reference would do. This section shows where copies hide (function arguments, `push_back`, returns, `swap`), how `std::move` hands over the keys, and what state the old owner is left in.

### The picture: handing over the keys

> [!picture] Handing over the keys
> A flat has furniture inside and a set of keys. A **copy** builds a second flat with identical furniture: the cost grows with the number of items. A **move** gives the cousin the keys: the cost is the same for a tiny flat and for a huge one. After the hand-over, the first owner has an empty hand. They may later be given a new flat, but they must not walk in and expect the old furniture.
>
> | In the story | In C++ |
> |---|---|
> | the flat and its furniture | the object's data on the heap, such as a vector's elements |
> | the keys | the pointers inside the object |
> | building a second flat | copy: `vector b = a;` costs O(n) |
> | handing over the keys | move: `vector c = std::move(a);` costs O(1) |
> | the first owner after the hand-over | a moved-from object: valid, with contents that can be unspecified |
> | "I am finished with it, you may take it" | `std::move(a)` |
> | a cousin whose flat is built to order | a temporary: moved, or built in place with no copy at all |

![Left: a copy builds a second flat and costs a step per item. Right: a move hands over the keys, three pointers, and the old flat is left empty.](img/flat.svg)

### The idea in plain words

Every standard container owns data on the heap and keeps a few pointers to it (a start, an end, a capacity). Two operations create a new object from an old one:

- **Copy**: allocate new memory, copy every element. After it, both objects own separate data. Cost: proportional to the size.
- **Move construction of a vector.** The ordinary move constructor takes over the existing storage in constant time. For a different type, moving may require work for each member. A fixed-size array, for example, stores its elements inside the object.

`std::move(x)` changes how the expression is treated when choosing an overload. It permits a receiving operation to take resources from `x`. Writing `std::move(x)` alone leaves the object untouched.

Three habits cover nearly all contest code.

1. **Pass big objects by** `const&` when the function only reads them. No copy, no move.
2. **Return big objects by value.** The compiler builds the result directly in the caller's variable (copy elision), or moves it. Never write `return std::move(local);`: it prevents the compiler from eliding the copy.
3. **Add** `std::move` **where an object is handed over for good**: into a container, into a lambda capture, into a member.

### A tiny example by hand

A program counted copies and moves on a class `Heavy` that records every call to its copy and move constructors.

{{trace: LNG-19/moves.trace.md}}

Read it row by row.

- `Heavy b = a;` makes **1 copy**. With `std::move(a)` it makes **1 move** and no copy.
- `swap(a, b)` makes **3 moves** and no copies: a temporary takes `a`, `a` takes `b`, `b` takes the temporary.
- Returning from a function makes **0 copies and 0 moves**. The result is built straight in the caller.
- `push_back(a)` copies. `push_back(std::move(a))` moves.
- Four `emplace_back` calls, with the vector growing at sizes 1, 2 and 4, give **3 moves**: each growth moves the old elements into the new block. If the move constructor is **not** `noexcept`, the vector copies them instead: 3 copies and no moves.
- Copying a vector of 5 elements copies 5 objects. Moving the vector copies nothing and moves no element: it takes the pointer.

### The precise version

**Copy, move, swap, return.**

{{code: LNG-19/snippets.cpp region=mv-swap-return}}

`makeBig` returns a local vector, and the caller gets it without a copy. `b = a` copies 1000 numbers. `c = std::move(a)` takes the buffer, so `a` is left with size 0. `swap(b, c)` swaps the pointers and copies no number. The function returns 1: `a` is empty, and both `b` and `c` still own 1000 numbers.

**noexcept moves.** When a vector grows, it allocates a larger block and moves the old elements across. If the move constructor might throw, the vector must keep the old block intact in case of failure, so it **copies** instead. A move constructor that cannot throw must say so.

{{code: LNG-19/snippets.cpp region=mv-noexcept}}

Here the struct `Buffer` writes `noexcept` on both moves. The `static_assert` checks that `Buffer` really is nothrow-movable. For a struct made only of standard members (vectors, strings, ints) you need none of this: the compiler writes correct, `noexcept` moves for you. Write them by hand only when you have a user-defined copy constructor or destructor.

**Take by value, then move.** A function that stores its argument can take it **by value** and move it into place.

{{code: LNG-19/snippets.cpp region=mv-by-value}}

Track how the by-value parameter `title` is created. With `lib.add(s)` it is copied from `s`. With `lib.add(std::move(s))` it is moved from `s`. With `lib.add("title")` it is constructed directly from the literal. In all three cases `push_back(std::move(title))` then moves the parameter into the vector. The second call therefore has **two** moves, apart from any relocation of existing entries.

**After a move.** The old object is valid but its contents are unspecified.

{{code: LNG-19/snippets.cpp region=mv-moved-from}}

The move gives `t` the original 100 characters. Assigning `s = "fresh"` gives `s` a known size of 5, so the function returns 105. Before that assignment, `s.empty()` would be a valid question with no promised answer. Accessing `s.front()` would require checking that the string is nonempty.

**Where copies hide.**

- `void f(vector<int> v)` copies the argument on every call. Use `const vector<int>&`.
- `for (auto row : grid)` copies each row ([[LNG-19.02]]).
- `v.push_back(x)` copies `x`. `v.push_back(std::move(x))` moves it, if you are done with `x`.
- `auto y = x;` copies.
- `vector<vector<int>> g2 = g;` copies every row.
- A lambda capturing `[=]` copies everything it touches ([[LNG-19.04]]).

**What a move cannot do for you.** `int`, `long long`, `double`, and an array of them have no heap data, so "moving" them is copying. The move pays off for `vector`, `string`, `map`, `set`, and any struct that contains them.

### Why it works

A `vector<int>` is three pointers: `begin`, `end` and `end_of_storage`. The copy constructor allocates a new block and copies the elements. The **move constructor** copies the three pointers and sets the old ones to null.

C++ chooses between the two by **overload resolution**: a function can have a version that takes `const T&` (copy) and one that takes `T&&` (move). A `T&&` accepts only temporaries and objects marked with `std::move`. A named variable is not a temporary, so the compiler never moves from it unless you say so. The compiler does move from the returned local variable and from temporaries by itself, because it knows they are about to die [[book:TOUR:OEBPS/xhtml/ch06.xhtml|(Tour of C++, §6.2.2)]].

**Check on the tiny example.** `Heavy b = std::move(a)` selects the move constructor, which takes the pointer and empties `a`: 1 move. `swap` uses three moves, which for a vector is nine pointer copies, and for a vector of a million numbers still touches no element.

### What it costs

| Operation | Cost |
|---|---|
| copy a `vector<int>` of n numbers | O(n), plus one allocation |
| ordinary move construction of a `vector<int>` | O(1) |
| copy a `string` of length L | O(L) (short strings may be stored inside the object, with no allocation) |
| ordinary move construction of a `string` | O(1), including a bounded copy for inline storage |
| `swap` of two vectors | O(1) |
| return a vector by value | O(1) |
| grow a vector from size n | O(n) moves, or O(n) copies if the move is not `noexcept` |

For a vector of n = 10^6 numbers, a copy moves 4 MB. A loop that copies such a vector 1000 times copies 4 GB and takes seconds. A move or a reference removes all of it.

### Example problem E1: group the words by length

> **Problem.** You get n words. Print them grouped by length, shortest group first. Inside a group keep the input order.
>
> Limits: n up to 2·10^5, each word up to 60 letters.

**Plan.**
1. Find the longest length, and make one bucket (a `vector<string>`) for each length 0 to the longest.
2. Go through the words in order and **move** each into the bucket of its length. A copy would duplicate every string; a move hands over its buffer. This keeps the order within a group.
3. Read the buckets from the shortest and move each word into the result vector.
4. Return the result by value.

{{code: LNG-19/bylength.teach.cpp region=solve}}

The function takes `words` **by value**. Called as `groupByLength(std::move(words))`, the caller's vector is moved in, so no string is copied. Each `bucket[w.size()].push_back(std::move(w))` takes the string's buffer, which leaves `w` empty and unused. The last line, `return result;`, hands the vector back without a copy.

The program was checked against a brute-force program that prints the words length by length with a double loop, on 1,000 random small inputs and 5 hand-made inputs. The random inputs have 1 to 12 words of 1 to 6 letters over a three-letter alphabet, so many words repeat and many have equal lengths. The hand-made inputs cover a single word, three one-letter words in input order, mixed lengths with equal lengths in input order, a word of 32 letters between short ones, and two equal words.

**Cost.** O(n + L) moves and one pass over the buckets, where L is the longest length. No string is copied.

**Contest version.** `stable_sort` with a lambda on the length. It does the same thing in fewer lines, and it too moves the strings around rather than copying them.

{{code: LNG-19/bylength.contest.cpp region=snippet}}

It passed the same tests. `stable_sort` keeps the input order for equal lengths, which is what the problem needs. The bucket version is O(n) after reading; the sort is O(n log n), which for 2·10^5 words is no concern.

### Where the picture breaks

- **A flat is moved once.** A moved-from object can be given a new flat: assign to it and it works as new. The picture shows only the empty hand.
- **Furniture is bulky; keys are not.** A small object with no heap data (an `int`, a short string) is cheaper to copy than to move. The picture suggests that a move is always better, and for tiny types it does not matter.
- **Handing over keys is something one person decides.** `std::move` is a promise **you** make. If you break it by using the object again, the compiler does not stop you.
- **A flat cannot be handed over by accident.** A move may happen without a `std::move` in your code: returning a local, or passing a temporary. This is the reason `return std::move(x);` is not needed.

### Mistakes and misconceptions

> [!watch] Reading a moved-from object
> After `auto t = std::move(s);`, the source string is valid but its contents are unspecified. You may inspect its size, assign a new value or destroy it. Never assume it still has a first character.

> [!watch] Writing `return std::move(v);`
> It looks as if it saved a copy. In fact the compiler would have built `v` directly in its destination, without moving anything, and your line forbids this. Write `return v;`.

> [!watch] Passing a big object by value to a read-only function
> `int sum(vector<int> v)` copies the vector on every call. Use `const vector<int>&`.

> [!watch] std::move on a const object
> For a const string, `std::move` gives a `const string&&`. The usual move constructor takes `string&&`, so constructing another string copies instead. For a move-only type the same attempt can fail to compile.

> [!watch] A move constructor that is not noexcept
> `vector` copies instead of moving when it grows, if the move might throw. Mark hand-written moves `noexcept`, or let the compiler write them.

> [!watch] Moving plain numbers
> `int b = std::move(a);` copies the number, and `a` keeps its value. A move pays off only for objects that own memory, such as `vector` and `string`: there a pointer is handed over instead of a million elements. On an `int` it only makes the line harder to read.

> [!watch] Moving something you need again inside a loop
> `for (...) { f(std::move(v)); }` empties `v` in the first round. Move only when this is the last use.

### Check yourself

**1. Predict.**
`vector<int> a(1000, 1); vector<int> b = std::move(a); cout << a.size() << ' ' << b.size();` What is printed?

<details class="answer">
<summary>Show answer</summary>

`0 1000`. The move gave the buffer to `b` and left `a` empty. The empty `a` is the usual outcome, and the standard only guarantees that it is a valid vector.

</details>

**2. Find the slow line.**
`long long total(vector<int> v) { ... }` is called 10^5 times with a vector of 10^5 numbers. What is the cost and the fix?

<details class="answer">
<summary>Show answer</summary>

Each call copies 10^5 numbers: 10^10 copies in all, which is far too slow. Change the parameter to `const vector<int>& v`. The call then costs nothing for the argument.

</details>

**3. True or false, with a reason.**
`vector<string> w = ...; vector<string> u = w;` is as fast as `vector<string> u = std::move(w);`.

<details class="answer">
<summary>Show answer</summary>

False as a complexity claim. For `n` strings containing `L` characters in total, copying takes `O(n + L)` time. Even empty strings have objects to copy. Ordinary vector move construction transfers the existing storage in `O(1)` time.

</details>

**4. Choose.**
A function builds a vector of results and returns it. Which return statement is right: `return res;` or `return std::move(res);`?

<details class="answer">
<summary>Show answer</summary>

`return res;`. The compiler builds `res` in the caller's variable, or moves it. `std::move` would prevent that optimisation.

</details>

**5. Complexity.**
You `push_back` n strings, each of length L, into a vector that grows by doubling. How many strings are copied, and how many if the strings are moved on growth?

<details class="answer">
<summary>Show answer</summary>

Count relocations separately from inserting the new strings. Starting with capacity 1 and doubling to final capacity `C`, growth relocates `1 + 2 + … + C/2 = C − 1` strings. For eight insertions that is seven relocations. Copying them costs `O(n(L + 1))`. Moving them costs `O(n)` because each ordinary string move takes constant time. In either case, inserting an lvalue with `push_back(s)` also copies each incoming string once.

</details>

**6. Spot the bug.**
`string s = "hello"; vector<string> v; v.push_back(std::move(s)); cout << s.size();` What does this print, and is it safe to rely on?

<details class="answer">
<summary>Show answer</summary>

Usually 0, but it is not guaranteed: `s` is in a valid but unspecified state. The program is not wrong, but relying on the value is. Assign a new value to `s` before using it.

</details>

### Variants and extensions

- `emplace_back`. Builds the element in place from constructor arguments: `v.emplace_back("abc")`. It saves one move compared with `push_back(string("abc"))` ([[LNG-18.09]]).
- `std::exchange`. `old = exchange(x, newValue)` returns the old value and sets a new one, a tidy way to write a move constructor.
- `swap` **and the swap trick.** `vector<int>().swap(v)` frees a vector's memory by swapping it with an empty one. `v.clear()` keeps the capacity; `v.shrink_to_fit()` is a request.
- **Rule of zero.** If a struct has only standard members, write no copy or move operations. The compiler's versions are correct.
- `std::move` **on a range (algorithm).** `std::move(first, last, out)` moves a range of elements, an algorithm with the same name.

### What to practise next

- **Drill 1:** write a class with a vector member and print a message in the copy and move constructors. Predict the count of each for five statements, then run it.
- **Drill 2:** change every `vector<int>` parameter in an old solution that is only read to `const vector<int>&` and compare the running time.
- **Drill 3:** time `vector<vector<int>> b = a;` against `b = std::move(a);` for a 1000 by 1000 grid.

### Quick recap

- A vector copy duplicates the elements. Its ordinary move constructor transfers the storage in constant time. Check the type and operation before assuming that cost elsewhere.
- `std::move(x)` is a label that allows a move. It moves nothing itself.
- Pass big objects by `const&`. Return them by value. Never `return std::move(local);`.
- A moved-from standard string remains valid. Check any preconditions before using it, or assign a known value first.
- Hand-written moves must be `noexcept`, or vectors will copy on growth.
- Moving an `int` or a `double` is a copy: it only pays off for objects with heap data.
