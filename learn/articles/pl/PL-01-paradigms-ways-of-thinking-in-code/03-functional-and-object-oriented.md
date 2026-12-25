---
id: PL-01.03
title: "Functional and object-oriented thinking"
level: L2
hard: false
prereqs: []
cues: ["functional programming", "object-oriented programming", "expression problem", "algebraic data types", "dynamic dispatch", "referential transparency", "decomposition axes"]
---

> [!story] Rows and columns on a whiteboard
> Picture a grid describing geometric shapes. The rows are shapes: Circle, Rectangle, Triangle. The columns are operations: Area, Perimeter, Draw. Two engineers walk up to the board. One draws thick horizontal lines around each row and assigns a team per shape. The other draws thick vertical lines around each column and assigns a team per operation. Neither layout is wrong—until a new requirement cuts across the lines.

Functional programming (FP) and object-oriented programming (OOP) are often pitched as rival philosophies. At a structural level, they are mathematical **duals**: they organise the exact same matrix of *data variants* and *operations* along perpendicular axes.

### Functional programming: expressions and immutable values

In FP, the fundamental unit is a **pure mathematical function** that maps input values to output values with no observable side effects. Values are immutable: "updating" a list or tree builds a new value that shares unchanged subtrees with the old one (structural sharing, covered in [[PL-05]]).

Because calling `f(x)` twice with the same `x` always returns the same result (**referential transparency**), you can substitute an expression for its value anywhere—just like simplifying $2 + 3$ to $5$ in algebra. Computation proceeds by composing pipelines of small transformations:

```pseudo
// Functional: algebraic sum type + pattern matching per operation
type Shape =
    | Circle(radius)
    | Rect(width, height)

fun area(shape):
    match shape:
        Circle(r)  -> pi * r * r
        Rect(w, h) -> w * h

fun perimeter(shape):
    match shape:
        Circle(r)  -> 2 * pi * r
        Rect(w, h) -> 2 * (w + h)
```

Notice how all logic for `area` lives together in one function. If you want to add a third operation `scale(shape, k)`, you write one new function and touch *zero* existing code.

### Object-oriented programming: objects and messages

In OOP, the fundamental unit is an **object**: a bundle of private state together with the methods (messages) allowed to act on it. Callers never inspect an object's internal layout; they send a message like `shape.area()`, and **dynamic dispatch** selects the implementation belonging to that object's runtime class (details in [[PL-06]]).

```pseudo
// Object-oriented: one class per variant, grouping all its operations
class Circle implements Shape:
    radius
    method area()      -> pi * radius * radius
    method perimeter() -> 2 * pi * radius

class Rect implements Shape:
    width, height
    method area()      -> width * height
    method perimeter() -> 2 * (width + height)
```

Here all logic for `Circle` lives together in one class. If you want to add a third shape `Triangle`, you write one new class and touch *zero* existing code.

### The expression problem

Philip Wadler named this exact tension the **expression problem**: can you extend a system with *both* new data variants and new operations without modifying existing code, while preserving static type safety and separate compilation?

| Change required | FP (ADTs + pattern matching) | OOP (classes + virtual dispatch) |
|---|---|---|
| Add a new **operation** (e.g. `serialize`) | Easy: write one new function | Hard: edit every class and subclass |
| Add a new **data variant** (e.g. `Triangle`) | Hard: edit every `match` expression | Easy: add one new class |
| Compiler checks completeness? | Yes: exhaustiveness checking on `match` | Only for methods listed on base interface |

> [!why] Why compilers love FP and UI frameworks love OOP
> In a compiler, the AST node kinds (`Add`, `If`, `Call`, `Let`) are fairly stable, while new passes (type check, optimise, pretty-print, emit code) arrive constantly—columns grow faster than rows. In a GUI toolkit, the core operations (`draw`, `layout`, `hitTest`) are fixed, while new widgets (charts, calendars, custom sliders) arrive constantly—rows grow faster than columns.

Languages invent bridges across the matrix: OOP uses the **Visitor pattern** to simulate adding operations (awkward double dispatch), while FP and modern multiparadigm languages use **type classes** (Haskell), **traits** (Rust), **protocols** (Clojure), or **multiple dispatch** (Julia) to add both new types and new operations independently without editing existing modules.

> [!pause] Pause and check
> You are building a plugin architecture where third-party developers must be able to ship new payment gateways (`ApplePay`, `BankTransfer`) without recompiling your core checkout engine. Which axis of extension dominates, and which style fits better?

<details class="answer">
<summary>Answer</summary>

Adding new data variants (rows) dominates, while core operations (`authorize`, `capture`, `refund`) are fixed. OOP interfaces/subtyping (or type-class/trait implementations) let external plugins add new types without editing core code.
</details>
