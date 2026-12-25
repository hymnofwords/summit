# Lab · One problem, three solvers

Fit b in [0, 1] to x = (1,2,3), y = (2,3,5) with loss half the sum of squares.

1. Grid search with step 0.001.
2. Projected gradient descent with alpha = 0.05. Record the status and iteration count.
3. A library solver if you have one (scipy `lsq_linear`).
4. Report the KKT multiplier at the bound.
5. Try alpha = 0.2 without clipping and watch what happens.
