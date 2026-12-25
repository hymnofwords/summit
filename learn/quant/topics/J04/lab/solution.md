# Lab solution

1. Problem A (fully invested risky-only, equal 6% forecasts, identical risk): **50.00%, 50.00%** (0% cash). Problem B (free cash, `delta = 4`): (6, 6) gives **19.23%, 19.23%** risky plus **61.54%** cash = 100%; (7, 6) gives **83.33%, −41.67%** risky plus **58.33%** cash = 100%.
2. At correlation 0.475 (halved), Problem B for (7, 6) gives **33.49%, 21.59%** risky plus **44.92%** cash = 100%.
3. Equal and inverse variance: a third each. Hierarchical: 26.3, 26.3, 47.4. Minimum variance: about 26.3, 26.3, 47.4 here too, though not in general.
4. 15 and 52 shares respects the cap; 15 and 53 breaches it.

### Step 5 · Infeasible cap

The maximum investable total is **`3 × 30% = 90% < 100%`**. No feasible portfolio exists. A solver must fail loudly with an explicit infeasibility error — never silently relax the cap to `33.3%` or park `10%` in cash without flagging the mandate contradiction. Ask the owner to either raise the per-asset cap, add a fourth eligible asset, or allow a cash sleeve. Step 6 is left open.
