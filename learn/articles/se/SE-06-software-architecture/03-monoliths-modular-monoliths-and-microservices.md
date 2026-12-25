---
id: SE-06.03
title: "Monoliths, modular monoliths and microservices"
level: L4
hard: false
prereqs: ["SE-06.02"]
cues: ["monolith", "modular monolith", "microservices", "distributed monolith", "bounded context", "database per service", "network fallacies", "when to split services"]
---

Few topics spark hotter debates than *"monolith vs microservices."* Understanding the middle ground—the **modular monolith**—cuts straight through the hype.

### Three deployment topologies compared

| dimension | **Big-Ball-of-Mud Monolith** | **Modular Monolith** | **Microservices** |
|---|---|---|---|
| Deployable units | 1 | **1** | many (5–500+) |
| Internal boundaries | tangled cross-imports | **strict enforced modules** | hard network process boundaries |
| Data ownership | shared free-for-all tables | **logical schema per module** | strict database-per-service |
| Cross-domain calls | in-process function call (ns) | in-process public API (ns) | HTTP/gRPC/queue (ms, can fail!) |
| Cross-domain transactions | ACID | **ACID** (same DB) | distributed sagas / eventual |
| Independent scaling/deploys | no | no | **yes** |
| Operational complexity | low | **low** | **very high** (tracing, mesh, CI/CD) |

### Why the Modular Monolith is the best default

A **modular monolith** gives you 80% of the *design* benefits of microservices (clear ownership, clean interfaces, easy future extraction!) at **5% of the operational cost**. Each business domain (`billing/`, `catalog/`, `shipping/`, `identity/`) exposes a narrow public API; direct cross-module table joins or internal imports are blocked by CI linter rules!

If `shipping` genuinely needs its own scaling profile or team two years later, extracting an already-clean module into a standalone service takes days—not a desperate rewrite!

### The Distributed Monolith anti-pattern

> [!watch] All the costs of microservices, none of the benefits!
> If splitting into 10 services still requires:
> - Deploying 4 services together in lockstep whenever one field changes,
> - Sharing the exact same database tables across services, or
> - Synchronous call chains `A -> B -> C -> D -> E` (where any single hiccup crashes the whole request!),
>
> you built a **distributed monolith**—far slower and harder to debug than a plain monolith!

### Remember the Fallacies of Distributed Computing

Every function call you replace with a network call stops being instantaneous and reliable: networks drop packets, latency spikes, clocks drift, retries duplicate requests, and upstream services go down! You immediately need **timeouts, retries with jitter, circuit breakers, idempotency keys, distributed tracing (`trace_id`), and schema versioning**.

### Legitimate reasons to extract a microservice
1. **Organizational scaling:** 50+ engineers stepping on each other in one deploy queue (*Conway's Law*).
2. **Radically different runtime/scaling needs:** e.g., a GPU video-transcoder or memory-heavy search index separated from the main web API.
3. **Strict security / compliance isolation:** isolating PCI cardholder handling into a locked-down vault service.
4. **Independent failure blast radius** for critical hot paths.

> [!pause] Pause and check
> Why is the **"database-per-service"** rule essential for real microservices—and what hard problem does it immediately create?
> <details class="answer">
> <summary>Reveal answer</summary>
> If two services share the same database tables, renaming a column breaks both teams silently and couples their deployments (distributed monolith). Owning separate databases preserves independent evolution, *at the cost* of losing single-DB ACID joins and transactions across services—requiring API composition, read projections, or async events/sagas!
> </details>
