# Lab · Curve to hedge ratio

1. Interpolate D(t) between quotes (1, 0.95) and (2, 0.89), linearly in ln D. Refuse to extrapolate unless asked.
2. Run an arbitrage check on a fine grid. Then break one quote and watch it fail.
3. Price the bond paying 5 and 105, solve its yield, and compute dy/dP two ways.
4. Loosen the solver tolerance to 0.001 and repeat the bumped version.
5. Move one discount factor by 0.0001 and report the change in the hedge ratio and in a one-day forward rate.
