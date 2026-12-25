---
id: SE-04.02
title: "Unit testing and test doubles"
level: L2
hard: false
prereqs: ["SE-04.01"]
cues: ["test double", "dummy", "stub", "spy", "mock", "fake", "interaction testing", "state testing", "over-mocking", "dependency injection"]
---

Unit tests run fast and deterministically because they isolate logic from slow, unpredictable collaborators (databases, payment gateways, wall clocks, random generators). The substitute objects passed in place of real collaborators are generically called **test doubles** (Gerard Meszaros).

### The five kinds of test doubles

| double | behaviour | example |
|---|---|---|
| **Dummy** | filled in just to satisfy argument list; never actually used | passing `NullLogger()` when log output isn't relevant |
| **Stub** | returns pre-configured canned values on demand | `FixedClock("2026-12-25T10:00:00Z")` or `stub_fx_rate = 83.0` |
| **Fake** | simplified, working real implementation (not for prod) | `InMemoryUserRepo` backed by a Python `dict` or SQLite `:memory:` |
| **Spy** | real/stub object that records calls made to it | `email_spy.sent_messages` asserted after checkout |
| **Mock** | verifies *exact* expected call sequence, count, and args | `gateway.charge.assert_called_once_with(user_id=7, cents=500)` |

### State verification versus interaction verification

- **State testing:** call `checkout(cart)` and check the **final state / return value** (is the order stored in the fake repo? is the total right? was a receipt appended to `email_spy`?). Survives internal refactoring effortlessly!
- **Interaction testing (mocks):** assert *exactly which internal methods were called in what order with what arguments*. Very brittle when overused!

> [!watch] The classic over-mocking trap
> Imagine mocking `db.query` and asserting: `mock_db.execute.assert_called_once_with("SELECT * FROM users WHERE id = %s", (42,))`.
> 1. You rename a whitespace character or rewrite it as `SELECT id, name ...` $\implies$ **test breaks** even though the app is strictly better!
> 2. You write a **SQL syntax error** (`SELCT * FORM usrs`) $\implies$ **test still passes** because the mock never parsed SQL!
>
> **Rule:** Prefer **real pure objects > in-memory fakes > stubs/spies > strict mocks**. Reserve interaction mocks strictly for **external side-effect boundaries** where a real/fake alternative is impractical (e.g., verifying a payment API wasn't charged twice!).

### Making code cleanly testable (shallow seams)

Don't reach for monkey-patching internals (`@patch("app.service.helper_x")`). Pass collaborators explicitly (**dependency injection**, no heavy framework needed!):

```python
class OrderService:
    def __init__(self, repo, payment_gateway, clock):
        self._repo = repo
        self._payments = payment_gateway
        self._clock = clock
```

Now unit tests simply pass `InMemoryOrderRepo()`, `FakePaymentGateway()`, and `FixedClock(...)`—zero global monkey-patching, zero fragile import paths!

> [!pause] Pause and check
> You refactor a function to call `repo.find_many(ids)` (1 batch query) instead of calling `repo.find_one(id)` inside a loop (N queries). The observable output is identical and performance jumped 20×. Which style of test stays green, and which breaks?
> <details class="answer">
> <summary>Reveal answer</summary>
> A **state-based test** backed by an `InMemoryRepo` fake checks the final returned objects and stays **green**! An **interaction test** mocking `repo.find_one.assert_has_calls(...)` **breaks** immediately because it overspecified *how* the code talked to its collaborator rather than *what* outcome it produced.
> </details>
