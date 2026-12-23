---
id: LNG-19.04
title: "Lambdas (captures, recursive lambdas)"
level: L3
hard: false
prereqs: [LNG-19.03]
cues: ["lambda", "lambda capture", "[&] versus [=]", "mutable lambda", "recursive lambda", "lambda calling itself", "std::function recursion", "lambda as a comparator", "sort with a lambda", "decltype of a lambda", "init capture with move", "generic lambda auto parameter", "dangling reference in a lambda", "lambda in priority_queue", "dfs as a lambda"]
---

> [!story] The note left for the cleaner
> Before leaving the office, Ravi sticks a note on the door: "Add 1 to the visitor counter every time someone signs in." The cleaner reads the note each time. But which counter? Ravi wrote the note in a hurry and never said. So the cleaner makes a **fresh counter of his own** that starts at the number Ravi's counter had that morning, and adds 1 to it. At the end of the day Ravi's counter still shows 10. The cleaner's shows 13.
>
> Ravi should have written two things on the note: what to do, and **which counter**: "use the counter on my desk", or "use a copy of its starting value". A lambda in C++ is exactly such a note. The body says what to do. The **capture list** says which things from the surrounding code the note may use, and whether it gets the thing itself or a copy.

A lambda is a function you write on the spot, without a name. You pass it to `sort`, `count_if`, a `priority_queue`, a `set`, or you store it in a variable. It replaces a page of small named functions with a line next to the code that uses it. This section covers the syntax, the capture list (the only part that causes bugs), how a lambda can call itself, and what to do when a container needs the lambda's type.

### The picture: a sticky note with keys

> [!picture] A sticky note with keys
> A sticky note holds a short instruction. To carry it out, the note may need things from the place where it was written: a counter, a list, a limit. Each thing is handed over in one of two ways. You can give the note a **copy of the key** to a cabinet: the note can open its own copy of the contents, change them, and your cabinet is untouched. Or you can give it **the real key ring**: whatever the note does is done to your real cabinet. A note that is kept after you have left the office, with the key ring of a cabinet that has been taken away, points at nothing.
>
> | On the note | In C++ |
> |---|---|
> | the instruction | the lambda body |
> | the list of keys handed over | the capture list `[ ... ]` |
> | a copy of a key | capture by value: `[x]` or `[=]` |
> | the real key ring | capture by reference: `[&x]` or `[&]` |
> | the note may change its own copy | `mutable` |
> | the note kept after the office is gone | a lambda that outlives a captured local: a dangling reference |
> | the note's blank slots, filled when you use it | `auto` parameters: a generic lambda |

![Three sticky notes: capture a copy of counter, capture the real counter by reference, and a reference capture that outlives its variable. Below, a note that calls itself must be handed a copy of itself.](img/sticky.svg)

### The idea in plain words

A lambda has up to four parts: `[captures](parameters) -> return type { body }`.

- `[]` is the capture list. It names the outside variables the body may use. An empty list means none.
- `(int a, int b)` are the parameters, as for a function. They may be `auto`.
- `-> long long` is an optional return type. Without it the compiler works it out from the `return` statements.
- `{ ... }` is the body.

The capture list has these forms.

- `[x]` copies `x` into the lambda. Inside, `x` is the lambda's own copy and is read-only unless you write `mutable`.
- `[&x]` refers to `x`: the lambda works on the real variable.
- `[=]` copies every outside variable the body uses. `[&]` refers to every one of them.
- `[x = std::move(big)]` is an **init-capture**: a new name, made from any expression. It is the way to move a big object into a lambda.
- `[this]` gives access to the members of an enclosing class.

In contest code the common choice is `[&]`, because a lambda written inside `main` or a solver function is used right there and dies before the variables do.

### A tiny example by hand

A program defined two lambdas on one counter that starts at 10 and called them in a fixed order. This is what it printed.

{{trace: LNG-19/lambda-capture.trace.md}}

Read the table row by row. `byValue` has a private copy that starts at 10. Its first call returns 11 and the second returns 12: the copy **remembers** between calls (that is what `mutable` allows). The counter outside stays at 10 the whole time. Then `byRef` is called. It works on the real counter, so the result is 11 and the outside counter becomes 11. The next `byValue` returns 13: its private copy was at 12 and does not know the real counter moved. The last `byRef` returns 12.

### The precise version

**A lambda for a comparator.** The most common use:

