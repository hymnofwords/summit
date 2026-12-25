## The 60-second version

**Software architecture** is the set of **hard-to-reverse structural decisions**: how a system splits into components, where data lives, how components communicate, and which **quality attributes** (modifiability, latency, reliability, team autonomy) get prioritized over others. There is no "best architecture"—only **least-worst trade-offs** for your team and workload!

```text
Start simple:   Modular Monolith (strict module boundaries + one DB + local ACID)
Scale cleanly:  Add caches, read replicas, async queues/outbox, vertical scaling
Split ONLY for: independent team ownership, isolated failure/scaling, or hard compliance
```

- Architecture is driven by **quality attributes** and **trade-offs**, never fashion ([[SE-06.01]]).
- **Layered** architecture separates UI/API $\to$ domain $\to$ storage; **Hexagonal (Ports & Adapters)** points all dependencies **inward** toward pure domain rules ([[SE-06.02]]).
- **Modular monoliths** give clean boundaries *without* distributed-systems pain; prematurely splitting into microservices creates a **distributed monolith** ([[SE-06.03]]).
- **Event-driven** designs decouple producers and consumers asynchronously—use the **transactional outbox** to avoid dual-write bugs, and treat **CQRS / Event Sourcing** carefully ([[SE-06.04]]).
- Evolve legacy systems safely with the **Strangler Fig** pattern, **C4 diagrams**, **fitness functions**, and **Conway's Law** awareness ([[SE-06.05]]).

## Use this when

**Starting a new product with 2–15 engineers.** Build a **modular monolith** with strict internal package boundaries, clean ports around external SDKs, and a single PostgreSQL database ([[SE-06.02]], [[SE-06.03]]).

**An existing monolith feels tangled and deployments scare everyone.** Enforce module boundaries first and separate domain logic from DB/HTTP frameworks—*don't* jump straight to 20 microservices! ([[SE-06.03]], [[SE-06.05]]).

**Integrating unreliable webhooks, emails, or multi-service workflows.** Decouple slow/flaky side effects onto a durable queue using the **transactional outbox** and idempotent consumers ([[SE-06.04]]).

**Explaining a complex system to new engineers or stakeholders.** Draw **C4 diagrams** (Context $\to$ Container $\to$ Component) instead of spaghetti box-and-line drawings ([[SE-06.05]]).

**Not this topic:** individual class/function patterns live in [[SE-05]]; CI/CD pipelines, rollouts, and observability live in [[SE-07]].

### Where does a booking finish?

A cinema saves a ticket and then sends a confirmation email. The email service is slow. Should the customer have to wait before learning that the seat is theirs?

The booking service can save the reservation and a durable request to send email together. A worker handles the email later. The screen can show the booking reference immediately. Now consider a worker that retries after a crash. The design needs a way to recognise an already handled request so retries do not repeatedly notify the customer.

## When you're stuck on a problem like this

Ask the four architectural pressure questions:

1. **What quality attribute is actually hurting today?** (Deploy speed? Team stepping on toes? CPU bottleneck? Blast radius?) Never adopt a distributed style without naming the exact pain it solves ([[SE-06.01]]).
2. **Where does the source of truth live?** Every piece of mutable data should have **one owning module/service** ([[SE-06.03]]).
3. **What happens when network call #2 fails after write #1 succeeds?** Design timeouts, retries, idempotency, or outbox queues *before* splitting across processes ([[SE-06.04]]).
4. **Can you enforce this boundary automatically?** Add import-linter rules or architecture tests so boundaries don't silently erode! ([[SE-06.05]]).

## Cheat card

| style | strength | main cost / failure mode |
|---|---|---|
| **Layered** | simple, familiar, fast start | DB-centric drift; thin pass-through layers |
| **Hexagonal / Clean** | domain isolated & testable; swap adapters easily | extra boilerplate for trivial CRUD |
| **Modular Monolith** | clean boundaries + ACID + 1 deploy | single runtime blast radius; requires boundary discipline |
| **Microservices** | independent team deploys, polyglot, fault isolation | network latency, partial failure, distributed tracing, ops cost |
| **Event-Driven** | loose coupling, burst buffering, async fan-out | eventual consistency, duplicate events, hard end-to-end debugging |
| **CQRS / Event Sourcing** | full audit history, independent read models | steep complexity; schema evolution of old events is hard |

**Three timeless laws:**
- *Everything in architecture is a **trade-off**.*
- *Keep boundaries **logical** (modules) until team or scaling pressure proves they must become **physical** (network services).*
- ***Conway's Law:** systems mirror the communication structure of the organisation building them.*
