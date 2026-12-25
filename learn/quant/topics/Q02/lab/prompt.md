# Lab · Execution grid

Sell **100 lots** in **4 periods**, `k = 1`, penalising post-trade remaining inventory after each period.

1. Predict the schedule with no risk term (`a = 0`). Solve by dynamic programming and save both the minimum cost and the argmin schedule.
2. Add `a = 0.5` times the square of holdings after each period. Predict the direction, then solve for both cost and schedule.
3. Compare all three schedules side by side: **continuous-time** Almgren–Chriss (`κ = √(a/k)`), **discrete real-valued** (`cosh κ = 1 + a/(2k)`), and **discrete whole-lot** DP. Explain the rounding differences.
4. Change period 3 impact to `k = (1, 1, 3, 1)` and solve **both** cases explicitly: (a) keeping risk `a = 0.5` fixed, and (b) resetting risk to `a = 0`. Attribute each change.