{{code: LNG-19/snippets.cpp region=lam-sort}}

The lambda takes both strings by `const&` and compares their lengths first. Only equal lengths reach the text comparison. This is the lexicographic order of the pair (length, text), so it is a strict weak order. Using a strict symbol alone would not prove transitivity [[LNG-18.05]].

**By value, by reference, and mutable.** The function below reproduces the table above.

{{code: LNG-19/snippets.cpp region=lam-capture}}

`byValue` returns 11 on its first call and 12 on its second, so `a` ends at 12. `byRef` returns 11 and leaves the outside counter at 11.

**Calling itself.** A lambda has no name inside its own body, so `fact(k - 1)` does not work in `auto fact = [](int k) { ... fact(k - 1) ... };`: the variable `fact` is not yet declared. There are two standard remedies.

{{code: LNG-19/snippets.cpp region=lam-recursive}}

In the first version, call `fact(fact, n)`. Its `auto&& self` parameter receives the lambda itself, so a recursive step can call `self(self, k - 1)`. In the second version, the lambda calls the named `std::function` wrapper as `go(k - 1)`. Both forms work in C++20. In C++23 an explicit object parameter can name the closure inside the lambda without requiring the caller to pass it twice.

**Capturing by move.** An init-capture creates a new variable inside the lambda from any expression. It is the way to hand over a big object without copying it.

{{code: LNG-19/snippets.cpp region=lam-init-capture}}

After the capture, the original `big` is empty (it was moved from), and the lambda owns the numbers. C++11 lambdas could not do this, which is why Meyers has an item on it [[book:EMC:241|(pp. 224–229)]].

**Generic lambdas.** If a parameter is `auto`, the lambda works for any type, like a template.

{{code: LNG-19/snippets.cpp region=lam-generic}}

`twice(21)` is 42, `twice(string("ab"))` is `"abab"`, and `twice(1.5)` is 3.0. The compiler writes one version for each type you call it with.

**A lambda as a container's comparator.** The type of a lambda has no name, so a template that needs the type uses `decltype`, and the object is passed to the constructor.

{{code: LNG-19/snippets.cpp region=lam-pq}}

The lambda says `a.size() > b.size()`, which puts the **shorter** string on top, so the function returns the smallest length. The same pattern works for `set`, `map` and `priority_queue`.

**Returning a lambda.** A lambda that captures by reference must not outlive the variable.

{{code: LNG-19/snippets.cpp region=lam-dangling}}

`makeCounter` captures `start` **by value** and is `mutable`, so each returned counter owns its own number. Writing `[&start]` would capture the parameter of a function that has already returned, and the next call would read a dead variable. Meyers's advice is the same: avoid default capture modes and be explicit about what you capture [[book:EMC:233|(pp. 216–224)]].

### Why it works

The compiler turns a lambda into a small anonymous class. The captured variables become its data members, and the body becomes `operator()`, a function that can be called with `f(args)`. For `[counter]() mutable { return ++counter; }` the class holds one `int` member, `counter`, and its `operator()` is not `const`, which is what `mutable` changes. For `[&counter]` the class holds a **reference** to the outside `counter`.

That explains every rule in this section.

- A copy capture makes a copy once, **when the lambda is created**. Later changes outside do not reach it. That is why `byValue` kept 12 while the real counter moved on.
- A lambda with no captures behaves like a plain function: it may be converted to a function pointer.
- Every lambda expression makes a **different** class, so every lambda has its own unique type. Two lambdas with the same text have different types. That is why you need `auto` or `decltype` to name one.
- A reference capture stores an address. If the variable dies, the address is dangling.

**Check on the tiny example.** `byValue` is an object with an `int` member that starts at 10. Call 1 makes it 11. Call 2 makes it 12. The outside variable is a different object, so it stayed at 10. `byRef` holds a reference to the outside variable, so its calls change it: 11, then (after a `byValue` that does not touch it) 12.

### What it costs

| Use | Cost |
|---|---|
| a lambda passed to `sort` or `count_if` | the compiler can often inline the comparison or test |
| capture by value of an `int` | one `int` copy when the lambda is made |
| capture by value of a `vector` | one full copy when the lambda is made: use a reference or a move |
| `std::function` | constructing the wrapper can allocate storage, and calls can involve indirect dispatch |
| self-passing recursive lambda | the callable type is known, but recursive calls may still use stack frames |

