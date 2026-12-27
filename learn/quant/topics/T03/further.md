# Going further · The best of many tries

*Optional. This sheet goes deeper than the five lessons and does not count towards completing the topic.*

### Before you start this desk

Two topics are not required for T03, but you should do them first if you intend to *choose* a strategy from several. Study multiple testing (F03) straight after estimation (F02). Then study winner bias (H04), which also needs walk-forward testing (H03). This sheet applies both to your own project P7.

### T03.02.b · Let nothing compete

You tried 40 variants of two simple rules on EUR/USD: follow the trend, or bet on a return to the average, with ten lookbacks and two thresholds. The best one has a yearly Sharpe ratio of 0.29 after costs. On its own, a rule without any skill reaches that with a chance of 8%. Not bad?

The question is wrong. You did not test *one* rule. You kept the best of 40. The fair comparison is: **what does the best of 40 look like when there is nothing to find?**

### Build a market without a signal

Take the real daily moves. Keep the *size* of each move and its date, but draw the *direction* by coin. What remains is quiet and wild periods, the fat tails, the calendar. What disappears is every connection between past and future direction. No rule can have an edge there.

Then run the *entire* search on it: all 40 variants, the same costs, the same choice of the winner. Repeat 2,000 times.

```output
search period 1999-01-04 to 2021-05-04, 5717 days; sealed: 1430 days
40 variants on EUR/USD. Best: (200, 0.0, 'trend'), Sharpe 0.29; median variant -0.06
2,000 searches without a signal: mean winner 0.34, 95% of winners below 0.56
chance of 0.29 or more: this one rule alone 0.082, best of 40 0.643
```

![Sharpe ratios on data without a signal: one rule alone is centred near zero, the best of 40 near 0.34.](figures/winners.svg)

The average *winner* of a search without a signal has a Sharpe ratio of 0.34. Your 0.29 is below that. In 64% of the empty markets somebody would have shown you a better strategy than yours.

> [!why] Why not simply correct 0.08 × 40?
> The variants are related: the 90-day and the 120-day trend are nearly always on the same side. Here 40 variants yield about the same winner as **11** independent ones. Because you run *all* variants on *the same* artificial path, their relationship is preserved automatically. You do not have to estimate it.

### More search, higher bar

Now nine currencies, 360 variants. The same coin decides for all currencies on a day, so that they remain related.

```output
360 variants on nine currencies. Best: NZD (120, 0.5, 'reversal'), Sharpe 0.48
400 searches without a signal: mean winner 0.54, 95% below 0.71, chance 0.726
```

The best result has risen from 0.29 to **0.48**. That feels like progress. But the average winner from empty markets has risen too, from 0.34 to 0.54. You have searched more, not found more.

### What you decide

Your rule for P7, written down *before* the search:

1. **Register.** Each variant that was calculated gets a line, including those abandoned after one look. A forgotten variant makes the bar too low.
2. **Same search on empty data.** At least 1,000 times. Report the chance of your best result.
3. **Threshold.** For example: only if fewer than 5% of the empty searches do better.
4. **Holdout.** The last 20% of the days are opened once, and only if step 3 is passed.

Here step 3 fails: 0.64 instead of 0.05. So the result is **"no evidence"**, and the last 1,430 days *stay sealed*. That is not wasted. They remain available for your next idea.

> [!watch] In this course these years are no longer unseen
> Other sheets already use the ECB rates up to 2026: K03 for momentum, T07 for the learned model. Whoever has read those results can no longer treat 2021 to 2026 as a sealed test for a similar rule. For your P7, take data you have not looked at: other markets, or the days from *today* on.

### What the published threshold can and cannot do

Harvey, Liu and Zhu ask the same question about hundreds of published factors. Their estimate: a new factor needs a t-value above **3.0** instead of 2.0. That figure applies to *their* list of factors, with their assumptions about unpublished attempts and about the relationship between tests. It is not a constant of nature. Your search has 40 variants, with their own relationship. So calculate your own bar, as above.

A t-value is the yearly Sharpe ratio times the root of the years. The 0.29 over 21.4 years of trading gives t ≈ 1.3, far below 2 as well as 3.

Berk and co-authors go further: they widen the interval so that it holds for *every* possible way of choosing, even by eye. That protects you when you cannot describe your search any more. The price is a much wider interval (R03).

> [!watch] What the coin does not test
> It answers "is there a connection between past and future direction?". It destroys the drift too. For shares, which rise on average, a rule that is nearly always long would then look skilful although it only holds the market. There, compare with holding the same average position (T03.02).

### Exercises

**1.** You record 40 variants, but on the way you also tried 60 others and deleted them. What does that do to the bar? Assume that 100 variants correspond to about 20 independent ones.

<details class="answer">
<summary>Solution</summary>

The bar rises. For independent tries, the average best of 11 is 1.59 standard errors and of 20 it is 1.87. One standard error of the yearly Sharpe over 21.4 years is about 1/√21.4 = 0.22. So the average empty winner rises from about 0.34 to about **0.40**. Whoever conceals the 60 compares with a bar that is too low.

</details>

**2.** A colleague tests 40 variants on the search period, picks the best 5 and looks at all five in the sealed 20%. The best of them "passes". What is wrong?

