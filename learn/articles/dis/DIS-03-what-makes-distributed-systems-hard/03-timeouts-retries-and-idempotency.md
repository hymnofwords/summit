---
id: DIS-03.03
title: "Two Generals, delivery semantics and idempotency"
level: L2
hard: false
prereqs: ["DIS-03.01", "NET-09.04"]
cues: ["Two Generals problem", "exactly-once", "at-least-once", "at-most-once", "idempotency key", "common knowledge", "retry storm"]
---

Can two armies communicating solely by unreliable messengers guarantee they attack at the exact same moment? This classic **Two Generals' Problem** (Gray, 1978) proves a startling boundary on distributed coordination.

### Proof that Two Generals is unsolvable

General `A` sends *"Attack at dawn!"* If the messenger is captured, `A` attacks alone and loses — so `A` needs an ACK.
General `B` sends *"ACK: agreed!"* If *that* messenger is captured, `B` doesn't know whether `A` knows `B` received it — so `B` needs an ACK-of-ACK!

**Proof by induction:** Suppose a finite protocol succeeds using $k$ minimum messages. Consider the **very last message $m_k$** sent. By minimality, removing or losing $m_k$ must still leave the receiver acting safely — because $m_k$ cannot be guaranteed to arrive! Yet if the receiver acts identically whether $m_k$ arrives or not, then $m_k$ was unnecessary, contradicting minimality. Base case $k = 0$ is impossible. **QED: Common knowledge cannot be achieved over an unreliable link.**

### Delivery semantics: the myth of "exactly-once delivery"

Over any real network, **physical packet delivery can NEVER be guaranteed exactly once**:

| Semantic | Mechanism | Failure risk |
|---|---|---|
| **At-most-once** | Fire-and-forget; never retry on timeout | Message may be **silently lost** |
| **At-least-once** | Retry on timeout until ACK received | Message may execute **multiple times** |
| **Effectively-once** (often called "exactly-once processing") | **At-least-once delivery + idempotent receiver / atomic dedup** | Safe & complete — requires state tracking! |

### Implementing idempotency keys atomically

Making a non-idempotent operation (like charging \$50) safe under retries requires **storing the deduplication key and the state mutation inside the *exact same* atomic transaction**:

```sql
-- Atomic database transaction for POST /payments with Idempotency-Key
BEGIN;
INSERT INTO idempotency_keys (key, status, response_json)
VALUES ('req-9f8e7d', 'IN_PROGRESS', NULL)
ON CONFLICT (key) DO NOTHING;

-- If 0 rows inserted: return the previously saved response (or 409 if still IN_PROGRESS)!
-- If 1 row inserted: debit balance, record ledger row, update idempotency_keys.response_json.
COMMIT;
```

Crucial nuance: **expire keys safely** (e.g., 24–72 hours), matching the maximum client retry window, and hash the request payload so reusing the *same* key with a *different* dollar amount returns `422 Unprocessable Entity` instead of silently returning the old receipt!

### Avoiding retry storms (metastable failures)

When every layer in a microservice stack retries $3\times$ (`client → API gateway → service A → service B`), a single failing leaf receives **$3^4 = 81\times$ normal traffic**! That self-inflicted load keeps the cluster crashed long *after* the original glitch healed (**metastable failure**). Defend with:
- Retrying at **one** layer (or propagating retry budgets, e.g., ≤ 10% overhead).
- Exponential backoff + **full jitter** ([[NET-09.04]]).
- Explicit circuit breakers and load shedding (`429` / `503`).

<details class="answer">
<summary>Check: If a payment service checks `SELECT` in Redis for an idempotency key, then writes the charge to Postgres, then writes the key to Redis — what bug exists?</summary>

Classic **non-atomic dual-write race**! If the service crashes *after* committing to Postgres but *before* setting the key in Redis, a client retry bypasses Redis and **charges the customer twice**. The idempotency record and the balance update must commit atomically in the *same* database transaction (or Raft log entry).
</details>
