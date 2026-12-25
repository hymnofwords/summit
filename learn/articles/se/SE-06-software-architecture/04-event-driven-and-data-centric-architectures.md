---
id: SE-06.04
title: "Event-driven and data-centric architectures"
level: L4
hard: true
prereqs: ["SE-06.03", "DB-05.01"]
cues: ["event-driven architecture", "pub-sub", "message queue", "transactional outbox", "dual write", "at-least-once delivery", "idempotent consumer", "dead letter queue", "DLQ", "CQRS", "event sourcing", "saga"]
---

Synchronous HTTP chains tightly couple services in *time* ("B must be alive right now for A to finish"). **Event-driven architecture (EDA)** lets producers announce facts (*"`OrderPlaced` happened"*) onto a durable broker (Kafka, RabbitMQ, SQS), and any number of independent consumers react asynchronously!

### Commands versus events (naming matters!)

- **Command** (`ChargeCard`, `SendEmail`): imperative, directed at **one** recipient, can be rejected.
- **Event** (`OrderPlaced`, `PaymentFailed`): past-tense immutable **fact**, broadcast to **0..N** subscribers who choose how to react.

### The Dual-Write Bug & the Transactional Outbox Pattern

Suppose an order service does two things on checkout:
1. `INSERT INTO orders ...` (PostgreSQL)
2. `publish("OrderPlaced")` (Kafka / RabbitMQ)

What if step 1 succeeds and the process crashes (or Kafka blips) before step 2? **Lost event!** What if you publish first and the DB transaction rolls back? **Phantom event!** You cannot atomically commit across two unrelated systems without heavy 2PC.

**Solution — The Transactional Outbox Pattern:**
1. Inside **one local ACID transaction**, insert into `orders` **AND** insert the event payload into an **`outbox`** table in the *same* database!
2. A lightweight relay worker (polling `SELECT ... FOR UPDATE SKIP LOCKED` or reading DB WAL via **Change Data Capture / Debezium**) publishes unsent outbox rows to the broker and marks them sent!

### At-least-once delivery + idempotent consumers

Real brokers deliver messages **at least once** (a crash right after processing but before acknowledging causes redelivery!). Therefore, **every consumer must be idempotent**: track processed `event_id`s in a unique table (inside the same DB transaction as the consumer's state update!), so duplicates become harmless no-ops!

Always configure a **Dead Letter Queue (DLQ)**: after $N$ failed retries with exponential backoff, park poison messages in the DLQ with an alert so one bad payload doesn't freeze the entire queue!

### CQRS and Event Sourcing (powerful—and heavy!)

- **CQRS (Command Query Responsibility Segregation):** separate the **write model** (normalized, enforces invariants) from one or more **read models** (denormalized views tailored for fast dashboards/search, updated asynchronously from events!). *Light CQRS* (separate read SQL queries vs write domain methods) is cheap and great; *full distributed CQRS* adds eventual-consistency complexity.
- **Event Sourcing:** instead of overwriting the current row (`balance = 400`), store **every immutable event** (`Deposited(500)`, `Withdrew(100)`) as the source of truth—rebuilding current state by folding events (with periodic snapshots)! Brilliant for **accounting ledgers, git-like audit trails, and time-travel debugging**; painful for simple CRUD because **old immutable event schemas can never be erased** and evolving them requires upcasters!

> [!pause] Pause and check
> Why does the **Transactional Outbox** pattern still require consumers to be **idempotent**?
> <details class="answer">
> <summary>Reveal answer</summary>
> The relay worker publishes an outbox row to Kafka/SQS and then marks the row `sent = true` in the DB. If it crashes *between* publishing and marking `sent`, it restarts and **publishes the same `event_id` a second time**! Thus outbox guarantees **at-least-once** (never lost!), requiring idempotent consumers to achieve effectively-once processing.
> </details>
