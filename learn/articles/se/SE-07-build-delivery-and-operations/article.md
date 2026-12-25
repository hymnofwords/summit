## The 60-second version

Code isn't finished when it works on your laptop—it is finished when it **builds reproducibly**, passes **automated CI checks**, **deploys safely without downtime**, exposes **clear runtime telemetry**, and recovers gracefully when things break in production.

```text
Commit -> CI (lint + typecheck + tests + security scan + immutable artifact)
       -> CD (staging -> canary 5% -> 25% -> 100%, auto-rollback on SLO burn)
       -> Observe (structured logs + RED metrics + OpenTelemetry traces)
       -> Learn (SLOs / error budgets + blameless postmortems)
```

- Pin exact dependency versions with **lockfiles**, keep secrets out of images, and **build once, promote everywhere** ([[SE-07.01]]).
- Fast **CI/CD pipelines** automate verification and artifact promotion on every merge to `main` ([[SE-07.02]]).
- Decouple **deploy** from **release** using **feature flags**, **blue-green / canary rollouts**, and **expand-and-contract database migrations** ([[SE-07.03]]).
- Combine the three pillars of **observability**: **structured JSON logs**, **RED/USE metrics**, and **distributed traces** linked by `trace_id` ([[SE-07.04]]).
- Measure reliability with **SLIs/SLOs** and **error budgets**, run calm **incident response**, and write **blameless postmortems** fixing systems—not blaming humans ([[SE-07.05]]).

## Use this when

**"Works on my machine" breaks staging or prod.** Commit your lockfile, pin runtime versions, containerize cleanly, and stop rebuilding differently per environment ([[SE-07.01]]).

**Friday deploys terrify the entire team.** Shrink batch sizes, add automated CI gates, ship behind feature flags, and practice **one-click rollback** + expand-and-contract migrations ([[SE-07.02]], [[SE-07.03]]).

**Users report "it's slow" and you have no idea which service or SQL query caused it.** Add structured logs, latency histograms (p95/p99), and propagated `trace_id` spans ([[SE-07.04]]).

**Alerts wake engineers up every night for harmless blips.** Alert on **symptom-based SLO burn rates** (users feeling pain), not noisy raw CPU spikes ([[SE-07.05]]).

**Not this topic:** branching commands live in [[SE-01]]; writing unit/integration tests lives in [[SE-04]]; human code review and planning live in [[SE-08]].

### Why test the package twice?

A program passes every test on a developer's machine. The installed version opens with a blank page because a template was left out of the package. Which step could have caught this?

Build the package, install it into a clean environment and open a page that needs the template. This small smoke test exercises the files that will actually ship. Promote the same tested package to release. Rebuilding after the test creates another chance for the contents to change.

## When you're stuck on a problem like this

Follow the **deployment & incident safety checklist**:

1. **Before merging a schema change:** is it backward-compatible with the *previous* app version still running during rollout? If dropping/renaming a column, split into **expand -> migrate -> contract** ([[SE-07.03]]).
2. **During an active outage:** **mitigate first, debug second!** Roll back the latest deploy or flip the kill-switch flag before digging into root cause ([[SE-07.05]]).
3. **After recovery:** never close an incident with *"be more careful next time."* Add a durable system guard—test, limit, alert, runbook, or timeout! ([[SE-07.05]]).

## Cheat card

**Twelve-Factor highlights:**
- One codebase in Git, many deploys.
- Explicit dependencies pinned in lockfiles.
- Config (URLs, secrets) strictly via environment / secret manager—**never hard-coded in Git**.
- Logs written as structured streams to `stdout`.
- Fast graceful shutdown on `SIGTERM`.

**Three pillars of observability:**

| signal | best for | cost profile |
|---|---|---|
| **Metrics** (counters, gauges, histograms) | dashboards, alerting, trends, p95/p99 | cheap (watch label cardinality!) |
| **Structured Logs** (JSON lines) | rich event details, error context | moderate–high |
| **Traces** (spans + `trace_id`) | pinpointing latency across services/DB | sampled (1–10% + 100% errors) |

**DORA elite delivery metrics:** Deployment Frequency · Lead Time for Changes · Change Failure Rate · Mean Time to Restore (MTTR).
