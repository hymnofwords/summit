# Lab · Two rules, two worlds

1. Make a trending return series (`phi = +0.15`) and a mean-reverting one (`phi = -0.15`), 5,000 days each, same daily volatility (0.01), seed 9.
2. Run momentum (sign of yesterday's return) and reversal (its opposite) on both with a one-day lag. For every run, report **both** additive fixed-exposure annualised P&L (`sum(g) / years`) and compounded annualised wealth growth (`prod(1 + g)^(1/years) - 1`).
3. Report gross and net at 5 basis points per unit traded. Then test:
   - a **5-day rebalance** (change position only every 5th day) to see how turnover and cost drag change;
   - a **2-day execution lag** (use the return from `t - 2`) to see how delay decays the edge;
   - the **same-day lookahead bug** (use `r[t]`) to see why future leakage looks huge in both worlds.
4. Build a third world: a stationary price spread `s[t] = 0.85 * s[t - 1] + eps[t]` (seed 9, noise std 1.0), traded by threshold (-1 if `s[t-1] > +1`, +1 if `s[t-1] < -1`, else 0, cost 0.05 per unit). Explain why negative return autocorrelation alone does not prove a price spread is stationary.

### One market, eight topics

Shared market Day 8 decision for KITE (rule: hold if 2-day total return > 0, else exit; half-spread **0.05**, fee **1** per fill):

- Day 6 close (post 2-for-1 split): **54.00**. Day 7: no row. Day 8 close: **53.00**.
- Companion 1,250-session history (2021-05-17 to 2026-02-27):

| Stock | Rule | Turnover | Gross (0 bp) | Net (20 bp) |
|---|---|---|---|---|
| KITE | Fast 1-day reversal | 1,357 | −11.1% | −282.5% |
| KITE | Slow 40-day trend | 83 | +160.9% | +144.3% |
| LARK | Fast 1-day reversal | 1,405 | −96.0% | −377.0% |
| LARK | Slow 40-day trend | 149 | +93.7% | +63.9% |

1. Compute KITE's Day 6→8 return and state the order decided after Day 8's close (holding 76 shares).
2. Under true next-close execution (decide after close t, fill at close t + 1, earn rets[t + 1]), why does the fast 1-day reversal rule lose both before and after 20 bp costs?
