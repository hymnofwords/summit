---
id: PL-01.04
title: "Multiparadigm design and choosing the right model"
level: L2
hard: false
prereqs: []
cues: ["multiparadigm", "dataflow programming", "reactive programming", "array programming", "event-driven programming", "functional core imperative shell", "data-oriented design"]
---

> [!story] The workshop has more than a hammer
> No experienced builder asks whether a house should be constructed purely with screwdrivers or purely with saws. Framing calls for a nail gun; cabinetry calls for a chisel; plumbing calls for a wrench. Software architecture works the same way: almost every large system combines three or four paradigms, each assigned to the boundary where its strengths prevent bugs.

Pure single-paradigm languages are marvellous teaching tools because they force you to master one mental model thoroughly. In production engineering, however, languages like Python, Scala, Rust, OCaml, TypeScript, and C# are deliberately **multiparadigm**. The craft is knowing which style fits each layer instead of mixing them arbitrarily.

### Other influential paradigms beyond the big four

Four additional models appear constantly in modern systems:

1. **Array (vector) programming.** Languages like APL, J, Julia, and libraries like NumPy make whole multi-dimensional arrays the primitive value. Operations broadcast over elements without explicit loops: `celsius * 1.8 + 32`. This eliminates off-by-one loop bugs and lets runtimes dispatch directly to vectorised BLAS or GPU kernels.
2. **Event-driven programming.** Control flow is inverted: instead of a `main` loop polling every device, you register callbacks or handlers and let an event loop dispatch them when clicks, packets, or timers arrive. It shines for interactive UIs and high-concurrency network I/O ([[PL-07]]).
3. **Dataflow and reactive programming.** Values are modelled as time-varying streams or cells arranged in a directed graph (spreadsheets are the oldest example). When an upstream signal changes, dependent nodes recompute automatically. Modern UI frameworks and stream processors (Flink, Rx) use this model to eliminate manual cache-invalidation code.
4. **Data-oriented design (DOD).** Common in game engines and databases, DOD organises memory around CPU cache lines rather than domain metaphors—storing `x[]`, `y[]`, `z[]` as contiguous arrays (**structure of arrays**) instead of heap-allocated `Entity` objects (**array of structures**).

```pseudo
// AoS (OO-heavy): updating only positions drags velocity and name into cache
objects = [ {pos, vel, name, health}, {pos, vel, name, health}, ... ]

// SoA (data-oriented / array): sequential scan touches only needed bytes
pos_x = [ ... ]
pos_y = [ ... ]
vel_x = [ ... ]
vel_y = [ ... ]
pos_x = pos_x + vel_x * dt
pos_y = pos_y + vel_y * dt
```

### Functional core, imperative shell

One of the cleanest multiparadigm architectures separates **decisions** from **effects**:

- **Imperative shell** (thin outer layer): reads network requests, queries databases, checks the clock, generates random IDs, writes responses.
- **Functional core** (thick inner layer): takes plain immutable data structures, computes new data structures and a list of intended actions, performs zero I/O.

```pseudo
// Imperative shell handles I/O and clocks
order = db.loadOrder(orderId)
now   = clock.utcNow()

// Functional core computes pure decision and side-effect description
decision = evaluateRefund(order, now, policy)

// Imperative shell applies the returned commands
db.save(decision.updatedOrder)
emailQueue.enqueue(decision.emailCommands)
```

Because `evaluateRefund` has no hidden state or external dependencies, unit tests need no mocks, databases, or fake clocks—you pass data in and assert data out.

### A decision checklist for choosing a paradigm

| Question about your problem | Strong fit |
|---|---|
| Does it transform batches of numbers or tensors? | Array / vector programming |
| Is it querying, joining, or constraining relational facts? | Declarative (SQL / Datalog / SMT) |
| Are business rules complex and need rock-solid tests? | Functional (pure core, ADTs) |
| Must third-party modules plug in new implementations? | OOP interfaces / traits / type classes |
| Must inner loops saturate CPU caches or hardware registers? | Imperative / data-oriented |
| Does it coordinate thousands of independent timers or sockets? | Event-driven / actors / CSP ([[PL-07]]) |

> [!watch] Watch out: accidental paradigm soup
> Multiparadigm freedom has a failure mode: using clever features from every paradigm in the same 50-line function—mutating shared fields inside a lazy stream `map`, throwing exceptions out of callbacks, and hiding SQL inside getters. Adopt a **primary style per layer**, and make transitions between styles explicit at module boundaries.

> [!pause] Pause and check
> Suppose a web service computes shipping discounts inside a function that calls `DateTime.now()` and queries a tax API directly. How would you refactor it along the functional-core/imperative-shell boundary?

<details class="answer">
<summary>Answer</summary>

Move `DateTime.now()` and the tax API call to the caller (imperative shell), and pass the timestamp and tax rate as plain arguments into the pure discount function (functional core). Tests can then check edge cases like midnight rollovers and tax-exempt items deterministically with no mocks.
</details>
