# Lab · Liquidate on a grid

1. Code the backward recursion for `Q` units and `T` periods with cost `η v²`, finite terminal penalty `α q²` (`α = 100`), and running risk charge `φ q²`. First match terminal conditions on a 1-period test (`Q = 400, η = 1, φ = 0, α = 100` vs forced completion `α → ∞`).
2. Reproduce 2,2 for `φ = 0` and 3,1 for `φ = 1`.
3. With `Q = 400` and `T = 40`, compare the grid path with the `sinh` formula using consistent scaling (`η / Δt` and `φ Δt`). Separate time-step refinement from whole-lot rounding and report the residual.
4. Add a cap on sales per period and see where the formula stops applying.
