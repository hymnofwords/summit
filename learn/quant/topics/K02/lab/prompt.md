# Lab · A relationship that breaks

The world is 600 days of `y = slope * x + a returning gap`. The slope is 2.0 up to day 300 and drifts to 2.4 by day 400. Write your own script (Node) and build the data with this code, so your numbers can be compared:

```js
let seed = 21;
const rnd = () => (seed = (seed * 16807) % 2147483647) / 2147483647;
const gauss = () => Math.sqrt(-2 * Math.log(rnd())) * Math.cos(2 * Math.PI * rnd());
const x = [], y = []; let px = 50, g = 0;
for (let t = 0; t < 600; t++) {
  px += 0.3 * gauss();
  g += -0.1 * g + 0.5 * gauss();
  x.push(px);
  y.push((2 + 0.4 * Math.max(0, Math.min(1, (t - 300) / 100))) * px + g);
}
```

Trading rules:

- Fit `y = a + h * x` by ordinary regression on days 0 to 199. Trade days 200 to 599.
- Score `z = (y - a - h * x) / 1.15`. Hold at most one unit of the spread (`|pos| <= 1`).
- When flat, sell the spread if `z` is above the entry level and buy it if `z` is below minus that level. Exit when `z` reaches or crosses 0.
- Profit each day is `pos * ((y[t] - y[t-1]) - h_entry * (x[t] - x[t-1]))`, where **`h_entry` is frozen at the ratio observed on the trade's entry day** (even in the filtered run, an open position keeps its entry hedge ratio until exit rather than rebalancing daily).
- Filtered ratio: start with `h` from the fit and P = 0.0001. Each day add 0.0001 to `P`, set `e = y - a - h * x`, `S = x * x * P + 1.3` and `K = P * x / S`, then `h` becomes `h + K * e` and `P` becomes `P - K * x * P`. Score with the new `h`.

### Steps

1. Predict what happens to a frozen-ratio strategy after day 300.
2. Run: frozen with entry 1.5 and no stop; the same with a stop (close and stop trading for good when `|z| > 4`); filtered with entry 0.5. Report profit, worst point and number of trades. Then give the filtered rule entry 1.5.
3. Test the frozen-ratio spread for stationarity with a **Dickey-Fuller regression** `Δs[t] = c + γ * s[t-1] + ε[t]` (intercept only, lag 0) on days 0..299 and on days 0..599. State explicitly which sample estimated `a0` and `b0` (days 0..199, inside both test windows) before comparing the `t`-stat against standard DF (−2.87) and Engle-Granger fitted-ratio (−3.34) 5% critical values. State what remains uncertain.
4. **Frozen execution stress (on the `frozen, stop` run — shock borrow and partial fill separately before combining):**
   - **Borrow fee only** (full 100% hedge): **3% annualised** (0.03 / 250 per day) on the short leg's notional whenever a position is open.
   - **Partial fill only** (no fees or borrow): only **60%** of the `x` hedge leg fills on entry (leaving `0.4 × h` unhedged exposure to `x`).
   - **Combined stress:** 60% `x` fill + 3% annualised borrow on the filled short notional + commission/spread of **0.05 per leg** at entry and exit (0.20 round-trip per trade). Exposure cap: `|pos| <= 1`.
   - Reconcile both legs: `y` P&L, full `x` hedge P&L, 60% filled `x` hedge P&L, unhedged residual, fees, full-hedge vs partial-hedge borrow cost, and net P&L.
5. **Unanswered variation:** Raise borrow to **8% annualised**, set hedge fill to **80%**, and lower the stop to `|z| = 3.0`. Compute the new net P&L and state which cost dominates.
