---
id: SE-02.02
title: "Functional and non-functional requirements"
level: L2
hard: false
prereqs: ["SE-02.01"]
cues: ["functional requirement", "non-functional requirement", "NFR", "latency p99", "throughput", "availability", "RPO", "RTO", "security", "compliance", "back-of-the-envelope"]
---

- **Functional requirements (FR)** describe **what** the system does: inputs, outputs, rules, and state changes (*"Users can reset passwords via a 15-minute single-use email token."*).
- **Non-functional requirements (NFR)**—also called **quality attributes**—describe **how well** the system must operate and what constraints bind it (*"Password reset completes within p95 < 400 ms, rate-limited to 5 requests/hour per IP, tokens stored only as SHA-256 hashes."*).

Teams routinely fail because they spec every button (FR) and forget NFRs until launch day—when latency spikes, backups don't restore, or an auditor blocks release!

### Essential NFR checklist (with quantifiable units)

| category | concrete question to quantify | example target |
|---|---|---|
| **Latency** | How fast at **p50, p95, p99**? (never use averages alone!) | p95 < 200 ms, p99 < 500 ms |
| **Throughput & Scale** | Peak reads/writes per sec? Data growth per year? | 2,000 RPS peak; 500 GiB/yr |
| **Availability (SLA/SLO)** | How much downtime per month is acceptable? | 99.9% ($\approx$ 43 min/mo downtime) |
| **Durability & Recovery** | **RPO** (max acceptable data loss) & **RTO** (max restore time)? | RPO $\le$ 5 min, RTO $\le$ 30 min |
| **Consistency** | Can users briefly see stale data after a write? | read-your-writes on profile; eventual on view counts |
| **Security & Privacy** | AuthN/AuthZ, encryption, PII retention, GDPR deletion? | TLS 1.3, RBAC, 90-day log retention |
| **Observability** | Logs, metrics, alerts, audit trail? | audit log for all admin edits |
| **Operability & Cost** | Monthly cloud budget? Deploy without downtime? | < \$500/mo; zero-downtime migrations |

> [!why] Why averages hide terrible user experiences
> If 99 requests take 10 ms and 1 request takes 10,000 ms, the **average** is ~110 ms—yet 1% of users wait 10 full seconds! On a page firing 20 backend calls, $1 - 0.99^{20} \approx 18\%$ of page loads hit at least one slow tail call! Always specify **tail percentiles (p95 / p99)**.

### Quick back-of-the-envelope capacity math

Before picking a distributed cluster, multiply real numbers:
- 1,000,000 daily active users $\times$ 20 requests/day = $2 \times 10^7$ req/day.
- Divide by $86{,}400 \approx 10^5$ sec/day $\implies$ **~230 req/s average**.
- Peak traffic is often 3×–5× average $\implies$ **~1,000 req/s peak**.
- 2 KiB average JSON record $\times$ 1M records/day $\approx$ **2 GiB/day** ($\approx$ 730 GiB/year).

A single well-tuned PostgreSQL server comfortably handles thousands of simple reads/writes per second and terabytes of data—back-of-the-envelope math saves you from over-engineering!

### Recognising conflicts between NFRs

You cannot maximize every NFR simultaneously. Strong consistency raises latency; tight security adds friction; five-nines availability (`99.999%`, only **5.26 minutes/year** of downtime!) costs dramatically more than three-nines (`99.9%`). Make trade-offs **explicit** so stakeholders knowingly choose where to spend money and complexity.

> [!pause] Pause and check
> Distinguish **RPO** and **RTO** for a database backup plan. If backups run once every 24 hours at midnight and restoring takes 2 hours, what are your RPO and RTO?
> <details class="answer">
> <summary>Reveal answer</summary>
> **RPO (Recovery Point Objective)** is how much *data* you can lose: up to **24 hours** (a crash at 11:55 PM loses everything since midnight). **RTO (Recovery Time Objective)** is how long *downtime* lasts while recovering: **2 hours** to restore and verify the backup.
> </details>
