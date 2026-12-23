---
id: LNG-13.07
title: "Smart pointers (reference only)"
level: L1
hard: false
prereqs: [LNG-13.03, LNG-13.06]
cues: ["smart pointers (reference only)", "unique_ptr", "shared_ptr", "weak_ptr", "make_unique", "make_shared", "ownership", "RAII", "index instead of pointer", "linked list with arrays"]
---

### Who gives the memory back?

[[LNG-13.03]] ended with a rule: every `new` needs exactly one `delete`. In a small program you can check that by reading. In a larger one, with early returns and functions that hand objects around, somebody forgets. Or two parts of the program both believe it is their job.

The question behind it is **ownership**. Which part of the program is responsible for an object's end? A plain pointer such as `Node*` cannot tell you. It says where the object is, and nothing about who must delete it.

**Smart pointers** answer the question in the type. They behave like pointers, and they delete the object at the right moment without being told. You will see them in modern C++ code, in libraries and in job interviews.

In contests you will hardly ever need them. This section is a reference: enough to read them, to recognise their errors, and to know what contest programmers write in their place. Skim it now and come back when you meet one.

> [!picture]
> **Everyday picture: a library book and its loan record.** A book that you own alone is yours to throw away. A book shared by a reading group stays on the shelf until the last member leaves the group. And a note saying "I think the group has that book" does not keep the book there. You must look before you rely on it.
>
> | Books | In C++ |
> |---|---|
> | The book | An object on the heap |
> | Your own book; when you leave, it goes | `unique_ptr`: one owner, object deleted with it |
> | Giving the book away: now the other person owns it | `std::move` of a `unique_ptr` |
> | A book shared by a group | `shared_ptr`: many owners |
> | The list of members | The reference count |
> | The last member leaves, and the book goes | Count reaches `0`, object deleted |
> | A note that the group has the book | `weak_ptr`: can look, does not own |
> | A friend reading over your shoulder | A plain pointer or reference: uses it, owns nothing |

![A unique_ptr as the only owner, two shared_ptrs with count 2, and a weak_ptr that is not counted](img/owners.svg)

### The idea in plain words

A smart pointer is a small local object that holds a pointer. When the small object ends, its destructor does the cleaning. Local objects always end at their closing brace, also after an early `return`. So the `delete` can no longer be forgotten.

That idea has a long name, **RAII**: "resource acquisition is initialisation". A better description would be: tie the cleaning to the end of a local variable. You have relied on it all along. A `vector` cleans up its elements in the same way.

### The precise version

The three types live in the header `<memory>`.

| Type | Owners | Size here | Can be copied? | Object ends when |
|---|---|---:|---|---|
| `unique_ptr<T>` | exactly one | 8 bytes | no, only moved | the owner ends |
| `shared_ptr<T>` | any number | 16 bytes | yes, count goes up | the last owner ends |
| `weak_ptr<T>` | none | 16 bytes | yes | it has no influence |

All of them, except `weak_ptr`, are used like a pointer: `*p`, `p->member` and `if (p)`. Create them with helper functions, not with `new`:

- `auto p = make_unique<Node>(...)`
- `auto q = make_shared<Node>(...)`

If you need a plain pointer, for a function that only looks, call `p.get()`. The smart pointer stays the owner.

### Example 1: watching owners come and go

This program prints a line whenever a locker is opened or closed. Nothing in it says `delete`.

{{code: LNG-13/owners.cpp}}

{{code: LNG-13/owners.run.md}}

Locker `B` belongs to `b`, which lives in the inner block. At its closing brace the locker closes. Then ownership of locker `A` moves from `a` to `c`. The locker itself does nothing at that moment: no second "open", no "close". Afterwards `a` is empty. At the end of `main`, `c` ends and takes locker `A` with it.

The line `auto c = a;` without the `move` would not compile. Two owners of one `unique_ptr` object would mean two deletes. The compiler refuses, and the error message mentions a "deleted function". That is how you recognise this mistake.

### Example 2: counting owners

A `shared_ptr` keeps a counter next to the object. Copying adds one, and ending or resetting subtracts one. The trace uses a `weak_ptr` named `look` to read the counter from outside, without changing it.

{{trace: LNG-13/count.trace.md}}

After `a.reset()` the `int` is still alive, because `b` owns it as well. When `b` lets go, the count reaches `0` and the object is gone. In code, the same two observations look like this:

{{code: LNG-13/snippets.cpp region=shared-count}}

{{code: LNG-13/snippets.cpp region=weak-look}}

A `weak_ptr` can be asked whether its object has ended. That is precisely what a plain pointer cannot do. To use the object, call `look.lock()`. It gives you a `shared_ptr`, which is empty if the object is gone.

