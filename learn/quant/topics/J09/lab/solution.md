# Lab solution

### Part 1 · Regime-break VaR (`seed = 909`, days `750..999`, expected `2.5` exceptions)

| Method | Exceptions | Rate | Max 10-day cluster | Avg excess beyond VaR |
|---|---:|---:|---:|---:|
| `HS_250` | 9 / 250 | 3.6% | **3** | 0.69% |
| `EWMA_0.94` | **3 / 250** | **1.2%** | 1 | 0.63% |
| `HS_500` | 10 / 250 | 4.0% | **3** | 0.96% |
| `EWMA_0.97` | **2 / 250** | **0.8%** | 1 | 1.16% |

Plain historical windows (`HS_250`, `HS_500`) stay anchored to the calm `1%` regime, producing 3.6–4× too many exceptions bunched up to `3` in 10 days. Filtered EWMA adapts quickly and keeps exceptions near the `1%` target (`2–3`) without clustering.

Delta-hedged short call repricing (`±10`): **`−2.71`** (up move) and **`−2.89`** (down move) vs **`0`** by delta alone (and `−3.45` by local gamma approximation).

### Part 2 · Ranking reversal when costs rise

| Strategy | Gross | Net @ `5 bp` | Net @ `25 bp` |
|---|---:|---:|---:|
| **H** (turnover `40`) | +11.0% | **`+9.0%`** | `+1.0%` |
| **L** (turnover `4`) | +8.5% | `+8.3%` | **`+7.5%`** |

At `5 bp`, **H** leads by `+0.7%`. At `25 bp`, turnover drags H down by `10.0%` while L loses only `1.0%` — the ranking **reverses** and L leads by `+6.5%`.

### Part 3 · Failure case

Three consecutive exceptions in a single week stress margin and liquidity far more than three spread evenly across a year, and assets that looked uncorrelated in calm days often correlate upward during a sell-off. Always report count, timing/clustering, excess severity, and a correlation-reversal stress together.

Part 4 is left open for your own run.
