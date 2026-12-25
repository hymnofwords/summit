# Lab solution

Continuous knock-out value is **`6.47`** (`C(100, 100) − (100 / 90) × C(81, 100)`). Reusing the **same** 20,000 simulated paths for both monitoring grids gives about **`6.7`** for daily checking (250 checks) and about **`7.3`** for checking every 25 days (10 checks): missed crossings between monitoring dates raise the option value, with the ordinary vanilla call at **`7.97`** as the upper bound.

For the 50 equally spaced observations at `t_j = j/50` (`j = 1..50`, excluding `t = 0`) with `r = q = 0`, `σ = 0.20`, `T = 1`:

- Mean of `ln G`: `μ_G = ln(100) − ½ σ² T (n + 1) / (2n) = ln(100) − 0.0102`
- Variance of `ln G`: `v_G = σ² T (n + 1)(2n + 1) / (6n²) = 0.013736` (`σ_G = 0.11720`)
- Exact discrete geometric-average call value: **`4.50074`**

Simulated on the same 20,000 paths, the arithmetic-average call sits about `0.17` higher (around **`4.67`**). Because the arithmetic mean of positive numbers is never below the geometric mean (AM–GM inequality), the arithmetic-average call must be at least as valuable as the geometric-average call.

The standard error falls with `1 / √N` (quadrupling paths halves the error bar). Constant volatility and no jumps are key limits: a sudden gap through 90 is exactly what a barrier holder cares about.
