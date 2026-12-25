# Lab · One-step variance filter (Project P5)

Simulate **3,000 days** from a GJR-GARCH process in percent units (`omega = 0.05`, `alpha = 0.03`, `gamma = 0.10`, `beta = 0.90`, starting variance 2.50) using this fixed generator:

```js
let s = 105;
const rnd = () => (s = (s * 16807) % 2147483647) / 2147483647;
const gauss = () => Math.sqrt(-2 * Math.log(rnd())) * Math.cos(2 * Math.PI * rnd());
const r = [], trueVar = []; let h = 2.5;
for (let t = 0; t < 3000; t++) {
  trueVar.push(h);
  const rt = Math.sqrt(h) * gauss(); r.push(rt);
  h = 0.05 + (0.03 + (rt < 0 ? 0.10 : 0)) * rt * rt + 0.90 * h;
}
```

Use days 0..59 as warm-up. Evaluate on 60..2999, and keep **2400..2999** as the **single-use final test block**.

1. Predict the ranking of `rolling_60`, `ewma_0.94`, `garch(0.05, 0.08, 0.90)`, and `true_gjr`.
2. Score each forecast recorded **before** observing `r[t]` with both **QLIKE** (`log(f) + r²/f`) and **MSE** (`(r² − f)²`) on 60..2999 and 2400..2999.
3. **Failure case (lookahead bug):** Record `true_gjr` **after** updating with `r[t]²`. Show how much artificially better QLIKE and MSE become.
4. Explain why the single-day ranking changes from seed to seed and why QLIKE is preferred over MSE on noisy squared returns.

### Step 5 · Fresh variation (unanswered)

Do **not** look for an answer key for Step 5:

5. Test two leverage settings against the baseline `γ = 0.10`: first raise `γ` to **0.18** (persistence `0.03 + 0.90 + 0.18/2 = 1.02 > 1`, an explicit **non-stationary stress** with no finite unconditional variance under the recursion), then test **`γ = 0.12`** (persistence `0.99 < 1`, stable comparison). Replace `rolling_60` with `rolling_100` (same 100-day warm-up, variance computed strictly from `r[t−100..t−1]`, starting from `2.50`). Report both QLIKE and MSE on both windows.

### Empty-folder rerun checklist

- [ ] Confirm generator uses fixed seed 105 and records forecasts strictly before `r[t]` arrives.
- [ ] Compare all four models on both QLIKE and MSE across both windows before reading the solution.
- [ ] Confirm the lookahead bug improves apparent scores artificially (proving why timing tests catch it).
- [ ] Complete Step 5 (`γ = 0.18` explosive stress and `γ = 0.12` stable comparison) independently.
