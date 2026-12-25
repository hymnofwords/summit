# Lab solution

### Part 1 · Unhedged 1-day shock

- **Quiet day (`ΔS = +2`, `Δσ = 0`):** `gamma −80 + vega 0 + theta +900 =` **`+820`**.
- **Gap day (`ΔS = −8`, `Δσ = +5`):** `−1,280 − 30,000 + 900 =` **`−30,380`**.
- **Incremental liquidity demand (immediate cash-loss convention):** `30,380` P&L loss + `(85,000 − 50,000)` margin hike = **`65,380`**.

### Part 2 · Hedge selection and discrete rounding

- Exact solution to `4a + b = 40` and `200a + 400b = 6,000`: **`A = 7.143`**, **`B = 11.429`**, added delta **`+814.29`**.
- Rounded to whole contracts (**`7 A + 11 B`**):
  - Residual **gamma:** `−40 + 4(7) + 1(11) =` **`−1`**.
  - Residual **vega:** `−6,000 + 200(7) + 400(11) =` **`−200`**.
  - Added **delta (before share hedge):** `50(7) + 40(11) =` **`+790`** → sell **`790` shares**.
- Gap-day gamma + vega P&L: unhedged **`−31,280`** vs hedged `0.5(−1)(64) + (−200)(5) =` **`−1,032`**.

### Part 3 · Full Black-Scholes vs skewed model & instantaneous vol twist (`Δt = 0`, multiplier 1, European, 0 div, 365-day basis)

| Check | Result |
|---|---:|
| Model 1: flat BS (`20%` / `20%`) | `+503.18` |
| Model 2: skewed (`24%` / `19%`) | `+443.28` |
| Model-risk difference (`skewed − flat`) | **`−59.90`** |
| Skewed Greeks (`delta`, `gamma`, `vega/pt`) | `+74.43`, `−1.29`, `+19.52` |
| Instantaneous twist (`Δt = 0`, `S = 92`, put `+15 pt`, call `+2 pt`) | **`−331.95`** (change **`−775.22`**) |
| Twist bucketed Greek estimate | `−707.55` |
| Naive parallel `+2 pt` Greek estimate | `−597.85` |

The parallel `+2 pt` shift understates the twist loss by **`177.37`**, and even the bucketed Greek estimate misses **`67.67`** of curvature on the large move. Track vega by expiry and strike, watch short-dated ITM puts near expiry for early assignment/pin risk, and stop quoting when model disagreement or margin headroom breaches pre-set limits.

### Part 4 · Failure modes

- Ignoring the `+35,000` margin hike leaves the desk **`35,000`** short of required cash even though P&L is properly booked.
- Netting short-dated and long-dated vega into a single number hides curve twists that hurt the short-dated short option far more than the long-dated hedge gains.

Part 5 is left open for your own work.
