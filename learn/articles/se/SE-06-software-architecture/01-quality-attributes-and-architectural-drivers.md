---
id: SE-06.01
title: "Quality attributes and architectural drivers"
level: L3
hard: false
prereqs: ["SE-02.02"]
cues: ["quality attributes", "architectural drivers", "trade-offs", "fitness function", "non-functional drivers", "blast radius", "complexity budget"]
---

Mark Richards and Neal Ford define software architecture as **the stuff that's hard to change later**. Choosing a variable name is reversible in 5 seconds; splitting one transactional database into six distributed services takes *years* to undo!

![Comparison of three software architecture styles: Layered Monolith, Hexagonal Ports and Adapters, and Event-Driven architecture.](img/overview.svg)

### Architecture is driven by trade-offs, not features

Almost any architectural style can implement *"users can buy books."* What differs drastically is the **quality attributes** ("-ilities") that emerge from the structure:

- **Modifiability / Evolvability:** how fast and safely can we add a new feature next quarter?
- **Scalability / Elasticity:** how gracefully does it handle 10× peak traffic?
- **Performance:** latency (p95/p99) and throughput under load.
- **Availability & Fault Isolation:** if the PDF generator crashes, can users still check out? (limiting **blast radius**).
- **Deployability & Testability:** can one team ship a small change 5× a day without coordinating 10 teams?
- **Operability & Simplicity:** how easy is it for a tired on-call engineer to diagnose at 3 AM?
- **Data Consistency & Security:** strict ACID vs eventual consistency; least-privilege boundaries.

### Every choice pays a tax (there is no free lunch)

| choosing this... | gains | sacrifices |
|---|---|---|
| Microservices | independent deploy & fault isolation | simplicity, ACID transactions, low latency |
| Caching (Redis) | 10× faster hot reads | staleness bugs, invalidation complexity, extra infra |
| Async Message Queue | smooths traffic spikes, decouples teams | immediate feedback, simple stack-trace debugging |
| Strong multi-region consensus | zero-loss global reads/writes | higher write latency, reduced partition availability |

### Architectural Fitness Functions

Instead of writing a 40-page architecture PDF that nobody reads again, express key rules as **automated checks run in CI** (**fitness functions**):
- *"Module `billing` may never import from module `shipping.internal`"* (import-linter / ArchUnit).
- *"Bundle size of web client must stay under 300 KiB gzipped."*
- *"No API endpoint p95 latency exceeds 250 ms in load test."*
- *"Zero circular dependencies between packages."*

When architecture is enforced by tests, invariants stay true even as the team grows from 4 to 40 engineers!

### Managing your complexity budget

Every team has a finite **innovation / complexity budget**. Spend it on what makes *your product* uniquely valuable—not on running Kubernetes, Kafka, and 12 custom frameworks for a 500-user CRUD app! Choosing "boring, proven technology" buys you speed and reliability for free.

> [!pause] Pause and check
> Why do architects say *"there are no best practices, only trade-offs"*?
> <details class="answer">
> <summary>Reveal answer</summary>
> Because a pattern that optimizes one quality attribute (e.g., microservices optimizing independent team deployments at 200 engineers) actively **harms** another (e.g., deployment simplicity and latency at 5 engineers). What is "best" depends completely on your context, scale, team size, and prioritized constraints.
> </details>
