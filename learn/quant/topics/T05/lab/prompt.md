# Lab · Defend the book (Project P9: Volatility book)

This lab is standalone. All inputs are printed below.

**Initial option book (linked to T05.02 & T05.03):**
- `delta = 0`, `gamma = −40`, `vega = −6,000` per volatility point, `theta = +900` per day.
- Elapsed time: **`dt = 1` day**.

**Available liquid hedge options (T05.02):**

| Option | Gamma / contract | Vega / contract (per pt) | Delta / contract |
|---|---:|---:|---:|
| **A** (short dated) | +4 | +200 | +50 |
| **B** (long dated) | +1 | +400 | +40 |

### Part 1 · Unhedged 1-day shock (separate from hedging)

1. Estimate 1-day P&L (`ΔS × delta + ½ × gamma × ΔS² + vega × Δσ + theta × dt`) on:
   - a **quiet day**: `ΔS = +2`, `Δσ = 0`;
   - a **gap day**: `ΔS = −8`, `Δσ = +5`.
   Show the gamma, vega, and theta lines separately and confirm the gap-day total.
2. Initial margin rises from **50,000** to **85,000** on the gap day. Compute total cash and collateral needed to survive both the P&L loss and the margin hike.

### Part 2 · Hedge selection and discrete rounding

3. Solve for the exact quantities of options **A** and **B** to flatten gamma and vega, plus the added delta.
4. Round down to whole contracts. Report residual **gamma**, residual **vega**, and added **delta before the share hedge**. State how many shares you sell to flatten delta.
5. Re-evaluate the gap-day gamma + vega P&L (`ΔS = −8`, `Δσ = +5`) after executing your rounded option hedge and share hedge, and compare against the unhedged gamma + vega loss.

### Part 3 · Full Black-Scholes vs alternative model & vol twist

Synthetic 2-option book (multiplier **1**, **European exercise**, zero dividends, **365-day** year basis, `spot = 100`, `r = 0`): **short 100 30-day K = 95 puts** and **long 100 180-day K = 100 calls**. The twist in step 7 is **instantaneous (`Δt = 0`)** — time does not advance.

6. Compare value under **Model 1** (flat BS vol 20% on both legs) vs **Model 2** (skewed vol: 24% on the short put, 19% on the long call). Report the model-risk difference.
7. Apply an instantaneous **vol twist** (`Δt = 0`, `spot → 92`, short put vol +15 pts to 39%, long call vol +2 pts to 21%). Compare full repricing P&L, bucketed Greek P&L, and a naive parallel +2 pt Greek estimate. Name the early-exercise/pin-risk trigger and write a one-sentence stop-quoting rule.

### Part 4 · Failure case

8. Explain two failure modes: (a) funding only the P&L loss and forgetting the margin hike (treat total cash need as incremental liquidity demand under an immediate cash-loss convention); (b) assuming zero net vega protects against a short-end vol twist.
9. For your desk mandate, keep a separate exercise, assignment, settlement, and cash ledger alongside the mark-to-market Greek sheet.

### Part 5 · Fresh variation (unanswered)

Do **not** look for an answer key for Part 5:

10. Using the same initial book and options **A** and **B**, evaluate `ΔS = +10`, `Δσ = +4`, `dt = 1`, margin hike +20,000, and a minimum trade lot of **2 contracts** on both A and B. Report unhedged loss, incremental liquidity demand, executable hedge lots, and residual Greeks.

### Empty-folder rerun & hand-in checklist

- [ ] Copy your own script and fixed inputs into an empty folder, run it from scratch, and confirm every number matches your first run.
- [ ] Unhedged gap reconciliation and incremental liquidity demand computed.
- [ ] Rounded hedge residual Greeks and offsetting share hedge verified.
- [ ] Model-risk difference, instantaneous vol-twist reprice vs Greek gap, settlement ledger, and stop-quoting rule recorded.
- [ ] Unanswered Part 5 completed independently.
