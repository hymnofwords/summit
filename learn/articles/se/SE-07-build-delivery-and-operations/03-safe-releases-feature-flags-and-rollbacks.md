---
id: SE-07.03
title: "Safe releases, feature flags and rollbacks"
level: L3
hard: false
prereqs: ["SE-07.02"]
cues: ["blue-green deployment", "canary release", "rolling deployment", "feature flag", "kill switch", "rollback", "graceful shutdown", "expand and contract", "database migration"]
---

Deploying code is boring when you **decouple deploying (pushing bytes to servers) from releasing (exposing features to users)**—and when every step has an instant escape hatch!

### Deployment strategies compared

| strategy | how it rolls out | rollback speed | extra infra cost | best for |
|---|---|---|---|---|
| **Rolling update** | replace instances a few at a time (old + new coexist!) | slow–medium (roll forward/re-replace) | minimal | standard stateless apps |
| **Blue-Green** | boot full new fleet ("Green") beside old ("Blue"); flip load balancer | **instant** (flip LB back!) | 2× fleet briefly | fast clean cutover |
| **Canary release** | route 1% $\to$ 5% $\to$ 25% $\to$ 100% of traffic to new version while watching errors/latency | **instant** (drop weight to 0%) | tiny | high-risk customer paths |
| **Shadow / Dark launch** | mirror real read traffic to new version; discard responses | zero user risk | extra compute | rewriting hot search/pricing engines |

Always implement **graceful shutdown** (`SIGTERM` handler): stop accepting new requests via readiness probe failure, finish in-flight requests for a few seconds, flush telemetry/buffers, close DB pools cleanly, and exit `0`!

### Feature flags (toggles)

A **feature flag** wraps unfinished or risky code behind a runtime boolean/percentage rule (`if flags.enabled("new_checkout", user_id):`).
- **Release flags:** merge incomplete features to `main` daily safely (powers trunk-based dev, [[SE-01.05]]!).
- **Ops kill switches:** disable expensive recommendations or flaky external integrations instantaneously during traffic spikes!

> [!watch] Clean up old flags!
> Unremoved feature flags create exponential combinations ($2^{20}$ untested states!) and dead code branches. Assign **every temporary release flag an owner and expiration date**—delete it in a PR right after 100% rollout stabilizes!

### Zero-downtime database migrations (Expand & Contract!)

During rolling/canary deploys, **old code (v1) and new code (v2) hit the same database simultaneously**. Running `ALTER TABLE users RENAME COLUMN name TO full_name` crashes every v1 pod instantly!

Instead, split breaking schema changes into **three separate deploys** (**expand and contract**):
1. **Expand:** add nullable `full_name` column (keep `name` untouched). Deploy code that **writes both** columns and reads `full_name` falling back to `name`.
2. **Backfill:** copy historical `name -> full_name` in small batched chunks (avoiding long table locks!), then add `NOT NULL` safely (using `NOT VALID` + `VALIDATE CONSTRAINT` in PostgreSQL!).
3. **Contract:** deploy code reading/writing *only* `full_name`; in a final release, drop `name`!

*(Also note: creating an index on a huge live PostgreSQL table must use `CREATE INDEX CONCURRENTLY` so writers aren't blocked!)*

> [!pause] Pause and check
> Why is rolling back **application code** instant, while rolling back a destructive **database migration** (`DROP COLUMN`) is catastrophic?
> <details class="answer">
> <summary>Reveal answer</summary>
> Code artifacts are immutable—switching the load balancer back to image `v1` restores exact old binaries in seconds. A destructive `DROP COLUMN` irreversibly destroys user data that `v1` (and even `v2`!) needed; recovering requires restoring from backup and losing writes since the drop. Delay destructive drops until a later **contract** release *after* old code is fully gone!
> </details>
