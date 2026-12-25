---
id: SE-02.04
title: "Design docs, ADRs and trade-off analysis"
level: L3
hard: false
prereqs: ["SE-02.03"]
cues: ["design doc", "RFC", "ADR", "Architecture Decision Record", "alternatives considered", "non-goals", "trade-off matrix", "rollout plan", "one-way door", "two-way door"]
---

A **design doc** (sometimes called an **RFC**—Request for Comments) is *not* corporate bureaucracy. It is a crisp 1–5 page document written **before** building a risky or multi-week change so smarter teammates can spot blind spots in 15 minutes instead of during a production outage!

### When to write a design doc (and when not to)

Use Bezos's **one-way door vs two-way door** heuristic:
- **Two-way door** (reversible, local refactor, renaming a helper, small UI tweak): just open a small PR and ship.
- **One-way door** (new database, public API contract, auth model, cross-team schema, hard-to-reverse migration): write a design doc and collect feedback early!

### Anatomy of a high-signal design doc

1. **Context & Problem:** 1–2 paragraphs explaining what hurts today and *why now*.
2. **Goals:** concrete measurable outcomes this design must achieve.
3. **Non-Goals:** explicitly list tempting adjacent features you are *not* solving in this milestone!
4. **Proposed Design:** high-level diagram, key data/schema changes, API contracts, failure handling (timeouts, retries, idempotency), security, and observability.
5. **Alternatives Considered (the single most valuable section!):** list 2–3 serious options—including *"do nothing / extend the existing system"*—and explain honestly *why* you rejected them.
6. **Trade-offs & Risks:** what gets worse because of this choice? What could go wrong?
7. **Rollout, Migration & Rollback Plan:** how to ship safely (feature flags, backfill, rollback trigger).

### Weighted trade-off table example

| criterion (priority) | Option A: PG `tsvector` | Option B: Dedicated OpenSearch |
|---|---|---|
| Typo tolerance & ranking (high) | basic (needs `pg_trgm`) | excellent (BM25 + fuzzy FST) |
| Operational overhead (high) | **zero extra infra** | new cluster, backups, dual-write sync |
| Transactional consistency (med) | **immediate ACID** | eventual (sync lag) |
| Scale to 500M docs (low today) | strained | scales horizontally |

*Decision for v1:* Option A (meets today's 100k-doc catalog with zero extra operational burden; revisit Option B if typo/relevance metrics fall short or docs pass 10M).

### Architecture Decision Records (ADRs)

Design docs grow stale after launch as code evolves. An **ADR** is a tiny **immutable** markdown file committed right inside `docs/adr/0007-use-pg-tsvector-for-search.md`:

```text
# ADR-0007: Use PostgreSQL tsvector for v1 catalog search
Date: 2026-12-25
Status: Accepted (supersedes ADR-0003)

## Context
Catalog has ~120k items; product wants keyword search within 250 ms p95.
Operating a separate search cluster adds on-call burden for a 4-person team.

## Decision
Use PostgreSQL generated tsvector column + GIN index + pg_trgm for titles.

## Consequences
+ Zero sync lag, single backup pipeline, transactional updates.
- Weaker relevance tuning than BM25; revisit if catalog exceeds 10M items.
```

Never edit history to hide why an old choice was made! When a decision changes two years later, add **ADR-0019** and mark ADR-0007 as `Superseded by ADR-0019`.

> [!pause] Pause and check
> Why is the **"Alternatives Considered"** section often more useful to reviewers than the proposed solution itself?
> <details class="answer">
> <summary>Reveal answer</summary>
> It proves the author genuinely explored simpler options (including reusing existing infrastructure), exposes the exact assumptions and priorities driving the choice, and stops reviewers from spending half the meeting asking *"did you think about just doing X?"*
> </details>
