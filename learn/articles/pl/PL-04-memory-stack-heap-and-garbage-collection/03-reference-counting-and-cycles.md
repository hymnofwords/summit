---
id: PL-04.03
title: "Reference counting and cycles"
level: L2
hard: false
prereqs: ["PL-04.02"]
cues: ["reference counting", "weak reference", "reference cycle", "deferred reference counting", "atomic refcount", "cascading deallocation", "Swift ARC", "CPython GC", "Rust Rc Arc"]
---

> [!story] The last person leaving turns out the lights
> Every object on the heap carries a tally counter on its door tracking how many pointers currently point to it. Copy a pointer: click up by one. Drop a pointer: click down by one. The instant the counter hits zero, nobody knows where the object is—turn out the lights and recycle the room immediately.

**Reference counting (RC)** is the simplest form of automatic memory management. Used in CPython, Swift (ARC), Objective-C, PHP, Rust (`Rc<T>` / `Arc<T>`), and C++ (`std::shared_ptr`), it distributes reclamation work across ordinary pointer assignments rather than pausing the program to scan the whole heap.

### Basic mechanics

Every heap object stores a header integer `refcount`:

```pseudo
// Assigning ptr_a = ptr_b (increment BEFORE decrement handles self-assignment!)
fun assign(slot, newObj):
    if newObj != null:
        newObj.refcount = newObj.refcount + 1
    oldObj = *slot
    *slot = newObj
    if oldObj != null:
        release(oldObj)

fun release(obj):
    obj.refcount = obj.refcount - 1
    if obj.refcount == 0:
        for each childPtr in obj.fields:
            if childPtr != null:
                release(childPtr)
        free(obj)
```

Notice the crucial order in `assign`: **increment `newObj` before decrementing `oldObj`**. If `slot` already holds `newObj` and its count is `1`, decrementing first would prematurely free `newObj` while you are still assigning it!

### Strengths and hidden costs

**Strengths:**
- **Immediate, deterministic reclamation:** resources (files, sockets, locks) release the moment the last reference vanishes—no waiting for a GC cycle.
- **No global stop-the-world pauses:** cost scales with pointer writes, not total heap size.
- **Tighter memory footprint:** dead objects do not linger until the next collection threshold (important on phones, e.g. iOS/Swift).

**Hidden costs:**
1. **Pointer-write overhead & cache thrashing:** every read-only pointer copy mutates the object header. In multi-threaded runtimes (`Arc`, `shared_ptr`), increments/decrements must be **atomic CPU instructions** (e.g. `lock xadd`), causing cache-line bouncing across cores even when objects are only being read!
2. **Memory overhead:** every object carries an extra count word (and sometimes a weak-count word).
3. **Cascading deallocation:** dropping the root of a million-node linked list triggers a synchronous burst of one million frees right on the mutator thread. (Fix: push zero-count nodes onto a lazy free queue and drain incrementally.)
4. **Deferred reference counting** (used in early Smalltalk and research GCs) avoids counting local *stack* references entirely—only counting heap-to-heap references and placing zero-count objects into a Zero-Count Table (ZCT) scanned periodically when stack frames unwind.

### The Achilles' heel: reference cycles

Suppose `Node A` points to `Node B`, and `Node B` points back to `Node A`. Drop all external pointers to both:

```text
External roots: (none)

[ Node A | rc = 1 ]  --->  [ Node B | rc = 1 ]
        ^                          |
        +--------------------------+
```

Neither object's refcount reaches zero, even though both are completely unreachable from the program! Pure reference counting **permanently leaks cycles**.

Two remedies are used in practice:
1. **Weak references (`weak` / `unowned`):** a non-owning pointer that does *not* increment the strong refcount. When the strong count hits zero, the object is destroyed (its memory stays reserved until weak count also hits zero, or the runtime zeroes all weak pointers), and upgrading a weak ref returns `Option::None`. Classic rule: parent owns child (strong); child points back to parent (weak).
2. **Backup tracing cycle collector** (used by CPython and PHP): tracks container objects that *could* participate in cycles, periodically subtracts internal edges among suspect objects using trial deletion, and frees any strongly connected group whose net external refcount drops to zero.

> [!pause] Pause and check
> In Swift or C++ `shared_ptr`, a `Parent` holds strong references to its `Children`, and each `Child` needs a reference back to its `Parent`. How should the back-pointer be typed, and why?

<details class="answer">
<summary>Answer</summary>

As a **weak** (or unowned, if guaranteed never to outlive the parent) reference. A strong back-pointer creates a `Parent <-> Child` cycle keeping both refcounts $\ge 1$ forever even after the caller drops the parent.
</details>
