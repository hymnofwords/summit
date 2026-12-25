# Lab solution

### Part 1

1. Days **20 to 33**. Row 29 runs to day 33.
2. The groups:

| Group | Rows | Count |
|---|---|---|
| Test | 20–29 | 10 |
| Purged | 16–19 and 30–33 | 8 |
| Embargoed | 34, 35 | 2 |
| Training | 0–15 and 36–49 | 30 |

3. Row 15 uses days 15 to 19. Row 36 uses days 36 to 40. Neither touches 20 to 33.
4. Row 12 now reaches day 22, so it is purged: 9 purged and 29 for training. Checking only the rows next to the test would miss it.
5. The embargo would cover days 30 and 31, so rows **32 and 33** would be used for training. They start on days 32 and 33, and the test is still being scored on those days.
6. Rows **0 to 15**: 16 rows. Row 16 finishes on day 20, which has not ended yet. Rows 36 to 49 are in the future. They are allowed in a sturdiness test and impossible in real life.

### Part 2

7. With 5 blocks: 10 splits and 2/5 × 10 = **4** paths. With 8 blocks: 28 splits and 2/8 × 28 = **7** paths.

### Part 3

8. Average 0.6 − 0.4 × 1.2 = 0.12. Spread 2.2 × √0.24 = 1.078. Sharpe 0.12 ÷ 1.078 × √200 = **1.57**.
9. About **58.0%**.
10. The plug-in standard error is √(0.24 ÷ 400) = **2.45 percentage points**, and 58.04% lies 0.80 SE below 60%. As a **plug-in normal uncertainty approximation**, that area is about **21%** — do not read a sampling SE directly as a probability about a fixed unknown hit rate without a prior. With an explicit uniform Beta(1, 1) prior and 240 wins in 400 independent binomial bets, the posterior is **Beta(241, 161)**, giving **P(p < 0.58035) = 21.59%** (**P(p < 0.58) = 21.18%**). Either way, it is the chance of missing the target Sharpe, not the chance of a large loss, and assumes independent bets with fixed payoffs.
