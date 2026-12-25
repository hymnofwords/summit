# Lab · Depletion by matrix and simulation

1. Solve h(n) for N = 4, p = 0.4 by linear equations.
2. Simulate 100,000 paths and compare, with a standard error.
3. Compute P(a, b) for the race and check the table.
4. Make removals arrive in random sizes 1 to 5. How far off is the unit-size formula?
5. Let the cancel chance rise when the queue is small: define explicitly `p_join(q) = 0.25` when `q == 1` and `p_join(q) = 0.40` for `q ≥ 2` (so removal chance is `0.75` at `q = 1`, `0.60` for `q ≥ 2`). Recompute the depletion probabilities `h(1), h(2), h(3)` and compare with simulation.
