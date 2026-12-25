---
id: SE-07.05
title: "SLOs, incident response and postmortems"
level: L4
hard: false
prereqs: ["SE-07.04"]
cues: ["SLI", "SLO", "SLA", "error budget", "burn rate", "incident response", "on-call", "alert fatigue", "runbook", "blameless postmortem", "5 Whys", "mitigate first"]
---

Even well-engineered systems fail eventually: a bad config push, a disk filling up, a third-party cloud outage. Reliability engineering turns scary chaos into calm, repeatable habits.

### SLIs, SLOs, SLAs, and Error Budgets

| term | meaning | example |
|---|---|---|
| **SLI** (Indicator) | measured quantitative metric of user experience | `% of GET /search requests succeeding with latency < 300 ms` |
| **SLO** (Objective) | internal target reliability over a rolling window | `99.9% over 30 days` |
| **SLA** (Agreement) | legal/contractual promise with financial penalties | `99.5% monthly uptime` (looser than SLO!) |
| **Error Budget** | `1 - SLO` — allowed unreliability before freezing risky features | `0.1%` of 30 days $\approx$ **43.2 minutes** (or 1,000 bad reqs per 1,000,000!) |

> [!why] Why 100% reliability is the wrong goal
> Chasing `100%` means *zero deploys, zero experiments, and infinite cost*—and users can't even tell `99.99%` from `100%` over their own flaky mobile network! The **error budget** aligns product and engineering: when budget is healthy, ship fast; when fast releases burn through the budget, pause features and invest in reliability!

### Fighting alert fatigue

- **Page humans ONLY for actionable user-impacting symptoms** (e.g., high SLO burn rate: *"at current error rate, we'll exhaust our 30-day budget in 2 hours!"*).
- Send slow/non-urgent warnings (disk 80% full in 5 days) to a ticket queue or chat channel—never wake someone up at 3 AM for something that can wait until 10 AM!
- Attach a concise **runbook link** to every paging alert: *what this means, first 3 commands to check, how to mitigate/rollback.*

### Calm incident response

1. **Acknowledge & assign roles** (even in a small team): **Incident Commander** (coordinates, keeps timeline, avoids getting tunnel-visioned in a terminal!), **Ops Lead** (investigates/mitigates), **Comms Lead** (updates status page & stakeholders every 15–30 min).
2. **Mitigate first, debug second!** Users care about service returning *now*—roll back, drain bad node, flip feature flag kill-switch, increase pool size. Capture forensic logs/dumps before killing crashed processes if safe.
3. **Verify recovery** via SLIs/metrics, not wishful thinking.

### Blameless postmortems

After any significant incident, write a concise **postmortem** focused on **systemic learning—never blaming individuals**:
- Assume every engineer acted sensibly given the tools, alerts, and information they had at the time (*"human error is a symptom, not a root cause"*).
- Include: **Impact & duration**, **Timeline (UTC)**, **Contributing factors**, **What went well / what got lucky**, and **Concrete action items** (with owner + due date) that prevent that entire *class* of failure!

> [!pause] Pause and check
> Why should an engineering team's internal **SLO** (e.g., 99.9%) be *stricter* than its customer-facing contractual **SLA** (e.g., 99.5%)?
> <details class="answer">
> <summary>Reveal answer</summary>
> A stricter internal SLO acts as an **early-warning buffer**! It gives engineers room to detect degradation, spend error budget, and fix systemic reliability problems *before* breaching the legal SLA and owing customer refunds or breaking trust.
> </details>
