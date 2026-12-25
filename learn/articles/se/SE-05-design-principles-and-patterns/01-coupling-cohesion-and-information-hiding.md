---
id: SE-05.01
title: "Coupling, cohesion and information hiding"
level: L3
hard: false
prereqs: ["SE-03.02"]
cues: ["coupling", "cohesion", "information hiding", "Parnas", "deep module", "shallow module", "Law of Demeter", "composition over inheritance", "fragile base class"]
---

Design patterns are just recipes. The *physics* underneath them comes from three classic concepts identified in the 1970s by David Parnas, Larry Constantine, and refined by John Ousterhout: **information hiding**, **cohesion**, and **coupling**.

![Dependency Inversion and Strategy pattern diagram: OrderService depends on the PaymentGateway interface while StripeGateway, PayPalGateway, and FakeGateway implement it.](img/overview.svg)

### Information hiding (Parnas, 1972)

Each module should keep its **volatile design decisions** (data layout, SQL schema, wire protocol, cache format) *secret* behind a stable public interface. If you change a user cache from a Python `dict` to Redis, *zero* callers should need to know or change.

**Information leakage** is the opposite bug: two separate modules both "knowing" that CSV column 3 is a date in `DD/MM/YYYY` format. Change the format once and you hunt down every secret copy!

### Cohesion and coupling

- **Cohesion (inside one module):** how tightly the pieces inside a module belong together. *High cohesion* means a change to one business rule stays contained inside one module.
- **Coupling (between modules):** how strongly two modules depend on each other's internals. *Low coupling* means you can understand, test, or replace module A without opening module B.

**Diagnostic rule:**
- Low cohesion + high coupling = **every change hurts everywhere** (big ball of mud).
- **High cohesion + low coupling** = changes stay localized and predictable.

### Deep modules versus shallow modules (Ousterhout)

Think of a Unix file descriptor (`open`, `read`, `write`, `close`): **tiny interface, massive hidden complexity** (caches, permissions, SSD blocks, filesystems!). That is a **deep module**—the gold standard of design.

A **shallow module** has an interface almost as big and confusing as its implementation (e.g., `class UserIdWrapper` with 1 getter/setter, or 5 pass-through layers all forwarding the exact same arguments). Shallow modules *add* cognitive load without hiding anything!

### Law of Demeter & Composition over Inheritance

- **Law of Demeter ("don't talk to strangers"):** avoid reaching through chains of internals like `order.customer.address.postal_code.region.tax_rate()`. Ask the immediate collaborator instead (`order.tax_rate()`). If `address` changes shape, only one place changes!
- **Composition over inheritance:** deep class hierarchies (`Animal -> Mammal -> FlyingMammal -> BatWithSonar`) break whenever a new requirement cuts diagonally across the tree (*fragile base class problem*). Instead, **assemble** objects from tiny focused behaviours (`has a` instead of `is a`): e.g., pass a `PricingPolicy` and `Notifier` into `OrderProcessor`!

> [!pause] Pause and check
> Suppose a `ReportService` holds five helper methods that each pass the exact same `report_id, format, tz` down to `ReportBuilder` without adding validation or hiding anything. Is `ReportService` deep or shallow, and what does that mean?
> <details class="answer">
> <summary>Reveal answer</summary>
> It is **shallow** (a pure pass-through layer). Its interface cost equals the complexity it hides (almost zero). Unless it provides a real architectural seam (e.g., auth checks, transaction boundary, or public API stability), collapse it to reduce indirection!
> </details>
