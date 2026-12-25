---
id: SE-06.05
title: "Boundaries, scalability and evolution"
level: L4
hard: false
prereqs: ["SE-06.03", "SE-06.04"]
cues: ["C4 model", "Conway's law", "inverse Conway maneuver", "strangler fig pattern", "horizontal scaling", "stateless service", "caching", "read replica", "sharding"]
---

No architecture stays frozen at launch. Successful systems outgrow their first database, add new teams, and replace legacy subsystems *while serving live traffic*.

### Communicating structure cleanly: the C4 Model

Skip ambiguous spaghetti diagrams. Simon Brown's **C4 Model** zooms in cleanly at four consistent levels:
1. **Context:** your system as one box, its users, and external systems (Stripe, SMTP).
2. **Container:** deployable runtime units (web SPA, API server, worker, PostgreSQL, Redis).
3. **Component:** major modules/ports inside one container.
4. **Code:** class/sequence diagram (only for tricky logic—generated or skipped most of the time).

Label every arrow with **protocol + intent** (e.g., `"JSON/HTTPS: charge card"`), never unlabelled lines!

### Conway's Law (and the Inverse Conway Maneuver)

> *"Organisations which design systems are constrained to produce designs which are copies of the communication structures of these organisations."* — Melvin Conway (1967)

If Frontend, Backend, and DBAs sit in three siloed teams, every tiny feature requires a 3-way handoff and rigid horizontal API boundaries. Apply the **Inverse Conway Maneuver**: align small cross-functional **stream-aligned teams** directly around independent business boundaries (*Checkout*, *Search*, *Identity*) so team autonomy reinforces clean modular architecture!

### Scaling ladder (climb one rung at a time!)

Don't jump straight to multi-region sharding on day 1. Climb in order of **lowest complexity per unit of scale**:
1. **Measure & fix obvious bottlenecks:** indexes ([[DB-04]]), N+1 queries ([[DB-07]]), slow loops.
2. **Scale vertically:** a bigger box with more RAM/NVMe is shockingly cheap and zero-code!
3. **Make app servers stateless & scale horizontally:** keep sessions in Redis/JWTs and uploads in object storage (S3) so multiple servers sit behind a load balancer.
4. **Add targeted caching & CDN:** cache hot immutable/semi-static reads; offload heavy work to async queues.
5. **Add database read replicas:** offload heavy reporting/reads (handling tiny replication lag!).
6. **Partition / shard data** *only* when a single primary writer truly hits ceiling—it is the hardest rung!

### Evolving legacy systems: the Strangler Fig pattern

Big-bang rewrites (*"freeze features for 12 months while we rewrite v2!"*) almost always fail—the old system keeps moving, and v2 ships missing 50 invisible edge cases.

Instead, use the **Strangler Fig pattern**:
1. Put a routing proxy/facade in front of the legacy system.
2. Build **one small slice** (e.g., `/api/search` or `/checkout`) in the new architecture.
3. Route 1% $\to$ 10% $\to$ 100% of traffic for *that slice* to the new system (comparing outputs in shadow mode if risky!).
4. Repeat slice by slice until the legacy system handles zero routes and can be cleanly retired!

> [!pause] Pause and check
> Why must application servers become **stateless** (no local in-memory user sessions or uploaded files on local disk) before scaling horizontally behind a load balancer?
> <details class="answer">
> <summary>Reveal answer</summary>
> A load balancer sends consecutive requests from the same user to **different** server instances. Any session or file stored in Server A's local RAM/disk vanishes when the next request hits Server B (or when Server A restarts during a deploy!). Externalizing state to a shared database, cache (Redis), or object store lets instances be added, replaced, or killed freely.
> </details>
