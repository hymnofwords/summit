## The 60-second version

Automated tests exist for one reason: **confidence to change code quickly without breaking users**. Good test suites balance fast, deterministic **unit tests** at the base, real **integration/contract tests** across database and API seams, and a tiny handful of **end-to-end (E2E)** checks on critical user journeys—strengthened by **property-based testing** and **fuzzing** for tricky logic.

```text
         /  E2E   \         <- few, slow, high confidence on critical paths
        /----------\
       / Integration\       <- real DB/HTTP/contracts (Testcontainers!)
      /--------------\
     /   Unit Tests   \     <- many, milliseconds, test behaviour not internals
    /------------------\
```

- Structure every test around **Arrange, Act, Assert (AAA)** and test **observable behaviour**, not private implementation steps ([[SE-04.01]]).
- Know your **test doubles** (**dummy, stub, spy, mock, fake**)—prefer **real objects or simple in-memory fakes** over brittle interaction mocks ([[SE-04.02]]).
- Verify real SQL queries, migrations, serialization, and HTTP boundaries with **integration** and **consumer-driven contract** tests ([[SE-04.03]]).
- Catch edge cases humans forget with **property-based testing** (Hypothesis/QuickCheck), **coverage-guided fuzzing**, and **mutation testing** ([[SE-04.04]]).
- Eliminate **flaky tests** ruthlessly (fake clocks, seeded RNG, isolated state) and treat **code coverage** as a map of *untested gaps*, never a vanity metric ([[SE-04.05]]).

## Use this when

**A refactor breaks 30 tests even though the app still works perfectly.** Your tests are over-coupled to internal method calls (mock abuse) instead of observable inputs and outputs ([[SE-04.01]], [[SE-04.02]]).

**Bugs keep happening strictly in SQL queries, JSON serialization, or HTTP status codes.** Unit tests mocked out the DB and HTTP layers—add real **integration tests** against ephemeral SQLite/PostgreSQL containers ([[SE-04.03]]).

**Writing parsers, serializers, schedulers, or numeric/pricing algorithms.** Use **property-based tests** (`decode(encode(x)) == x`) and **fuzzers** to discover weird crash inputs automatically ([[SE-04.04]]).

**CI fails randomly 1 out of 10 runs and engineers reflexively click "Rerun".** Quarantine and fix the root cause (shared state, wall clock, race, unseeded randomness)—flaky tests poison trust in the whole suite ([[SE-04.05]]).

**Not this topic:** running test suites automatically on every pull request lives in [[SE-07]]; writing code in a testable pure-core style starts in [[SE-03]].

### The first paid delivery

Delivery is free on orders of at least 500 rupees. A test with 800 passes. Could the implementation still be wrong?

Try 499, 500 and 501 assuming whole rupees. Both a strict greater-than comparison and an inclusive comparison agree at 499 and 501. They disagree at exactly 500. The middle test catches the mistake, and the neighbours tell you which direction the rule changes. Pick examples where plausible implementations give different answers.

## When you're stuck on a problem like this

Diagnose any weak test suite with four questions:

1. **Would this test *catch* a real bug if I flipped `<` to `<=`?** If not (weak or missing assertion), tighten it—or verify with **mutation testing** ([[SE-04.04]]).
2. **Would this test *stay green* if I renamed a private helper?** If not, stop asserting internal calls and test public behaviour! ([[SE-04.01]], [[SE-04.02]]).
3. **Is every test independent and deterministic?** Running tests in random order or twice in parallel must give the exact same result ([[SE-04.05]]).
4. **How fast is the inner feedback loop?** Keep unit tests under a few seconds so developers actually run them on every save!

## Cheat card

| test double | what it does | use when |
|---|---|---|
| **Dummy** | placeholder passed only to satisfy a signature | parameter unused by test |
| **Stub** | returns canned answers to calls | controlling indirect inputs (e.g., clock, rate lookup) |
| **Fake** | working lightweight implementation (e.g., in-memory dict repo) | **best default** for DB/filesystem seams! |
| **Spy** | records calls/args made to it | checking an outbound event/email was emitted |
| **Mock** | pre-programmed expectations failing if calls differ | verify essential external side-effect contract (use sparingly!) |

**Rule of thumb:**
- *Write tests that read like specifications:* `test_expired_coupon_is_rejected()`.
- *One bug fix = one regression test* written *before* the fix so you watch it fail first.
- *Don't mock what you don't own* without a thin adapter + contract/integration test!
- *High coverage does NOT prove high quality*—assertions determine whether bugs get caught.