> [!why]
> **What the reference count tracks.** A group of `shared_ptr` owners shares a control block. Copying an owner adds one strong reference. Moving it transfers that reference. Resetting, reassigning or destroying an owner releases its previous reference. The last release destroys the managed object. A raw pointer borrowed from an owner adds no reference and can dangle after that release. In a cycle, the strong count may stay positive even when the program can no longer reach the object.

### The weak point: cycles

Suppose node `A` holds a `shared_ptr` to `B`, and `B` holds a `shared_ptr` back to `A`. The program lets go of both. `A` still has one owner, namely `B`. `B` still has one owner, namely `A`. Both counters stay at `1`, and neither object is ever deleted.

The cure is to make one of the two directions weak. In a tree, a parent owns its children with `unique_ptr` or `shared_ptr`. The way back to the parent is a `weak_ptr` or a plain pointer.

### Example 3: a linked list with owners

In a linked list, each node owns the next one:

{{code: LNG-13/snippets.cpp region=unique-node}}

`pushFront` takes ownership of the old list, puts it behind a new node, and returns the new node. The calls look like `head = pushFront(std::move(head), 5);`. `sumList` only looks, so it takes a plain `const Node*`.

There is a hidden trap. When `head` ends, its destructor deletes the second node, whose destructor deletes the third, and so on. Each step is a nested call. A list with a million nodes needs a million frames on the stack, and the program may crash while *cleaning up*. The answer was printed, and the verdict is still Runtime error.

### What contest programmers write in its place

Put all nodes into a vector and use **indices as links**. The vector owns everything. An index is a "pointer" that never dangles when the vector moves.

{{code: LNG-13/snippets.cpp region=index-list}}

Here is the list after inserting `30`, `10` and `20` at the front:

{{trace: LNG-13/link.trace.md}}

Start at `head = 2`, which holds `20`. Its `next` is `1`, which holds `10`. Its `next` is `0`, which holds `30`, and then comes `-1`, the end. The order in memory is the order of insertion. The order of the list is in the links.

This style has four advantages:

1. No `new`, no `delete`, and no deep destructor.
2. An index takes 4 bytes, where a pointer takes 8.
3. The nodes stand side by side, which the cache likes.
4. You can print an index while debugging, and it means something.

Trees, tries, segment trees and graphs in this library are all written in this way. Nodes that are no longer needed stay in the vector, and the whole vector goes at the end.

### Example problem: coupling carriages

A train starts empty. Commands couple a new carriage behind a given one, or uncouple a carriage anywhere. At the end you print the train. With a plain vector, each insertion in the middle shifts everything behind it, which is `O(n)` per command.

With links, each command changes only a few numbers. Carriage numbers are the indices. `nxt[x]` is the carriage behind `x`, and `prv[x]` is the one in front of it. Number `0` stands for "before the front" and also for "after the end", so there are no special cases at either end.

{{code: LNG-13/train.teach.cpp}}

Look at the insertion. The old follower `z` is saved first. Then four links are set: `y` to `x` and back, and `x` to `z` and back. Forget one of the four, and the train looks right from one side only. The uncoupling joins the two neighbours and leaves `x` alone.

Practice problem 04 asks for exactly this. The program was tested against a slow version that uses a vector and against `std::list`, on a thousand random command sequences.

### Which tool when?

| Situation | Use |
|---|---|
| A list of things | `vector` |
| Nodes with links, in a contest | `vector` of nodes, indices as links |
| One object on the heap, one owner, in ordinary software | `unique_ptr` |
| Several owners, and nobody knows who is last | `shared_ptr` |
| Looking at a shared object without owning it | `weak_ptr` |
| A function that only uses an object | reference or plain pointer |

The order is also a ranking. Most programs never need anything below the second line.

### What it costs

A `unique_ptr` has the size and the speed of a plain pointer. The check for deletion happens once, at the end.

A `shared_ptr` is twice as large. It also needs a small control block on the heap for the counters. `make_shared` puts the object and the control block into one heap request, so it is quicker than `new` plus a separate block. Changing the counter must be safe for programs with several threads, which makes each copy slower than copying a plain pointer. Passing a `shared_ptr` by value in a hot recursive function is a known way to lose time. Pass a `const` reference or the plain pointer.

For the index version, the cost is the vector and nothing else.

### Where the picture breaks

A reading group can notice that nobody has opened a book for years. A `shared_ptr` cannot. It counts owners, not use, and a cycle of owners keeps itself alive for ever.

The picture also hides that only *smart* pointers take part in the rules. If you take the plain pointer out with `p.get()` and keep it, you hold an old key card again, as in [[LNG-13.06]]. Smart pointers solve "who deletes it?". They do not check every use.

### Common mistakes

