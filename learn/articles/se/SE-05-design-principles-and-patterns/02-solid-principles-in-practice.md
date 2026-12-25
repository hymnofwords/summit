---
id: SE-05.02
title: "SOLID principles in practice"
level: L3
hard: false
prereqs: ["SE-05.01"]
cues: ["SOLID", "single responsibility principle", "SRP", "open closed principle", "OCP", "Liskov substitution principle", "LSP", "interface segregation", "ISP", "dependency inversion", "DIP"]
---

Popularized by Robert C. Martin, **SOLID** is a five-principle checklist for keeping module boundaries resilient to change. Treat them as *design forces to balance*, not religious laws—over-applying any of them produces bloated boilerplate!

### S — Single Responsibility Principle (SRP)

> *A module should have one, and only one, **reason to change** (one cohesive stakeholder/actor).*

Note the subtlety! SRP does *not* mean "every class has one tiny method." It means don't mash **tax rules** (owned by Finance), **PDF layout** (owned by Design), and **SQL persistence** (owned by Platform) inside one `Invoice` class—because a font tweak risks breaking tax math!

### O — Open/Closed Principle (OCP)

> *Open for extension, closed for modification.*

When a new requirement arrives repeatedly (e.g., adding new discount rules or notification channels), design a clean extension point so you **add a new plug-in** instead of editing a 400-line `if/elif` block inside core logic every sprint. *(Warning: don't pre-engineer plugin architectures before you actually see two or three variants!)*

### L — Liskov Substitution Principle (LSP)

> *Any subtype must be safely usable wherever its parent type is expected—without surprising callers.*

The classic violation: **`Square` inheriting from `Rectangle`!** Callers expect `rect.set_width(5); rect.set_height(4); assert rect.area() == 20`. A `Square` that secretly updates *both* width and height breaks that invariant (`area() == 16`)!

Other LSP smells: a subclass that throws `NotImplementedError` for an inherited method, or strengthens preconditions / weakens postconditions. **Fix:** model `Square` and `Rectangle` as separate immutable shapes implementing a shared `Shape` interface (`area()`)!

### I — Interface Segregation Principle (ISP)

> *Clients should not be forced to depend on methods they don't use.*

Instead of one fat `Worker` interface with `code()`, `attend_meeting()`, `manage_payroll()`, and `fly_plane()`, split into small role-focused interfaces/protocols (`Readable`, `Writable`, `Closable`). Small interfaces are vastly easier to implement, fake in tests, and evolve!

### D — Dependency Inversion Principle (DIP)

> *High-level policy should not depend on low-level vendor details; both should depend on abstractions.*

Instead of `CheckoutService` importing `StripeClient` directly, define a tiny `PaymentGateway` interface (`charge(amount_cents, token) -> Receipt`) owned by your domain. Production wires in `StripeAdapter`; tests wire in `FakePaymentGateway`!

*(Note: DIP applies at **architectural seams**—DB, network, clock, filesystem, third-party SDKs—not between every two internal pure helper functions!)*

> [!pause] Pause and check
> A `ReadOnlyFile` class inherits from `File`, implementing `read()` normally and raising `PermissionError("cannot write")` inside `write()`. Which SOLID principle does this violate, and how do you fix it?
> <details class="answer">
> <summary>Reveal answer</summary>
> Both **Liskov Substitution (LSP)** (callers holding a `File` expect `write()` to work!) and **Interface Segregation (ISP)** (read-only callers shouldn't depend on `write()`). Fix by splitting `Readable` and `Writable` interfaces/protocols so `ReadOnlyFile` implements only `Readable` and `ReadWriteFile` implements both!
> </details>
