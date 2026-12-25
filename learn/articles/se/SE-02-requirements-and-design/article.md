## The 60-second version

The most expensive software bug isn't a syntax error or a slow loop—it is **building the wrong system cleanly**. Requirements and design turn vague wishes into testable contracts, explicit **non-functional targets**, clean **domain boundaries**, and concise **design docs / ADRs** before you sink weeks into code.

```text
Stakeholder problem -> Elicit needs & constraints (FR + NFR)
                    -> Model domain & public contracts (invariants, errors, APIs)
                    -> Write short Design Doc + Alternatives Considered
                    -> Review early -> Build -> Record key decisions in ADRs
```

- Separate **problem** from proposed **solution** ("I need a CSV button" vs "I need to reconcile monthly totals in Excel"), and capture testable **acceptance criteria** ([[SE-02.01]]).
- Distinguish **functional requirements** (what it does) from measurable **non-functional requirements** (latency p99, availability, security, privacy, cost) ([[SE-02.02]]).
- Model core entities, **state transitions**, and **API contracts** explicitly—including error cases, pagination, versioning, and idempotency ([[SE-02.03]]).
- Write lightweight **design docs (RFCs)** before building non-trivial features, focusing heavily on **goals, non-goals, and alternatives rejected**, and freeze durable choices in **ADRs** ([[SE-02.04]]).

## Use this when

**Starting a new feature, service, or capstone project.** Spend 1 hour sketching goals, non-goals, edge cases, and contracts before writing code—it routinely saves days of rework ([[SE-02.01]], [[SE-02.04]]).

**Stakeholders keep changing their mind mid-sprint.** Unstated assumptions, missing acceptance criteria, or ambiguous edge cases weren't flushed out upfront ([[SE-02.01]]).

**Two teams keep breaking each other's endpoints or disagreeing on payload formats.** Write an explicit interface contract (OpenAPI/schema) covering nulls, pagination, error codes, and idempotency ([[SE-02.03]]).

**New teammates constantly ask *"why on earth did we build it this way?"*** Record irreversible choices and their context in short **Architecture Decision Records (ADRs)** inside Git ([[SE-02.04]]).

**Not this topic:** choosing system-wide styles (microservices vs modular monolith, event-driven) lives in [[SE-06]]; estimating sprints and running reviews lives in [[SE-08]].

### What counts as fast?

A student says the timetable should load quickly. One developer measures the first text on screen. Another stops the timer when every class is visible. Could both report accurate but different results?

Agree on the event the student cares about. For example, in 95 of 100 trials on the school network, today's classes should be readable within two seconds of tapping the timetable. That sentence supplies a start, a finish, conditions and a threshold. Now a test can settle whether the design meets the goal.

## When you're stuck on a problem like this

Run a 4-question sanity check on any vague spec:

1. **What is the smallest concrete example of success—and failure?** Write 3 `Given / When / Then` scenarios including an error case and an empty-input case ([[SE-02.01]]).
2. **Replace every fuzzy adjective with a number.** "Fast" $\to$ "p99 < 200 ms at 500 req/s". "Reliable" $\to$ "99.9% availability, RPO < 5 min" ([[SE-02.02]]).
3. **List explicit *Non-Goals*.** Saying what v1 will *not* do protects scope better than any deadline ([[SE-02.04]]).
4. **Ask "what happens on retry, duplicate request, partial failure, or bad clock?"** Designing those edges *in the contract* prevents nasty production patches later ([[SE-02.03]]).

## Cheat card

| artifact | purpose | typical length | lifespan |
|---|---|---|---|
| User story + AC | describe one user outcome + test cases | 5–15 lines | sprint/ticket |
| Functional req (FR) | *what* the system must do | bullet/table | evolves with product |
| Non-functional req (NFR) | *how well* (scale, security, SLA) | quantified metrics | architecture driver |
| Interface contract | exact API/event schema & errors | OpenAPI / Proto / SQL | versioned, long-lived |
| Design doc / RFC | evaluate options before coding | 1–5 pages | snapshot of thinking |
| ADR | record one key decision + rationale | 0.5–1 page in Git | immutable (superseded, never deleted) |

**Three golden rules:**
- *Separate the **what** from the **how*** during discovery.
- *Explicitly write **Non-Goals*** and ***Alternatives Considered*** in every design doc.
- *Every API that mutates state over a network should think about **idempotency**.*