> [!watch]
> **Copying a** `unique_ptr`. Symptom: a long error with "use of deleted function". Cause: there can be only one owner. Fix: `std::move(p)` to hand it over, or pass a reference to lend it.

> [!watch]
> **Using a** `unique_ptr` **after moving it away.** Symptom: a crash on `p->x`. Cause: `p` is empty after the move. Fix: use the new owner, and test with `if (p)` when unsure.

> [!watch]
> **Making two owners from one plain pointer.** Symptom: a crash when the program ends. Cause: `shared_ptr<T> a(raw), b(raw);` creates two separate counters, so the object is deleted twice. Fix: copy the first `shared_ptr`, and create objects with `make_shared`.

> [!watch]
> **A cycle of** `shared_ptr`. Symptom: memory use grows and never falls. Cause: the owners keep each other alive. Fix: make one direction a `weak_ptr`.

> [!watch]
> **A very long chain of** `unique_ptr`. Symptom: correct output followed by a stack overflow. Cause: the destructors call each other, one frame per node. Fix: store nodes in a vector, or take the chain apart in a loop.

> [!watch]
> **Calling** `delete` **on** `p.get()`. Symptom: a crash later on. Cause: the smart pointer will delete the object again. Fix: never write `delete` for an object that a smart pointer owns. Use `p.reset()` to end it early.

> [!watch] **Expecting a smart pointer to protect other references.** Symptom: a crash after `p.reset()`, although "smart pointers are safe". Cause: `int* raw = p.get(); p.reset(); *raw = 1;` uses memory that is already returned. The plain pointer does not know about it. Fix: use the plain pointer only while the owner is alive.


### Check yourself

1. **Q1:** Three `shared_ptr` objects refer to one object, and one `weak_ptr` does too. What is the count, and how many must end before the object is deleted?

<details class="answer">
<summary>Show answer</summary>

The strong count is 3 if those owners share one control block. All three must release ownership, for example by calling `reset()`. The pointer variables can remain in scope. The `weak_ptr` keeps the control block available, but after the last strong release its `lock()` returns an empty `shared_ptr`.

</details>

2. **Q2:** What does `auto q = std::move(p);` do to the object that the `unique_ptr` named `p` owned?

<details class="answer">
<summary>Show answer</summary>

Nothing. The object stays where it is. Only the owner changes: `q` owns it, and `p` is empty.

</details>

3. **Q3:** Why should `sumList` take `const Node*` and not `unique_ptr<Node>`?

<details class="answer">
<summary>Show answer</summary>

It only reads the list. Taking a `unique_ptr` by value would take the ownership away from the caller, and the list would be deleted when the function returns.

</details>

4. **Q4:** In the index list above, `value = [30, 10, 20]`, `next = [-1, 0, 1]` and `head = 2`. How do you remove the first node?

<details class="answer">
<summary>Show answer</summary>

Set `head = next[head]`, so `head = 1`. The list is now `10, 30`. Position `2` in the vectors is unused, and that does no harm.

</details>

5. **Q5:** Two nodes hold a `shared_ptr` to each other, and nothing else refers to them. Are they deleted?

<details class="answer">
<summary>Show answer</summary>

No. Each counter is `1` because of the other node. This is a memory leak. One of the two links should be a `weak_ptr`.

</details>

6. **Q6:** `auto a = make_shared<int>(5); auto b = a; a.reset();`. Is the number still there, and what does `*b` give?

<details class="answer">
<summary>Answer</summary>

Yes, `*b` is 5. The count falls from 2 to 1 when `a` lets go. The number is deleted only when `b` lets go as well.

</details>

### Variants and extensions

- **Arrays.** `make_unique<int[]>(n)` owns an array of `n` zeroed values. A `vector` does more and is the better choice.
- **Custom deleters.** A smart pointer can run any function at the end, for example closing a file.
- **The container** `std::list`. It is a doubly linked list from the library. Its iterators stay valid when other elements are added or removed. Each element costs one heap request.
- **Persistent structures.** Versions of a tree that share nodes are the one contest topic where `shared_ptr` looks natural. Even there, indices into a big pool are usual.

### What to practise next

- **Drill 1:** change `owners.cpp` so that both lockers close in the order `A`, `B`. Predict the output before you run it.
- **Drill 2:** write a stack of integers with the index list: `push`, `pop` and `top`.
- **Drill 3:** solve practice problem 04, "Coupling carriages".

### Quick recap

- Smart pointers express ownership in the type and delete the object for you.
- `unique_ptr` has one owner and can only be moved. `shared_ptr` counts its owners. `weak_ptr` looks without owning.
- A cycle of `shared_ptr` objects is never freed.
- Create them with `make_unique` and `make_shared`, and never `delete` what they own.
- In contests, put the nodes in a vector and use indices as links.
