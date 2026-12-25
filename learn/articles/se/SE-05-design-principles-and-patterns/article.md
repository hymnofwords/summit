## The 60-second version

Good software design has one measurable goal: **making future changes cheap and safe**. Nearly every principle and Gang-of-Four (GoF) pattern boils down to **high cohesion**, **low coupling**, **information hiding**, and **composition over inheritance**—applied *only* when real variation exists, never to show off!

```text
High cohesion:   things that change together live together.
Low coupling:    changing module A rarely forces editing module B.
Deep module:     simple public interface hiding substantial complexity.
Composition:     plug interchangeable behaviours in, rather than deep class trees.
```

- Parnas's **information hiding**, **connascence/coupling**, **cohesion**, and Ousterhout's **deep vs shallow modules** explain *why* good designs stay flexible ([[SE-05.01]]).
- **SOLID** (SRP, OCP, LSP, ISP, DIP) gives practical rules for isolating change and inverting dependencies—when applied pragmatically ([[SE-05.02]]).
- **Creational & structural patterns** (Factory, Builder, Adapter, Decorator, Facade, Proxy) control object construction and wrap incompatible or complex seams ([[SE-05.03]]).
- **Behavioural patterns** (Strategy, Observer, Command, State, Template Method) turn branching logic and callbacks into clean composable pieces ([[SE-05.04]]).
- Recognise **anti-patterns** (God Object, Singleton abuse, Lasagna Architecture, Speculative Generality) and keep designs lean with **KISS** and **YAGNI** ([[SE-05.05]]).

## Use this when

**One small feature change forces edits across 12 unrelated files.** You have **shotgun surgery** (low cohesion / leaky coupling)—co-locate related rules behind a clean interface ([[SE-05.01]], [[SE-05.02]]).

**Adding a new payment provider or export format keeps reopening a giant `if/elif` block.** Reach for **Strategy** (or a simple dict of functions!) + **Adapter** to wrap third-party SDK quirks ([[SE-05.03]], [[SE-05.04]]).

**A subclass crashes or surprises callers when substituted for its parent.** You violated **Liskov Substitution (LSP)**—replace inheritance with composition! ([[SE-05.02]]).

**You notice someone inventing `AbstractFactoryManagerProvider` for a class with literally one implementation.** Stop! Apply **YAGNI** and delete unnecessary indirection ([[SE-05.05]]).

**Not this topic:** macro system boundaries (monolith vs microservices, event-driven architecture) live in [[SE-06]]; micro-level naming and guard clauses live in [[SE-03]].

### Changing a delivery fee

An order screen, an invoice and a refund screen each calculate delivery fees. A new rule gives free delivery to members. How many places have to change?

If each screen owns a copy of the rule, someone could update two and miss the third. Put the decision in one function and have each screen ask it for the fee. If several pricing policies later need to coexist, you can pass in the chosen policy. The immediate benefit is one place to test the decision.

## When you're stuck on a problem like this

Before introducing *any* design pattern, ask:

1. **What concrete axis of change hurts *today*?** (Not "might change in 5 years"!)
2. **Can a plain function, closure, or dict solve it in 10 lines?** In Python/JS/Go/Rust, Strategy, Command, and Observer often need *zero* class hierarchy boilerplate!
3. **Is the new module *deep*?** If the wrapper interface is nearly as complex as the code inside it, skip the abstraction ([[SE-05.01]]).

## Cheat card

| pattern | category | solves |
|---|---|---|
| **Factory** | Creational | decouple callers from concrete construction details |
| **Builder** | Creational | construct complex objects with many optional/validated fields |
| **Adapter** | Structural | translate an incompatible third-party interface into yours |
| **Decorator** | Structural | layer behaviours (logging, retry, cache) dynamically |
| **Facade** | Structural | give a simple API over a tangled multi-class subsystem |
| **Proxy** | Structural | control access, lazy-load, or remote-call behind same interface |
| **Strategy** | Behavioural | swap algorithms at runtime without giant `if/else` chains |
| **Observer** | Behavioural | decouple event producers from 0..N subscribers |
| **Command** | Behavioural | reify actions for undo/redo, queuing, or auditing |
| **State** | Behavioural | replace messy status flags with explicit state transitions |

**SOLID in one line each:**
- **S**RP: one cohesive actor/reason to change.
- **O**CP: extend via new plugs, avoid endlessly editing core switch statements.
- **L**SP: subtypes must honor parent's behavioural contract completely.
- **I**SP: prefer small focused interfaces over fat kitchen-sink interfaces.
- **D**IP: depend on narrow abstractions at seams (DB, clock, gateway), not concrete vendors.
