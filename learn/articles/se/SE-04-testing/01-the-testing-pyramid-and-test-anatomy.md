---
id: SE-04.01
title: "The testing pyramid and test anatomy"
level: L2
hard: false
prereqs: ["SE-03.02"]
cues: ["testing pyramid", "testing trophy", "Arrange Act Assert", "Given When Then", "unit vs integration vs E2E", "DAMP vs DRY", "regression test", "TDD", "red green refactor"]
---

Remember Dijkstra's famous line: *"Program testing can be used to show the presence of bugs, but never to show their absence."* Even so, a well-designed automated test suite is the single highest-leverage safety net in software engineering—turning scary rewrites into routine, verified edits.

![The Testing Pyramid showing Unit tests at the fast, low-cost base, Integration tests in the middle, and End-to-End tests at the high-fidelity tip.](img/overview.svg)

### The Testing Pyramid (and the Testing Trophy)

Mike Cohn's **Testing Pyramid** organizes tests along three axes: **speed, isolation, and fidelity**:

| layer | scope | speed | maintenance cost | primary value |
|---|---|---|---|---|
| **Unit** | single function/class/module, no real network/disk | ~1–10 ms | very low | dense coverage of logic, branches, edge cases |
| **Integration** | 2+ components wired together (e.g., service + real DB) | ~50 ms–2 s | medium | catches SQL bugs, serialization, config, wiring |
| **End-to-End (E2E)** | full running app through browser/API | ~5–60 s | high (brittle!) | verifies critical user journeys work together |

*(For frontend/API-heavy web services, Kent C. Dodds popularized the **Testing Trophy**: investing slightly heavier weight in **integration tests** plus static types/linters, because modern containerized databases make integration tests fast while giving far higher fidelity than heavily mocked unit tests!)*

Avoid the **"Ice-Cream Cone" anti-pattern**: almost zero unit tests, tons of slow flaky UI E2E tests taking 45 minutes in CI that everyone ignores.

### Anatomy of a crystal-clear test: Arrange, Act, Assert

```python
def test_apply_coupon_clamps_total_at_zero():
    # Arrange: set up minimal, explicit inputs
    cart = Cart(subtotal_cents=300)
    coupon = Coupon(code="FLAT500", flat_discount_cents=500, expired=False)

    # Act: run the single behaviour under test
    result = apply_coupon(cart, coupon)

    # Assert: check the observable outcome
    assert result.discount_cents == 300
    assert result.total_cents == 0
```

Notice **three virtues**:
1. **Descriptive name:** states scenario + expected outcome (`test_<action>_<condition>_<outcome>`).
2. **DAMP over DRY:** test code favours **D**escriptive **A**nd **M**eaningful **P**hrases over clever abstraction helpers. A reader inspecting a failing test should understand it in 5 seconds *without* scrolling through four fixture files!
3. **Zero hidden logic:** never put `if` branches or loops calculating the expected answer using the same formula as the production code (you'll just duplicate the bug!).

### Test-Driven Development (TDD): Red -> Green -> Refactor

TDD flips the order:
1. **Red:** write a tiny failing test defining the desired behaviour (run it and *verify it fails for the right reason!*).
2. **Green:** write the simplest code to make it pass.
3. **Refactor:** clean up duplication/naming while keeping tests green.

Even if you don't practice strict TDD everywhere, **always reproduce a bug with a failing test *before* writing the fix**—otherwise you're never 100% sure your test actually catches that bug!

> [!pause] Pause and check
> Suppose a test checks `assert calculate_tax(100) == 100 * TAX_RATE`, where `TAX_RATE` is imported from production code. Why is this a weak test?
> <details class="answer">
> <summary>Reveal answer</summary>
> It **tautologically duplicates the implementation**! If someone accidentally changes `TAX_RATE` from `0.18` to `1.8`, or uses the wrong rounding rule, the test still passes blindly. Hard-code concrete expected values computed independently (e.g., `assert calculate_tax(100_00) == 18_00`)!
> </details>