Type erasure in `std::function` may add an indirect call at each recursive step. Whether that cost matters depends on the compiler and the work inside the call. A self-passing lambda keeps the callable type visible to the optimiser. Neither form reduces the maximum recursion depth.

### Example problem E1: permutations with no neighbours one apart

> **Problem.** Consider the permutations of 1, 2, …, n in which no two neighbouring numbers differ by exactly 1. For example, for n = 4 the permutation 2 4 1 3 is allowed, and 1 2 3 4 is not. Print how many such permutations there are, and the k-th of them in lexicographic order, or `none` if there are fewer than k.
>
> Limits: n up to 9, k up to 10^18.

**Plan.**
1. Build a permutation one position at a time, trying the numbers 1, 2, … n in increasing order. A number may be used if it is not yet used and does not differ by exactly 1 from the previous number.
2. Because each position tries the numbers in increasing order, complete permutations are reached in lexicographic order. Count them as they appear. When the counter reaches k, copy the current permutation.
3. The search is recursive, and it needs the variables `cur`, `used`, `count` and the answer. A recursive lambda that captures them by reference keeps all of that in one function.
4. The closure type of an `auto` variable is still being deduced in its initialiser. Passing the lambda as an argument lets the body recurse through that parameter.

{{code: LNG-19/nobump.teach.cpp region=solve}}

The capture `[&]` gives the lambda the real `cur`, `used` and `ans`. The parameter `auto&& self` receives the lambda, and the line `self(self)` is the recursive call. The first call is `dfs(dfs)`. Each level pushes one number and pops it again after the recursive call returns, so `cur` and `used` are restored for the next try.

The program was checked against a brute-force program that goes through all n! permutations with `next_permutation` and tests the rule, on 1,000 random small inputs and 10 hand-made inputs. The random inputs used n from 1 to 8, small k, and k near 10^18. The hand-made inputs cover n = 1, n = 2 (no valid permutation), n = 3, n = 4 (two valid permutations: 2 4 1 3 and 3 1 4 2), k beyond the count, n = 8 with k = 1, and k = 10^18.

**Cost.** The search visits at most the prefixes of valid permutations, fewer than n · n! nodes: about 3 million for n = 9, fine.

**Contest version.** Uses `std::function`, which has a name, and a bitmask for the used set.

{{code: LNG-19/nobump.contest.cpp region=snippet}}

It passed the same tests. `function<void()> go = [&]() { ... go(); ... };` works because `go` is declared before the lambda body runs.

### Where the picture breaks

- **A note is read by one person at a time.** A lambda may be called many times from many places, and each call sees the captured values as they are **now** (for references) or as they were when the lambda was made (for copies).
- **A copy of a key is small.** Capturing a `vector` by value copies the whole vector. A picture with a thick folder would be more honest.
- **A note carries no memory of its own.** A mutable lambda does: the copy keeps its state between calls.
- **The note and the cabinet are in the same office.** For a lambda returned from a function, the office may be gone. The picture shows the danger only if you remember to ask where the keys point.

### Mistakes and misconceptions

> [!watch] Expecting a value capture to see later changes
> `[x]` takes the value of `x` **when the lambda is created**. Change `x` afterwards and the lambda still has the old number.

> [!watch] Changing a by-value capture without mutable
> `[x]() { x++; }` does not compile: the captured copy is `const`. Write `mutable` if the lambda should keep its own changing copy.

> [!watch] A lambda that outlives its variables
> `auto make() { int k = 5; return [&] { return k; }; }`: after the return `k` is gone, and the call reads foreign memory. Often it still shows 5, which makes it worse. Capture by value: `[k]`.

> [!watch] Naming the lambda inside itself
> `auto f = [](int k) { return k ? k * f(k - 1) : 1; };` does not compile. Pass `self`, or use `std::function`.

> [!watch] Forgetting the lambda in the constructor
> A captureless lambda can be default-constructed starting in C++20. A comparator that captures state still needs an instance. Initialising the queue with `priority_queue<int, vector<int>, decltype(cmp)> pq(cmp);` supplies that instance explicitly.

> [!watch] A comparator with <= or >=
> A lambda used as a comparator must be a strict ordering. `a.size() >= b.size()` can crash a sort. Use `<` or `>`.

