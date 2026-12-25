# Lab · Seven records on one date

Held contract 80 (expiring in 0.5 years), next contract 82 (3 months later), spot 79. Yearly volatility 20%. Trend: fast minus slow = 3, daily price volatility 1. Volatility rank 0.9.

Carry forecast = 20 x carry / volatility. Trend forecast = 4 x gap / daily volatility.

Record each:

1. 10: basic carry. 2. 11: 60% trend, 40% carry. 3. 12: as 11 but halve the part of the trend forecast above 10. 4. 13: as 11 with trend multiplied by 2 - 1.5 x rank. 5. 14: carry from spot. 6. 15: seasonal refinement, averaging the last four quarterly carry ratios -0.5, 0.3, 0.4, -0.6. 7. 16: equal weight to the trend and carry families, using the carry from record 10.
8. Change the next contract to 78 and recheck every sign.

### Part 2 · Multi-day time-series check (60 days)

Generate 60 days of `spot`, `held`, and `next` with a regime shift at day 30 (volatility doubles from 0.8 to 1.6, curve flips from contango +1.0 to backwardation −1.2, drift flips from +0.15 to −0.15):

```js
let s = 42;
const r = () => (s = (s * 16807) % 2147483647) / 2147483647;
const gs = () => Math.sqrt(-2 * Math.log(r())) * Math.cos(2 * Math.PI * r());
const spot = [100], held = [101], next = [102];
for (let t = 1; t < 60; t++) {
  const vol = t < 30 ? 0.8 : 1.6, basis = t < 30 ? 1.0 : -1.2;
  const sp = spot[t - 1] + (t < 30 ? 0.15 : -0.15) + vol * gs();
  spot.push(sp); held.push(sp + basis); next.push(sp + 2 * basis);
}
```

Trade days 12..59 using strictly past data (`0..t-1`): trailing 10-day RMS daily change `dv`, **floored at `0.2`** (`dv = max(0.2, rms_10d_change)`) so a dead-flat stretch cannot blow up forecast scaling, annualised vol `(dv / held[t-1]) * sqrt(250)`, 4-day vs 10-day MA gap on `held` (and on `spot` for Rule 14), capped forecasts `[-20, +20]`, scaled by `/10`.

9. Compare **Rule 10** (carry), **Rule 11** (60% trend / 40% carry), **Rule 14** (spot trend), and **Rule 16** (50% trend / 50% carry): report gross P&L, turnover, and net P&L at 0.20/unit and doubled cost 0.40/unit. Also test a low-volatility path (`100, 100.05, 100.02, 100.08, 100.04, 100.09, 100.06, 100.10, 100.07, 100.12, 100.09`) with and without the `0.2` daily-scale floor to verify that omitting the floor materially changes the forecast target.
10. **Failure case:** Explain why a stale `next` quote moves Rule 10 (and blends using it) while leaving Rule 14 completely unchanged.
11. **Unanswered variation:** Double cost again to 0.80/unit and move the regime shift from day 30 to day 20. Report which rule survives best.
