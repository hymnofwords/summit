---
id: SE-04.03
title: "Integration, contract and end-to-end tests"
level: L3
hard: false
prereqs: ["SE-04.02"]
cues: ["integration testing", "Testcontainers", "contract testing", "consumer-driven contract", "end-to-end test", "E2E", "Playwright", "smoke test", "database migration test"]
---

Unit tests prove your logic is consistent with *your assumptions* about databases and APIs. **Integration, contract, and E2E tests** catch the ugly reality when those assumptions are wrong.

### Integration tests: verify real seams

Use integration tests wherever your code talks to an external protocol or engine whose semantics mocks cannot faithfully replicate:
- **Real database queries & constraints:** unique constraints, foreign keys, `NULL` semantics, triggers, locking/isolation, migrations! Don't test PostgreSQL queries solely against SQLite—SQL dialects diverge on JSON, arrays, types, and locking. Spin up an ephemeral real PostgreSQL container (e.g., **Testcontainers**) or dedicated test schema, and isolate each test by rolling back a transaction or truncating tables!
- **Serialization & HTTP handlers:** test status codes (`400`, `401`, `403`, `404`, `409`), content types, auth middleware, and pagination end-to-end against an in-process test server.
- **Third-party integrations:** run against a local HTTP stub server (WireMock) replaying recorded realistic responses—*never* hit live production APIs in CI!

*(Also always test **database migrations** in CI: apply from scratch AND apply on top of a previous-version snapshot with realistic sample rows!)*

### Contract testing (for multi-service APIs)

When Service A consumes Service B's HTTP API or Kafka event, running full E2E clusters of 15 microservices is slow and brittle. **Consumer-driven contract testing** (e.g., Pact) tests each side independently:
1. **Consumer (Service A)** writes down the exact request/response shape it relies on as a JSON **contract**.
2. **Provider (Service B)** runs that contract against its own API inside fast CI on every PR!

If Service B renames `user_name` $\to$ `username`, Service B's own CI catches the breaking contract immediately—*before* deploying!

### End-to-End (E2E) and smoke tests

E2E tests (e.g., Playwright, Cypress) drive the real deployed app through a headless browser: login $\to$ search $\to$ add to cart $\to$ checkout.

Keep E2E tests **strictly limited to 5–20 critical revenue/safety journeys** ("golden paths")! They are slow and sensitive to UI tweaks, network hiccups, and animations.
- Select elements by **accessible role/label** or dedicated `data-testid` attributes—never fragile CSS layout paths like `div > span:nth-child(3)`!
- Never use arbitrary `sleep(3000)`—wait explicitly for visible UI conditions or network idle!
- Run fast **post-deploy smoke tests** against production/staging right after rollout to verify health, DB connectivity, and core routes.

### Snapshot / Golden-master testing

For complex structured outputs (HTML reports, compiler ASTs, formatted diagnostics), **snapshot (golden) tests** compare actual output against a committed reference file. Handy for detecting unexpected diffs—*danger:* engineers sometimes blindly run `--update-snapshots` without reading the diff! Always review snapshot diffs carefully in PRs.

> [!pause] Pause and check
> Why is testing a PostgreSQL-backed repository against an in-memory SQLite database risky even though both speak SQL?
> <details class="answer">
> <summary>Reveal answer</summary>
> Dialects and storage engines differ substantially: type affinity (SQLite accepts strings inside `INTEGER` columns!), `NULL` sorting order, date/JSON/array functions, `ILIKE`, `RETURNING`, `FOR UPDATE` locking, and isolation levels. Tests can pass on SQLite while crashing or corrupting data in production PostgreSQL!
> </details>
