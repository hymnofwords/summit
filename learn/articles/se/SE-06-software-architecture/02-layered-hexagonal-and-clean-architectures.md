---
id: SE-06.02
title: "Layered, hexagonal and clean architectures"
level: L4
hard: false
prereqs: ["SE-05.02"]
cues: ["layered architecture", "hexagonal architecture", "ports and adapters", "clean architecture", "onion architecture", "dependency rule", "sinkhole anti-pattern", "vertical slice architecture"]
---

Inside a single service or monolith, you still need a clean structure so web frameworks, SQL libraries, and core business rules don't fuse into an untestable tangle.

### Layered (N-tier) architecture

The classic horizontal split groups code by **technical role**:

```text
[ Presentation / HTTP / CLI ]   (parse requests, format JSON/HTML)
              |
              v
[ Application / Service Layer ] (orchestrate use cases, transactions)
              |
              v
[ Domain / Business Logic ]     (pricing, invariants, validation rules)
              |
              v
[ Persistence / Infrastructure ](SQL queries, external HTTP SDKs)
```

- **Strength:** immediately familiar to almost every developer; great for straightforward CRUD apps.
- **Weakness:** dependencies flow downward straight into the **database**, tempting teams to leak ORM models everywhere and build **sinkhole layers** (empty pass-through calls with zero logic).

### Hexagonal (Ports & Adapters) & Clean Architecture

Alistair Cockburn's **Hexagonal Architecture** (and Uncle Bob's closely related **Clean/Onion Architecture**) flips the dependency arrow at the infrastructure boundary:

> **The Dependency Rule:** *source-code dependencies must point **inward** only.* Core domain code knows **nothing** about HTTP frameworks, ORMs, Stripe, or Kafka!

```text
  [HTTP Controller] --calls--> ( Inbound Port ) ---> [  Core Domain  ]
  [CLI Command]     --calls-->                       [  & Use Cases  ]
                                                           |
                                                      ( Outbound Port )
                                                           ^
  [PostgresRepo]    ---implements--------------------------+
  [StripeAdapter]   ---implements--------------------------+
  [InMemoryRepo]    ---implements--------------------------+  (in tests!)
```

- **Ports:** tiny interfaces owned by the core (`OrderRepository`, `PaymentGateway`).
- **Adapters:** replaceable plug-ins on the outside edge (FastAPI routes, PostgreSQL SQL adapter, Stripe SDK adapter, fake test adapter).

**Big win:** swap web frameworks, test complex business rules in 2 ms with zero Docker containers, and delay database decisions cleanly!
**Watch out:** don't blindly force 5 mapping layers (`Entity -> DomainModel -> DTO -> ViewModel`) for a trivial admin CRUD screen—apply hexagonal boundaries strictly where rich domain logic or external vendors exist!

### Vertical Slice Architecture (organizing by *feature*, not *layer*)

Instead of directories named `controllers/`, `services/`, `repositories/` (where adding one feature touches 4 distant folders!), group files by **feature / use case**:

```text
orders/
  place_order.py     (API handler + validation + domain call + SQL)
  cancel_order.py
  get_order.py
```

Changes stay localized inside **one file/folder**, and each slice can stay as simple (plain SQL) or rich (full domain model) as that specific use case warrants!

> [!pause] Pause and check
> In Hexagonal Architecture, which side owns the `PaymentGateway` interface—the core domain package, or the `stripe_adapter` package?
> <details class="answer">
> <summary>Reveal answer</summary>
> The **core domain** owns the interface (port), written in domain terms (`charge(amount_cents, order_id)`). The `stripe_adapter` **depends inward** on the core and implements that interface—ensuring Stripe SDK types and concepts never leak into business logic!
> </details>