<details class="answer">
<summary>Solution</summary>

The holdout has now been used to **choose**, among five. Its result is again a "best of", and no longer an unspoilt test. Either freeze *one* rule beforehand, or treat the five as a search and compare with the best of five from empty markets.

</details>

**3.** How would you change the coin so that a rule for a share index is tested fairly?

<details class="answer">
<summary>Solution</summary>

Subtract the average return, flip the sign of the *rest*, and add the average again. Or: give each empty market the rule's average position as a fixed holding, and compare the *difference* to that holding. Both leave the drift in the market and take only the predictability away.

</details>

**4.** Your search finds a chance of 0.03. Someone says: "So the strategy works with 97% probability." Correct the sentence.

<details class="answer">
<summary>Solution</summary>

"If there were nothing to find, a search like mine would produce a result this good in 3% of cases." How probable it is that the strategy works also depends on how believable the idea was beforehand (E02), and on whether it lasts.

</details>

### The whole program

Run it with `python learn/quant/topics/T03/lab/further.py` from the project folder. Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""How good is the best of many rules when nothing can be predicted? Search on EUR/USD, then the same search on data without a signal."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

LOOKBACKS = [5, 10, 20, 40, 60, 90, 120, 150, 200, 250]
COST = 0.0001          # 0.01% of the amount traded
YEAR = 256             # ECB days a year


def sharpes(r):
    """r: days x series. Returns the yearly Sharpe ratio after costs, rules x series. Each rule trades the day after its signal."""
    price = np.cumsum(r, axis=0)
    total = np.vstack([np.zeros((1, r.shape[1])), np.cumsum(price, axis=0)])
    vol = np.sqrt(np.mean(r[:250] ** 2, axis=0))             # only days before the first trade
    out = []
    for n in LOOKBACKS:
        mean = (total[n:] - total[:-n]) / n                 # mean of the last n closes, today included
        gap = price[n - 1:] - mean
        for band in (0.0, 0.5):                             # act only if the gap is wide enough
            on = np.where(np.abs(gap) > band * vol * np.sqrt(n), np.sign(gap), 0.0)
            on, held = on[250 - n:-1], r[250:]              # signal of day t, return of day t + 1
            traded = np.abs(np.diff(on, axis=0, prepend=0))
            for side in (1, -1):                            # follow the trend, or bet against it
                pnl = side * on * held - COST * traded
                out.append(pnl.mean(0) / pnl.std(0) * np.sqrt(YEAR))
    return np.array(out)


def names():
    return [(n, b, s) for n in LOOKBACKS for b in (0.0, 0.5) for s in ("trend", "reversal")]


rng = np.random.default_rng(7)
table = fx()
cut = int(len(table) * 0.8)
search = table.iloc[:cut]                                   # the last 20% stay closed
print(f"search period {search.index[0].date()} to {search.index[-1].date()}, {len(search)} days; sealed: {len(table) - cut} days")
usd = np.log(search["USD"]).diff().dropna().to_numpy()
real = sharpes(usd[:, None])[:, 0]
best = int(real.argmax())
print(f"{len(real)} variants on EUR/USD. Best: {names()[best]}, Sharpe {real[best]:.2f}; median variant {np.median(real):.2f}")

# No signal: keep the size of every day's move, draw its direction by coin
winners, one = [], []
for _ in range(20):
    fake = np.abs(usd)[:, None] * rng.choice([-1.0, 1.0], size=(len(usd), 100))
    s = sharpes(fake)
    winners.append(s.max(0))
    one.append(s[best])
winners, one = np.concatenate(winners), np.concatenate(one)
p = lambda sims, x: (1 + np.sum(sims >= x)) / (1 + len(sims))
print(f"2,000 searches without a signal: mean winner {winners.mean():.2f}, 95% of winners below {np.quantile(winners, .95):.2f}")
print(f"chance of {real[best]:.2f} or more: this one rule alone {p(one, real[best]):.3f}, best of {len(real)} {p(winners, real[best]):.3f}")

grid = rng.standard_normal((20_000, 60)) * one.std()
mean_best = np.maximum.accumulate(grid, axis=1).mean(0)
print(f"the {len(real)} variants are as good as about {int(np.argmax(mean_best >= winners.mean())) + 1} independent ones")

# The same search on nine currencies at once: one coin a day for all of them, so that they stay related
cols = ["USD", "JPY", "GBP", "CHF", "SEK", "NOK", "CAD", "AUD", "NZD"]
nine = np.log(search[cols]).diff().dropna().to_numpy()
all_real = sharpes(nine)
r, c = np.unravel_index(all_real.argmax(), all_real.shape)
wide = []
for _ in range(400):
    wide.append(sharpes(nine * rng.choice([-1.0, 1.0], size=(len(nine), 1))).max())
wide = np.array(wide)
print(f"\n{all_real.size} variants on nine currencies. Best: {cols[c]} {names()[r]}, Sharpe {all_real[r, c]:.2f}")
print(f"400 searches without a signal: mean winner {wide.mean():.2f}, 95% below {np.quantile(wide, .95):.2f}, chance {p(wide, all_real[r, c]):.3f}")
```

</details>
