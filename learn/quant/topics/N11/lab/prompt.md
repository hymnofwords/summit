# Lab · Insurer with rare gaps

1. Simulate the toy monthly seller over 10 years (120 months, starting total capital 100, variance notional 95, fair strike 0.04, normal realised variance 0.0225, crash probability 1/60 with realised variance 0.36), 2,000 times.
2. Report mean ending wealth, worst total, and the share of 3-year records with no crash.
3. Repeat with a cap at 0.25 variance, equal starting capital, and an explicit monthly cap purchase cost of 0.25 (so the cap is not treated as free).
4. Add a **separate liquid cash buffer** (`available_cash = 25`, separate from total `wealth = 100`, where gains replenish cash up to the 25 buffer while monthly losses must be met out of `available_cash`): trigger margin ruin whenever `available_cash < 0` OR `wealth <= 0`. Report how many runs suffer **positive-equity margin ruin** (cash exhausted while total wealth is still positive) with and without the cap.