> [!watch] Capturing a big object by value in a loop
> `[=]` copies every variable the body uses, every time the lambda is made. In a loop of 10^5 iterations, a copied vector is 10^5 copies. Capture by reference with `[&]`.

> [!watch] std::function in a hot recursion
> A `function<void(int)>` for a recursion that runs 10^7 times costs an indirect call each time. Use the self-passing form for the deepest loops.

### Check yourself

**1. Predict the output.**
`int c = 5; auto f = [c]() mutable { return ++c; }; cout << f() << f() << c;` What is printed?

<details class="answer">
<summary>Show answer</summary>

`675`. The first call returns 6 and the second returns 7 (the copy remembers). The outside `c` is still 5.

</details>

**2. Find the bug.**
`auto g = [&]() { return n * 2; }; return g;` in a function with a local `n`. What is wrong?

<details class="answer">
<summary>Show answer</summary>

The lambda holds a reference to `n`, and `n` dies when the function returns. Calling the returned lambda reads a dead variable. Capture by value instead: `[n]() { return n * 2; }`.

</details>

**3. Why does this not compile?**
`auto fib = [](int k) { return k < 2 ? k : fib(k - 1) + fib(k - 2); };`

<details class="answer">
<summary>Show answer</summary>

Inside the body the name `fib` is not yet declared, because a variable is declared only after its initialiser. Fix: `auto fib = [](auto&& self, int k) -> long long { return k < 2 ? k : self(self, k - 1) + self(self, k - 2); };` called as `fib(fib, 10)`, or use `function<long long(int)>`.

</details>

**4. Choose the capture.**
A lambda inside `main` filters a vector using a threshold `t` that never changes, and a vector `names` that is big. How do you capture them?

<details class="answer">
<summary>Show answer</summary>

`[t, &names]` or `[&]`. Capture the number by value (cheap) and the big vector by reference (no copy). The lambda is used right there, so the reference cannot dangle.

</details>

**5. Complexity.**
A depth-first search with a `std::function` recursion makes 5·10^6 calls. Why can that be slower than the same search written as a plain function, and what is the cheaper form?

<details class="answer">
<summary>Show answer</summary>

Over five million calls, even a small dispatch cost can add up. A `std::function` wrapper may call its target indirectly and can allocate storage for a large capture. A generic lambda taking `auto&& self` and calling `self(self, v)` keeps the concrete type visible. This can help optimisation but does not guarantee inlining.

</details>

**6. Predict.**
`vector<int> v = {5, 1, 4}; sort(v.begin(), v.end(), [](int a, int b) { return a > b; });` What is `v`?

<details class="answer">
<summary>Show answer</summary>

`5 4 1`. The lambda says "a goes before b when a is larger", so the order is descending.

</details>

### Variants and extensions

- **Immediately invoked lambda.** `const int k = [&]{ int s = 0; for (int x : v) s += x; return s; }();` makes a `const` from a block of code.
- **Lambdas in** `partition_point` **and** `lower_bound`. A lambda gives a monotone predicate for binary search on the answer ([[SRC-05]]).
- **Generic lambda with constraints.** `[](integral auto x) { ... }` accepts only integer types ([[LNG-19.05]]).
- `std::bind`. Older code builds callbacks with `bind`. Lambdas are clearer in nearly every case [[book:EMC:249|(pp. 232–240)]].
- **Capture of** `this`. In a member function `[this]` or `[=]` gives access to members. C++20 deprecates the implicit `this` capture by `[=]`.

### What to practise next

- **Drill 1:** write a lambda that sorts pairs by the second element descending, then by the first ascending, and test it on five pairs.
- **Drill 2:** write the three kinds of capture (`[x]`, `[&x]`, `[x]() mutable`) on one counter and write down the expected output before running.
- **Drill 3:** write a recursive depth computation on a tree stored in a vector of children with a self-passing lambda, and run it on a path of 10 nodes.

### Quick recap

- A lambda is `[captures](params) -> type { body }`. The capture list says which outside variables it may use.
- `[x]` copies once, when the lambda is made. `[&x]` refers to the real variable. `mutable` lets a copy change.
- For a recursive lambda, pass the closure as `self` or declare a suitably typed `std::function` before assigning the lambda.
- Use `decltype(cmp)` to give a container a lambda comparator, and pass the lambda to the constructor.
- Never keep a lambda that captures a local by reference after the function returns.
- `auto` parameters make a lambda generic.
