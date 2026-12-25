---
id: SE-04.05
title: "Testability, flaky tests and coverage"
level: L3
hard: false
prereqs: ["SE-04.02", "SE-04.03"]
cues: ["flaky test", "code coverage", "line coverage", "branch coverage", "test isolation", "fake clock", "deterministic tests", "Goodhart's law", "quarantine"]
---

A test suite that passes 99% of the time when code is fine—and fails randomly 1% of the time—quietly destroys engineering culture. Once developers expect red CI to be noise, **real bugs slip right through** behind *"oh, that test is just flaky, hit rerun."*

### Top causes of flaky tests (and exact fixes)

| root cause | symptom | permanent fix |
|---|---|---|
| **Wall clock / timezone** | fails at midnight, month-end, DST, or leap day | inject a `Clock` interface fixed to a known UTC instant |
| **Sleeps & timing races** | `sleep(0.1)` passes locally, fails on busy CI | poll/await explicit condition or event latch with timeout |
| **Shared mutable state / order dependence** | passes alone, fails in full suite or parallel run | fresh DB transaction/tempdir per test; zero global caches |
| **Unseeded randomness** | fails once every 50 runs | seed RNG explicitly and log seed on failure |
| **Live external network** | fails when third-party API blips or rate-limits | stub/record HTTP seam; isolate real external checks |
| **Floating-point exact equality** | `0.1 + 0.2 != 0.3` | use `pytest.approx` / epsilon, or integer minor units / `Decimal` |

### Policy for handling flakes

1. **Detect:** track flaky rate in CI (e.g., failing then passing on retry of the exact same commit).
2. **Quarantine immediately:** move confirmed flakes out of the merge-blocking gate with a tracked ticket/owner so they stop blocking everyone *and* stop training engineers to ignore red builds.
3. **Fix or delete:** a permanently quarantined test is pure overhead—either fix its determinism or delete it after finding the root cause.

*(Pro tip: run your test suite with **shuffled order** and **parallel workers** periodically to flush out hidden shared-state leaks!)*

### Code coverage: useful map, terrible target

**Line coverage** measures what percentage of lines executed during tests. **Branch coverage** is stronger—checking whether *both* the `true` and `false` arms of every `if` ran (a line `if a and b:` hits 100% line coverage even if `b` was never false!).

> [!watch] Goodhart's Law on coverage mandates
> *"When a measure becomes a target, it ceases to be a good measure."*
> Forcing teams to hit 100% line coverage produces useless "assertion-free" tests exercising trivial getters and dead boilerplate just to satisfy CI!
>
> **Healthy usage:** inspect **diff coverage** (did this PR test the new/changed branches?) and use coverage maps to ask *"which critical error path did I forget?"*—not as a blind vanity score. Around 70–85% meaningful coverage of core logic (plus strong property/integration tests on risky modules) beats 99% shallow tests every time.

> [!pause] Pause and check
> A team enables automatic CI retries (`retry=3`) on all failing tests to reduce developer complaints. What hidden danger does that introduce?
> <details class="answer">
> <summary>Reveal answer</summary>
> Blanket retries **mask real intermittent concurrency/race bugs** inside production code, double/triple CI runtime on genuine failures, and hide growing flakiness until it hits production! Better: log & alert on every retry and fix/quarantine flakes aggressively.
> </details>
