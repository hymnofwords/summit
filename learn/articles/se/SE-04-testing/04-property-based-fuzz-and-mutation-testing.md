---
id: SE-04.04
title: "Property-based, fuzz and mutation testing"
level: L4
hard: true
prereqs: ["SE-04.03"]
cues: ["property-based testing", "QuickCheck", "Hypothesis", "shrinking", "fuzz testing", "AFL", "libFuzzer", "mutation testing", "mutant", "differential testing", "invariant"]
---

Example-based tests check the **5 inputs you remembered to think of**. What about the weird input nobody thought of—an empty string with a null byte, a negative zero, a 100-character Unicode combining mark, or an integer right at `INT_MAX`?

### Property-based testing (QuickCheck / Hypothesis)

Instead of hard-coding `(input, expected_output)` pairs, you declare **general invariants (properties)** that must hold for *every* valid input—and let a generator throw hundreds of randomized, adversarial cases at your code!

```python
from hypothesis import given, strategies as st

@given(st.lists(st.integers()))
def test_sort_properties(xs):
    ys = my_sort(xs)
    assert len(ys) == len(xs)                               # preserves length
    assert sorted(ys) == ys                                 # non-decreasing
    assert all(ys.count(v) == xs.count(v) for v in set(xs)) # permutation
```

**Shrinking** is the magic superpower: when Hypothesis finds a failing 47-element list full of ugly numbers, it automatically simplifies it down to the **smallest minimal counterexample**—like `[1, 0]`!

#### Five universal properties to look for
1. **Round-trip (invertibility):** `decode(encode(x)) == x`, `decompress(compress(b)) == b`.
2. **Idempotency:** `normalize(normalize(s)) == normalize(s)`, `dedup(dedup(xs)) == dedup(xs)`.
3. **Differential (oracle) testing:** compare your fast tricky implementation against a dead-simple slow brute-force reference (`fast_median(xs) == naive_sort_median(xs)`)!
4. **Conservation / algebraic invariants:** sum of split payments equals total; balances sum to zero; tree size equals `1 + left + right`.
5. **No crash / valid domain:** for *any* arbitrary bytes, parser returns either a valid AST or a typed `ParseError`—never an unhandled crash or infinite loop!

### Coverage-guided fuzzing

**Fuzzing** (libFuzzer, AFL++, Go native fuzzing) is property testing supercharged for **binary/text parsers, decoders, and security boundaries**. The fuzzer instruments your compiled code to see which **basic-block branches** each input reaches, mutates inputs that unlock *new* code paths, and runs **millions of inputs per second** to uncover buffer overflows, panics, quadratic regex DoS, or assertion failures! Save every discovered crash input permanently as a regression test.

### Mutation testing: testing your tests!

How do you know your test suite isn't full of weak tests with no real assertions? **Mutation testing** automatically injects tiny synthetic bugs (**mutants**) into your production code—one at a time:
- Flip `>` to `>=`, `+` to `-`, `and` to `or`.
- Return `None` or delete a statement.

Then it runs your test suite against each mutant:
- **Mutant killed** (at least one test failed): great—your tests noticed the bug!
- **Mutant survived** (all tests stayed green!): **blind spot!** Either a missing test/assertion or dead redundant code.

Tools include `mutmut` (Python), Stryker (JS/TS/C#), and PIT (Java). Because it runs the suite many times, apply it selectively to critical business modules rather than the whole repo on every PR.

> [!pause] Pause and check
> Suppose a module has **100% line coverage**, yet mutation testing reveals that flipping `balance >= amount` to `balance > amount` survives. What is missing?
> <details class="answer">
> <summary>Reveal answer</summary>
> Line coverage only proves the line *executed*—not that its **boundary** was verified! No test exercised the exact equality case **`balance == amount`** (withdrawing your entire balance down to `0`). Adding that exact boundary test kills the mutant immediately!
> </details>
