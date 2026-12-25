---
id: PL-06.02
title: "Dispatch, vtables and object layout"
level: L3
hard: false
prereqs: ["PL-04.01", "PL-06.01"]
cues: ["vtable", "vptr", "dynamic dispatch", "single dispatch", "multiple dispatch", "double dispatch", "multiple inheritance layout", "thunk", "inline caching", "monomorphic", "megamorphic", "devirtualization"]
---

> [!story] A receptionist with a printed extension sheet
> Every object sitting on the heap carries a tiny hidden tag in its first 8 bytes pointing to a shared extension sheet for its class—the **vtable**. When you call `shape.draw()`, the CPU does not search class names or strings. It checks row 1 on `shape`'s extension sheet and jumps straight to that function address.

### Single inheritance object layout and vtables

In compiled OO languages (C++, Java, C#, Rust `&dyn Trait`), every polymorphic object begins with a hidden **vtable pointer (`vptr`)** (or class/header word in managed VMs). All instances of `Circle` share **one** read-only **virtual method table (vtable)** storing function pointers at fixed compile-time slot indices:

```text
Heap instance (Circle):             Read-only static vtable (Circle):
+------------------+                +---------------------------+
| vptr             | -------------> | [0] Circle::area          |
| radius = 5.0     |                | [1] Circle::perimeter     |
+------------------+                | [2] Circle::draw          |
                                    +---------------------------+

Heap instance (Rect):               Read-only static vtable (Rect):
+------------------+                +---------------------------+
| vptr             | -------------> | [0] Rect::area            |
| width  = 3.0     |                | [1] Rect::perimeter       |
| height = 4.0     |                | [2] Rect::draw            |
+------------------+                +---------------------------+
```

Calling `shape.perimeter()` compiles to three machine instructions (assuming `shape` is in `rdi`, which also passes `this`!):

```asm
mov rax, [rdi]        ; load vptr from object header
call [rax + 8]        ; call slot 1 (perimeter) at fixed byte offset 8
```

Notice the trick that makes single inheritance fast: `Circle` places its fields *after* `Shape`'s fields, and appends new virtual methods *after* `Shape`'s vtable slots. So a `Circle*` already *is* a valid `Shape*` with zero pointer adjustment!

### Multiple inheritance and pointer-adjustment thunks

Under **multiple inheritance** (`class D : public B, public C`), `D` embeds `B`'s subobject at offset `0` and `C`'s subobject at offset `+16` (each with its own `vptr`). Passing a `D*` where a `C*` is expected shifts the pointer forward by `+16` bytes!

When calling a virtual method overridden by `D` through a `C*`, `D`'s implementation expects `this` to point to offset `0` (start of `D`), not offset `+16`. So the compiler puts a tiny trampoline function—a **thunk**—in `C`'s secondary vtable that executes `sub rdi, 16; jmp D::method`! (Rust and Go avoid embedded subobject headaches with **fat pointers**: `(data_ptr, vtable_ptr)` passed side by side—keeping structs flat and letting types implement traits retroactively!)

### Single vs double vs multiple dispatch

- **Single dispatch** (C++, Java, Python): chooses the method based solely on the runtime type of **one** receiver (`this`).
- **Multiple dispatch** (Julia, Common Lisp CLOS): chooses the method based on the runtime types of **all arguments** (`collide(asteroid, spaceship)` vs `collide(asteroid, planet)`).
- **Double dispatch (Visitor pattern):** simulates 2-argument dispatch in single-dispatch languages via two nested virtual calls (`a.collideWith(b)` calls `b.collideWithAsteroid(this)`).

### Inline caching (IC) and devirtualization

Virtual calls cost more than direct calls mainly because **indirect jumps defeat CPU instruction inlining** and risk branch-misprediction stalls. Two compiler/VM tricks recover near-static speed:
1. **Devirtualization:** if the compiler proves only one concrete class can reach a call site (whole-program analysis or `final` classes), it replaces the vtable lookup with a direct call and inlines it.
2. **Inline caching (IC)** in JIT VMs (V8, HotSpot, PyPy): caches the last seen `(receiver_class, target_fn)` right at the call site:
   - **Monomorphic** (1 class seen): single compare + direct/inlined jump (blazing fast!).
   - **Polymorphic** (2–4 classes seen): short inline decision chain.
   - **Megamorphic** (many classes seen): falls back to slow hash-table/vtable lookup.

> [!pause] Pause and check
> Why does an object with 20 virtual methods still carry only **one** `vptr` (8 bytes), rather than 20 function pointers inside every instance?

<details class="answer">
<summary>Answer</summary>

All instances of the same class share identical method implementations, so storing the 20 pointers once in a per-class static vtable saves $19 \times 8 = 152$ bytes per object while adding just one extra memory load per call.
</details>
