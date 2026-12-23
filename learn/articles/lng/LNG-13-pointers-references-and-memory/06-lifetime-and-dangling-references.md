---
id: LNG-13.06
title: "Lifetime and dangling references"
level: L1
hard: false
prereqs: [LNG-13.03, LNG-10.02]
cues: ["lifetime and dangling references", "dangling pointer", "dangling reference", "push_back invalidates", "iterator invalidation", "use after free", "returning a reference to a local", "reallocation", "string_view dangling"]
---

### It worked yesterday

A program keeps a reference to the first player of a vector, adds a new player, and then gives the first player one point. On the sample it works. On your machine it works for a week. On the judge it prints a wrong total.

Nothing in the line `first.points += 1;` looks wrong. The problem is one line earlier. Adding a player made the vector move to a bigger block. The reference `first` still names the old place, and nobody lives there any more.

A pointer or reference whose object is gone is called **dangling**. The compiler often cannot see it, and the result is not a clean error. It may work by accident, print rubbish, or crash somewhere else. So the best protection is to know the few situations where it happens. This section lists them and gives one habit that avoids nearly all of them.

> [!picture]
> **Everyday picture: a hotel key card after check-out.** You stay in room 12 and your card opens it. After check-out you still have the card in your pocket. The card looks the same as before. The room may be empty, or somebody else may have moved in. Using the card now is a mistake, whatever happens at the door.
>
> | At the hotel | In C++ |
> |---|---|
> | The guest's stay, from check-in to check-out | The lifetime of an object |
> | The key card with "12" on it | A pointer or reference to the object |
> | Keeping the card after check-out | A dangling pointer or reference |
> | The room still looks as you left it | The old bits are still there: it "works" |
> | A new guest has moved in | The memory holds another variable |
> | The whole hotel moves to a larger building | A vector grows and moves its elements |
> | Asking the reception for "the guest named Kim" | Using an index: it is looked up fresh each time |

![Before push_back the reference first names a at index 0. After it, the elements are in a new block and first still names the freed one](img/dangling.svg)

### The idea in plain words

Every object has a beginning and an end. Between them it is alive. An address is only useful during that time.

C++ does not connect the two. When an object ends, pointers to it are not changed, not cleared and not reported. They keep the old number. It is your task to make sure that nothing uses them.

### The precise version

The **lifetime** of an object is the time from the end of its initialisation to its destruction. It depends on where the object lives:

| Object | Its life ends |
|---|---|
| Local variable | at the closing brace of its block |
| Function parameter | when the function returns |
| Global or `static` variable | when the program ends |
| Object made with `new` | at `delete` |
| Element of a vector | when it is removed, or when the vector moves, clears or is destroyed |
| Temporary value, such as `a + b` | usually at the end of the full statement |

Using an object outside its lifetime is **undefined behaviour**. The language makes no promise about what happens. "It printed the right number" is one of the possible outcomes, and it is the most dangerous one.

Scope and lifetime are different things. Scope is where a *name* can be used ([[LNG-09.03]]). Lifetime is when the *object* exists. A dangling reference is a name that is still in scope, for an object that is no longer alive.

### Example 1: returning the address of a local variable

{{code: LNG-13/dangling-pointer.cpp}}

The variable `best` ends when `pickBest` returns. The function hands out a key card for a room that is being cleared at that moment. This is the one case that the compiler usually catches:

{{code: LNG-13/dangling-pointer.diag.md}}

The program still compiles. It is only a warning, so read your warnings. The same mistake with a reference in place of a pointer appears in [[LNG-09.03]].

The repair is to return the value, not its address: `int pickBest(int a, int b)`. Returning large objects by value is fine too:

{{code: LNG-13/snippets.cpp region=return-value}}

The caller receives the vector itself, and its elements are not copied one by one. There is no need to be clever with references here.

### Example 2: the vector that moved

This is the most common case in contests, because it looks so innocent.

{{code: LNG-13/moved.cpp}}

{{code: LNG-13/moved.run.md}}

The vector had room for four elements and held four. The fifth did not fit. So the vector requested a larger block, moved all elements there and gave the old block back. From that moment, `first` dangles.

Look at `size()` and `capacity()` before an append. If they are equal, the new element needs a larger buffer. If there is a spare slot, existing elements stay put. One thing changes in **both** cases. The old `end()` marked the gap after the last element. That gap is now occupied, so the old iterator is invalid.

> [!why]
> **Why the vector has to move at all.** Elements of a vector must stand side by side, because `a[i]` is computed as start plus `i` times the width ([[LNG-13.01]]). Suppose the block is full and a fifth element arrives. It must go directly behind the fourth. But the bytes there may already belong to something else, since the heap gives neighbouring space to other requests. The vector cannot push that other block aside. The only general solution is a new, larger block somewhere else, followed by moving every element. The addresses of all elements change, so every stored address becomes wrong. Doubling the size each time keeps the average cost per `push_back` constant, as [[LNG-10.02]] shows.

