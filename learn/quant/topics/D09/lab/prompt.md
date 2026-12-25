# Lab · Allocation by cases

Minimise 1/2 (0.04 w1^2 + 0.16 w2^2) with w1 + w2 = 1 and w1 <= cap.

1. Write `solve(cap)` that handles slack and tight cases and returns weights, lambda, mu.
2. Add `kkt_ok(...)` and test all four conditions with tolerances.
3. Compare mu with the change in objective for cap 0.70 to 0.71.
4. Add w2 <= cap2 and report infeasibility when the caps add to less than 1.
