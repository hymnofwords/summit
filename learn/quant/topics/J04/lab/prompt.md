# Lab · Perturb and compare

1. For two assets with volatility 20% and correlation 0.95, compute both **Problem A** (fully invested risky-only, `w1 + w2 = 1`) and **Problem B** (free residual cash, `delta = 4`, `w_cash = 1 − w1 − w2`) for excess-return forecasts (6, 6) and (7, 6) percent. Reconcile risky weights plus residual cash = 100%.
2. Predict the effect of halving the correlation, then compute it.
3. For A, B (correlation 0.8) and unrelated C, all with variance 0.04, compare equal, inverse-variance, minimum-variance and hierarchical weights.
4. Turn a 50/50 target at prices 330 and 95 with 10,000 into shares and log any breach of a 50% cap.

### Step 5 · Failure case (infeasible cap, Project P6)

5. A mandate requires **full investment (`sum = 100%`)** across **3 assets** with a **30% maximum weight** each. Show the maximum investable sum, why the solver must fail loudly instead of silently relaxing a cap or leaving 10% unallocated, and what you ask the mandate owner.

### Step 6 · Fresh variation (unanswered)

6. Change the `A–B` correlation from 0.8 to **−0.5** (keeping variance 0.04 for all three). Recompute minimum-variance and hierarchical weights, and convert a 50/50 target on **15,000** into whole shares at prices 330 and 95 without breaching a 50% cap.

### Empty-folder rerun checklist

- [ ] Reproduce steps 1–4 and reconcile invested risky weights plus residual cash = 100%.
- [ ] Confirm infeasible-cap guard rejects 3 × 30% < 100% loudly.
- [ ] Complete Step 6 independently.
