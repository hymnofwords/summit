# Lab · Forecast volume by venue and time of day

Three invented venues, four time slots a day (0 = open, 1 = late morning, 2 = early afternoon, 3 = close), five days a week, 300 trading dates. Venues 0 and 1 are busy. Venue 2 only handles rare block trades. All venues are shut on the holiday dates, which were published in advance. There may be a weekly and a 21-day rhythm. Volumes are in thousands of shares.

You need Python only; no extra packages.

```python
import math

def make_rng(seed):
    state = seed
    def uni():
        nonlocal state
        state = (state * 16807) % 2147483647
        return state / 2147483647
    def gauss():
        a, b = uni(), uni()
        return math.sqrt(-2 * math.log(a)) * math.cos(2 * math.pi * b)
    return uni, gauss

DAYS, TEST = 300, 240
HOLIDAYS = {23, 77, 140, 201, 259, 281}      # published in advance
SLOTS = 4                                    # open, late morning, early afternoon, close

def make_data(seed=11):
    uni, gauss = make_rng(seed)
    y = {(v, i): [0.0] * DAYS for v in range(3) for i in range(SLOTS)}
    for d in range(DAYS):
        if d in HOLIDAYS:
            continue
        week = [0.85, 1.0, 1.0, 1.05, 1.15][d % 5]
        month = 1 + 0.2 * math.sin(2 * math.pi * d / 21)
        market = math.exp(0.2 * gauss())                     # shared surprise
        for v, size in enumerate([100, 60]):                 # venues A and B
            for i, shape in enumerate([1.6, 0.8, 0.6, 1.4]):
                y[v, i][d] = size * shape * week * month * market * math.exp(0.25 * gauss())
        for i, chance in enumerate([0.15, 0.08, 0.08, 0.25]):  # venue C: blocks
            if uni() < chance:
                y[2, i][d] = 80 * math.exp(0.5 * gauss())
    return y
```

`y[venue, slot][date]` is the volume. Train on dates 0 to 239. Test on dates 240 to 299. Forecast each test date using **earlier dates only**.

**The hierarchy.** Level 0: the total per date. Level 1: each venue per date. Level 2: each venue and slot per date. That is 1 + 3 + 12 = 16 series.

Before you run anything, write down which level you expect to be forecast worst.

1. **Benchmark.** Seasonal naive: the same weekday last week, or the week before if that was a holiday.
2. **Sparse venue.** For venue 2, compare three forecasts: always 0, Croston with the Syntetos–Boylan correction (α = 0.1), and the benchmark. Report MAE, RMSE and average error (actual minus forecast) per slot. Which would you use, and why does the answer depend on the measure?
3. **Harmonic fit.** For every series except those made only of venue 2 (so the grand total is included), fit log volume on a constant, 2 weekly wave pairs and 1 pair with period 21. Turn the forecast back into a mean (I02). Leave holidays out of the fit and forecast 0 on them. Use Croston for venue 2 series.
4. **Combination.** For those same series, average the harmonic fit and the benchmark.
5. **Reconcile.** Weight by each series' error variance on dates 180 to 239 (forecast the same way). Then force cells to be non-negative and rebuild all totals from them. Do this for the harmonic fit and for the combination.
6. **Checks.** Assert that every total equals its parts, nothing is negative and every holiday forecast is 0.
7. **Report.** For each method and level, give the average over that level's series of (method RMSE ÷ benchmark RMSE), and also total absolute error ÷ total volume. At which level do forecasts become worse? Did combining help? Did reconciling? Is any single series worse than the benchmark?

### Part 8 · Single-use final lock, failure case & unanswered variation (Project P5)

- **Single-use final test block:** Days **240..299** are evaluated **once** after models, smoothing parameters, and reconciliation variances (fit on 180..239) are frozen.
- **Failure case:** Letting a calendar holiday break slip into training as a zero-volume day, or feeding an unavailable future regressor into the harmonic fit across the 239 → 240 boundary.
- **Unanswered variation (run separately, then combined):**
  1. **Outage only:** inject an unannounced half-day exchange outage on day **270** (scaling all venues by 0.5) while keeping the 21-day harmonic regressor.
  2. **Drop 21-day wave only:** remove the 21-day harmonic regressor on clean data (no outage).
  3. **Combined:** run both together.
  Report reconciled RMSE ratios by level (Total, Venues, Cells) and pre-reconciliation total-vs-cells gap for each case.

### Empty-folder rerun checklist

- [ ] Copy your own script and fixed inputs into an empty folder, run it from scratch, and confirm every check passes.
- [ ] Every total equals its parts, no cell is negative, and every scheduled holiday forecast is 0.
- [ ] Part 8 outage variation and data-availability table recorded separately.