### The habit: keep indices, not references

An index says *which* element, not *where* it is. Each time you write `a[i]`, the vector works out the current place. So an index survives every move.

{{code: LNG-13/snippets.cpp region=index-not-reference}}

Read it line by line. The value is copied into `x` before the vector changes. After the `push_back`, the code indexes again. At no moment is an address kept across the change.

The risky version of the same function starts with `int& r = a[i];` and uses `r` after the `push_back`. It compiles without a warning and passes many tests.

### What invalidates what

Here is the table for the containers you use most. "Dead" means: do not use it again.

| Operation | References and iterators into the container |
|---|---|
| `v.push_back(x)` | all if the buffer moves. With spare capacity, existing elements stay valid but the old `end()` does not |
| `v.reserve(n)` | all if capacity grows, otherwise none |
| `v.resize(n)` | all on reallocation. Otherwise references to removed elements die, and the old `end()` dies if the size changes |
| `v.erase(it)` | everything from that position to the end is dead |
| `v.clear()` | all dead |
| `v.pop_back()` | those to the last element and the old `end()` |
| `s.insert(x)`, `m[k] = …` on `set`, `map` | all stay valid |
| `s.erase(it)` on `set`, `map` | only those to the erased element |
| `d.push_back(x)` on a deque | iterators are dead, references stay valid |
| `u.insert(x)` on `unordered_map` | iterators may be dead, references stay valid |

You do not need to learn all of it. Two lines matter most. A vector may kill everything when it grows. A `set` or `map` keeps its elements in place until you erase them.

### Example 3: erasing inside a loop

Remove all negative numbers from a vector. A first attempt loops with an iterator and calls `v.erase(it)`, then `++it`. After the erase, `it` is dead, so the `++it` is already undefined. Even when it seems to work, it skips the element that moved into the gap.

`erase` returns an iterator to the element after the removed one, so this version is correct:

```text
for (auto it = v.begin(); it != v.end(); )
    if (*it < 0) it = v.erase(it);
    else ++it;
```

It is still slow. Each erase shifts everything behind it, so the total is `O(n²)` in the worst case. The good solution needs no iterators at all: `erase_if(v, [](int x) { return x < 0; });` does it in one `O(n)` pass.

### Adding to a container while walking over it

The range loop `for (int x : v)` uses hidden iterators. If the body calls `v.push_back(...)`, those iterators may die. The loop then reads freed memory.

If you really want to visit elements that are added during the loop, use an index and read the size every time: `for (size_t i = 0; i < v.size(); ++i)`. Inside the body, copy `v[i]` into a variable before you push.

### Example problem: a growing family tree

You build a tree. Each node has a list of children, and all nodes live in `vector<Node> t`. A function adds a child:

```text
Node& parent = t[p];
t.push_back(Node{});
parent.kids.push_back(t.size() - 1);
```

The third line may write into a block that no longer exists. The symptom is a tree that sometimes loses children. There are three repairs, and all are short:

1. Index again after the push: `t[p].kids.push_back(...)`.
2. Call `t.reserve(maxNodes)` before building, so that the vector never has to move.
3. Create all nodes at once with `vector<Node> t(n);` when `n` is known.

The first is the most robust. The second depends on a correct bound. If the bound is wrong, the bug is back.

### Temporaries and views

Some objects live only for one statement. The result of `s + "!"` is such a **temporary**. A `const` reference may extend its life: after `const string& r = s + "!";`, the string lives as long as `r`. That special rule covers direct binding only. It does not pass through a function:

{{code: LNG-13/snippets.cpp region=longer-const}}

Calling `longer(a, b)` with two variables is fine. Storing the result of `longer(a, a + "!")` in a reference is not. The temporary ends with the statement, and the reference outlives it. Store the result in a `string`, which makes a copy.

`string_view` has the same risk. It is a pointer and a length, nothing more. A view into a string that has been changed or destroyed is a dangling view ([[LNG-11.10]]). Use views as parameters, and keep real strings in containers.

### How to find such a bug

Dangling references are hard to find by reading, so let tools help.

- Compile with `-Wall -Wextra -O2`. The optimiser sees more, so it warns more.
- Compile with `-D_GLIBCXX_DEBUG`. Then the library checks iterators and stops at the first dead one. Plain references and pointers are not covered.
- On Linux, add `-fsanitize=address`. It reports every use of freed memory, together with the line that freed it. The Windows compiler used here does not offer it.
- Look for the pattern with your eyes: a `&` or an iterator taken from a vector, followed by a `push_back` on the same vector.

### What it costs

Indexing again costs one addition, which you will never notice. Copying an `int` before a `push_back` costs nothing either. For large structs, copy only the member you need.

### Where the picture breaks

A hotel can block a card at check-out. C++ cannot. There is no check at the door, and no way to ask a pointer whether its object is still alive.

