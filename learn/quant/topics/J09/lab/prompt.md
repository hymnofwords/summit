# Lab · Through a regime break (Project P6: Portfolio laboratory)

### Part 1 · Regime-break VaR & bunching

Simulate **1,000 days** (750 at 1% daily vol, then 250 at 2% daily vol) with this fixed generator (`seed = 909`):

```js
let s = 909;
const rnd = () => (s = (s * 16807) % 2147483647) / 2147483647;
const gauss = () => Math.sqrt(-2 * Math.log(rnd())) * Math.cos(2 * Math.PI * rnd());
const rets = Array.from({ length: 1000 }, (_, t) => (t < 750 ? 0.01 : 0.02) * gauss());
```

1. Predict how many 99% exceptions plain 250-day historical simulation (`HS_250`), filtered EWMA (`λ = 0.94`), plain 500-day historical simulation (`HS_500`), and filtered EWMA (`λ = 0.97`) will have on days 750..999 (2.5 expected).
2. Count exceptions, **maximum 10-day cluster**, and average excess loss beyond VaR on days 750..999.
3. Reprice a delta-hedged short 1-month ATM call (`spot = 100`, `σ = 20%`, r = 0) for moves of **+10** and **−10**, and compare with the delta-only estimate (0).

### Part 2 · Ranking reversal when costs rise

Compare two portfolios on identical dates:
- **Strategy H** (high-turnover dynamic rebalancer): gross **+11.0%/yr**, annual turnover **40**.
- **Strategy L** (low-turnover static blend): gross **+8.5%/yr**, annual turnover **4**.

4. Compute net return for both at **5 bp** per unit traded and at **25 bp** per unit traded. Show where the ranking flips.

### Part 3 · Failure case

5. Explain why judging a risk model only by its *total* exception count (ignoring **bunching** and **correlation reversal** in a stress week) hides the exact failure that forces liquidation.

### Part 4 · Fresh variation (unanswered)

Do **not** look for an answer key for Part 4:

6. Jump volatility **3×** (1% → 3%) at day 750, test **`λ = 0.90`**, and raise trading cost to **40 bp** on Strategies H and L. Report exception counts, max 10-day cluster, and net returns.

### Empty-folder rerun checklist

- [ ] Fixed seed 909 reproduces the exact exception/cluster table for all four VaR methods.
- [ ] Option repricing compared directly against the delta-only estimate (0).
- [ ] Cost-shock ranking comparison (5 bp vs 25 bp) completed.
- [ ] Part 4 completed independently.
