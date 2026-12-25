---
id: SE-02.03
title: "Domain modelling and interface contracts"
level: L3
hard: false
prereqs: ["SE-02.02"]
cues: ["domain model", "ubiquitous language", "state machine", "invariants", "API contract", "OpenAPI", "idempotency key", "backwards compatibility", "expand and contract", "cursor pagination"]
---

Clean architecture starts with getting the **nouns, verbs, invariants, and boundaries** right. When domain terms are vague—when Sales says *"Account"*, Billing says *"Subscription"*, and Auth says *"User"*—bugs breed right at the seams.

### Ubiquitous language and state machines

Agree on one precise glossary (**ubiquitous language**) shared across tickets, code identifiers, database tables, and API payloads.

For any core entity with a lifecycle (Order, Payment, Job, Ticket), draw its **explicit state machine** before coding—and list which transitions are **forbidden**:

```text
  [pending] --pay--> [paid] --ship--> [shipped] --deliver--> [delivered]
      |                 |
   cancel            refund
      v                 v
  [cancelled]       [refunded]
```

Forbidden transitions (`delivered -> pending`, `cancelled -> paid`) should be **impossible to trigger** in domain logic and tests! Encoding states cleanly with enums/tagged unions avoids fragile piles of booleans (`is_paid && !is_cancelled && shipped_at == null`).

### Designing resilient API contracts

An **interface contract** (HTTP/OpenAPI, gRPC/Protobuf, library module interface, or event schema) defines everything callers may rely on—without leaking your private database schema!

Checklist for every public endpoint:
1. **Explicit inputs, types, units, and limits:** use `price_cents` or `{amount, currency}`, ISO-8601 UTC timestamps (`2026-12-25T10:00:00Z`), and hard max sizes (`limit <= 100`, max upload bytes).
2. **Consistent error contract:** return structured errors with stable machine-readable codes (e.g., `INSUFFICIENT_FUNDS`, HTTP `409`/`422`), clear human messages, and a `request_id` for log correlation—never leak stack traces!
3. **Pagination:** prefer **cursor (keyset) pagination** (`WHERE (created_at, id) < (:cursor_ts, :cursor_id) LIMIT 50`) over `OFFSET 10000` (which degrades to $O(N)$ and skips/duplicates rows when items are inserted mid-scroll!).
4. **Idempotency for mutations:** over unreliable networks, clients retry timed-out `POST /payments` requests! Accept an **`Idempotency-Key` header** stored uniquely in the DB so retrying the exact same request returns the original saved result instead of double-charging the user!

### Evolving contracts safely (backwards compatibility)

Clients and servers rarely update simultaneously. Treat existing public fields as immutable promises:
- **Safe (additive) changes:** adding a new *optional* request field, adding a new response field (tolerant readers ignore unknown fields), adding a new endpoint.
- **Breaking changes:** renaming/removing a field, changing a field's type or meaning, tightening validation on an existing optional field.

For database or API renames without downtime, use the **expand-and-contract** pattern:
1. **Expand:** add the new column/field and dual-write both old and new.
2. **Migrate:** backfill historical rows and switch all readers to the new field.
3. **Contract:** stop writing old field, then drop it in a later release.

> [!pause] Pause and check
> Why does `POST /orders` benefit from an `Idempotency-Key` while `DELETE /orders/42` or `PUT /orders/42/address` is usually already idempotent?
> <details class="answer">
> <summary>Reveal answer</summary>
> Calling `PUT` with the full replacement address twice leaves the exact same address, and calling `DELETE` twice leaves the order deleted—repeating them has the same final state. Calling `POST /orders` creates a **new** resource every time; without an `Idempotency-Key` dedup check, a network retry after a dropped response creates duplicate orders and double charges!
> </details>
