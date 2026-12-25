# Lab solution

Run `size.py` in this folder. Daily budget at 250,000 is 1,875.

| Name | Cash vol per contract | Ideal | Held | Status | Notional | Margin |
|---|---|---|---|---|---|---|
| metal | 432 | 4.34 | 4 | OK | 144,000 | 12,000 |
| metal_big | 864 | 2.17 | 2 | OK | 144,000 | 12,000 |
| energy | 109.12 | -25.77 | -25 | OK | -124,000 | 22,500 |
| stuck | none | none | none | NO_RISK | | |
| asia | not trusted | none | none | STALE_FX | | |
| rates | 62.475 | 60.02 | 3 | CAPPED | 624,750 | 1,200 |
| giant | 10,500 | 0.09 | 0 | TOO_SMALL | 0 | 0 |

- `metal_big` has twice the multiplier, so half the contracts for the same risk.
- `stuck`: check the price feed. `asia`: get a current rate. In both, review any position already held.
- `rates`: the leverage cap allows 3.6. Accept the smaller risk; do not raise the cap to fill the budget.
- `giant`: find a smaller contract or leave it out.

At 25,000 capital: `metal`, `metal_big` and `rates` become `TOO_SMALL`; `energy` holds -2; `giant` stays `TOO_SMALL`. `stuck` and `asia` are unchanged, since bad data is bad at any size.

Totals at 250,000: gross 1,036,750, net 788,750, margin 47,700. At 25,000: gross 9,920, net -9,920, margin 1,800. This is not a safe portfolio yet: each row was given the whole budget, links between markets are ignored, two rows are missing, and there is no portfolio-level leverage or margin limit.