The picture also makes the mistake look like something a person would notice. In a program the old room usually looks untouched for a while. The freed bytes keep their content until somebody else uses them. So a test that prints the expected value proves nothing.

### Common mistakes

> [!watch]
> **Keeping a reference across a** `push_back`. Symptom: an update is lost, or the answer is wrong only for larger inputs. Cause: the vector moved. Fix: keep the index, and write `a[i]` again after the push.

> [!watch]
> **Returning a reference or pointer to a local variable.** Symptom: rubbish values or a crash, and a `-Wreturn-local-addr` warning. Cause: the variable ended with the function. Fix: return by value.

> [!watch]
> **Erasing through an iterator and then moving it on.** Symptom: skipped elements or a crash. Cause: `erase` killed the iterator. Fix: use the returned iterator, or `erase_if`.

> [!watch]
> **Pushing inside a range loop over the same vector.** Symptom: endless loops, rubbish or crashes. Cause: the hidden iterators died. Fix: loop with an index, or collect the new elements in a second vector.

> [!watch]
> **Using a pointer after** `delete`. Symptom: it works until the next request reuses the block. Cause: the pointer still holds the old address. Fix: let containers own memory, so that you never write `delete`.

> [!watch]
> **Storing** `string_view` **of a temporary string.** Symptom: text that changes by itself. Cause: the view does not keep the characters alive. Fix: store a `string`.

> [!watch] Believing a correct output
> A function returns a reference to its local variable, and at home the program prints the right 7. The old bytes had only not been overwritten yet. On the judge something else stands there. Compile once with `-fsanitize=address`, and check how long each object lives.

### Check yourself

**A live vector and a dead reference** Take a reference to the first element of a nonempty vector. Append enough elements to force a reallocation. The vector is still alive and the first value is unchanged. May you read the old reference?

<details class="answer">
<summary>Show the reasoning</summary>

No. Reallocation moved the elements into new storage. The original element’s lifetime ended even though an equal value now occupies the same index. Save the index before the appends and look up the element again afterwards. This works for appends because they preserve earlier positions. An insertion at the front would change what that index means.

</details>

1. **Q1:** `vector<int> v{1, 2, 3}; v.reserve(10); int& r = v[0]; v.push_back(4);`. Is `r` still valid?

<details class="answer">
<summary>Show answer</summary>

Yes. The capacity is at least `10`, so the vector did not have to move. The reference was taken after the `reserve`.

</details>

2. **Q2:** You keep `int* p = &m[5];` for a `map<int,int> m` and then insert a thousand other keys. Is `p` valid?

<details class="answer">
<summary>Show answer</summary>

Yes. Elements of a `map` stay in place. `p` dies only when key `5` is erased or the map ends.

</details>

3. **Q3:** What is wrong with `for (int x : v) if (x > 0) v.push_back(-x);`?

<details class="answer">
<summary>Show answer</summary>

A range loop saves the end iterator before the first iteration. Even with spare capacity, the first `push_back` invalidates that saved end. If the buffer moves, the current iterator also dies. Collect the new values in a second vector and append them after the loop.

</details>

4. **Q4:** Why does an index survive a move, but a reference does not?

<details class="answer">
<summary>Show answer</summary>

The index stores a position. The place is computed from the vector's current start on every access. A reference is tied to the address the element had when the reference was created.

</details>

5. **Q5:** A function has the parameter `const vector<int>& a` and returns `const int&`, namely `a[0]`. When is that safe?

<details class="answer">
<summary>Show answer</summary>

It is safe as long as the caller's vector lives and does not move while the result is used. It is unsafe if the caller passes a temporary vector and keeps the reference.

</details>

### Variants and extensions

- **Swapping two vectors.** After `swap(a, b)`, references stay valid but now refer to elements of the other vector.
- **Elements that move inside the vector.** After `sort`, a reference to `v[0]` is still valid. It names the first place, which may now hold a different value. Indices have the same property. If you need to follow an element, sort a list of indices.
- **Lambdas that capture by reference.** A lambda with `[&]` must not outlive the variables it uses. Inside one function that is rarely a problem.
- **Pool of nodes.** Trees and tries in contests store all nodes in one array and use indices as links. The next section builds on that.

### What to practise next

- **Drill 1:** go through an old program and mark every reference into a vector. Check what happens to the vector while the reference is in use.
- **Drill 2:** write a loop that appends the double of every element of a vector, once with an index and once with a second vector.
- **Drill 3:** print `v.capacity()` after each of twenty `push_back` calls, and mark the calls that killed all references.

### Quick recap

- An object is alive from its initialisation to its destruction. Outside that time, no pointer or reference to it may be used.
- A growing vector moves its elements, and every stored address dies.
- Keep indices, and index again after each change.
- Return by value. Never return the address of a local variable.
- Correct output does not prove correct lifetimes. Use warnings and the checking build.
