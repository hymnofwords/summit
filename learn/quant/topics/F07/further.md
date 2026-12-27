# Going further · Did the rule cause it?

*Optional. This sheet goes deeper than the five lessons and does not count towards completing the topic.*

An event study asks: what happened around the news? This sheet asks something harder: what would have happened *without* it?

### F07.03.b · The comparison that you cannot see

An exchange changes the tick size for 20 shares in week 30. Before, their average spread was 8.16 bp, afterwards 7.99. Success of 0.17 bp?

At the same time the whole market became dearer. What would the 20 shares have done without the new rule? Nobody knows. You can only *estimate* it, with 20 other shares to which the rule did not apply:

```output
average spread in bp      before    after   change
  with the new rule         8.16     7.99    -0.17
  without                   5.73     6.72     0.98
  difference of the changes: -1.16, standard error 0.17 (by share), 0.05 (every week counted separately)
```

![Two groups of shares over 60 weeks, with the path the treated group would have taken.](figures/did.svg)

The others rose by 0.98. So the estimated effect is −0.17 − 0.98 ≈ **−1.16 bp** (from unrounded numbers). This method is called **difference in differences**. It removes two things at once:

- everything that makes the treated shares *permanently* different (they were 2.4 bp wider from the start),
- everything that happened to *all* shares (the dearer market).

Written as a regression, with a level a_i for each share and a level m_t for each week:

y_it = a_i + m_t + δ × (rule applies to i in week t) + noise

δ is the effect. The levels a_i and m_t are called **fixed effects**.

### The assumption that carries everything

**Parallel trends:** without the rule, the treated shares would *on average* have changed by just as much as the others. Not the same level, the same *change*. This cannot be proved, since it is about something that did not happen. But it can be made to look bad:

```output
gap treated minus untreated in six-week blocks, last block before the change = 0
   0.22   0.29   0.18   0.13   0.00 |  -0.99  -1.22  -0.93  -0.96  -0.85
placebo: pretend the change came in week 15, use only weeks 0 to 29: -0.21, standard error 0.15
```

**Trends beforehand.** Before week 30 the gap should be flat. Here it moves by about 0.2 to 0.3, small next to the effect.

**Placebo.** Pretend that the rule came in week 15 and use only weeks before 30. There the effect must be zero. −0.21 with a standard error of 0.15: compatible with zero.

Now a market in which the treated shares were already improving slowly by themselves:

```output
same market, but the treated shares were already improving by 0.03 a week: estimate -2.06 (true -0.80), placebo -0.66, error 0.15
```

The estimate says −2.06. The truth is −0.80. The placebo sounds the alarm: −0.66, more than four standard errors. Whoever leaves out the placebo publishes an effect two and a half times too large.

> [!watch] A passed test is not a proof
> A flat gap beforehand does not exclude that something *else* happened in week 30 to these shares only: a new market maker, an index change, an earnings season. Write down each rival explanation, and what would have to be visible if it were true.

### Which errors are independent?

There are 40 × 60 = 2,400 share-weeks. But a share that is wide this week will be wide next week too. Whoever counts every week separately obtains a standard error of 0.05. If you make *one* number per share (its change) and compare 20 with 20, you get 0.17.

```output
2,000 markets, 95% interval by share: contains the truth in 95.0%
2,000 markets, 95% interval every week separately: contains the truth in 46.8%
```

The narrow interval contains the truth in only 47% of cases instead of 95%. The rule: **cluster at the level at which the rule was assigned**, here the share. If the exchange had chosen whole *industries*, the industry would be the unit. And with few units see F08.

Incidentally: our interval, −1.16 ± 0.34, just misses the true −0.80. That is one of the 5%. In real life you would not know.

### When the date is not the same for everyone

Often a rule comes in stages: some shares early, others later. The same regression is then dangerous, because it uses shares *already treated* as the comparison. If the effect grows with time, their growth is subtracted as if it were "the market".

```output
two rule dates, no untreated shares, effect grows by 1 each period (periods 0 to 4; early from 1, late from 3)
  true average effect -2.17 | regression with share and period effects -0.17
  weight of each treated period: [ 0.5   0.5  -0.33 -0.33] [0.33 0.33]
```

The true average effect is −2.17. The regression says −0.17. Look at the weights: the later periods of the early group enter with a **negative** weight.

The way out (Callaway and Sant'Anna): estimate a separate effect for each group and each period, compared only with shares that are *not yet* or never treated, and average them only at the end with weights that you choose.

### Exercises

**1.** Treated: from 8.0 to 7.5. Comparison group: from 5.0 to 4.8. Effect?

<details class="answer">
<summary>Solution</summary>

−0.5 − (−0.2) = **−0.3**.

</details>

**2.** A colleague compares only *after* the change: 7.99 against 6.72, "the rule makes spreads wider by 1.27". What is missing?

<details class="answer">
<summary>Solution</summary>

The treated shares were 2.43 wider **before** as well (8.16 − 5.73). The difference in level has nothing to do with the rule. It has in fact shrunk by 1.16.

</details>

**3.** The exchange chose precisely those shares whose spread had just been exceptionally wide. Why is this dangerous even though both groups have the same long-term trend?

<details class="answer">
<summary>Solution</summary>

**Return to the average.** An exceptionally wide spread usually narrows again by itself. The treated shares would have improved without the rule too, so the trends are not parallel. You recognise it by a hump in the gap shortly *before* the change.

</details>

**4.** Verify the regression's −0.17 from its weights (0.50, 0.50, −0.33, −0.33 for the early group with effects −1, −2, −3, −4, and 0.33, 0.33 for the late one with −1, −2).

<details class="answer">
<summary>Solution</summary>

−0.5 − 1 + 1 + 1.333 − 0.333 − 0.667 = **−0.17**. The two largest effects count *against* you.

</details>

**5.** Design the check for your own rule change: what do you write down before you see data after the change?

<details class="answer">
<summary>Solution</summary>

Which shares are treated and why; the comparison group; the outcome and its unit; the window; the level of clustering; the placebo dates; the minimum effect that would matter economically; and the rival explanations with a prediction for each.

</details>

### The whole program

Run it with `python learn/quant/topics/F07/lab/further.py` from the project folder. Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""A rule change for half of the shares: what did it do to the spread? Simulated, so the true answer is known (-0.80 bp)."""
import numpy as np

rng = np.random.default_rng(4)
SHARES, WEEKS, START, TRUE = 40, 60, 30, -0.80              # 20 shares get the new rule from week 30


def market(extra_trend=0.0, rng=rng):
    level = rng.normal(6, 1.5, SHARES)[:, None]             # each share has its own usual spread
    level[:20] += 2                                         # the treated ones are less liquid
    common = np.cumsum(rng.normal(0, 0.15, WEEKS)) + np.where(np.arange(WEEKS) >= START, 1.0, 0)   # the whole market gets dearer
    own = np.zeros((SHARES, WEEKS))
    shock = rng.normal(0, 0.45, (SHARES, WEEKS))
    own[:, 0] = shock[:, 0]
    for t in range(1, WEEKS):
        own[:, t] = 0.8 * own[:, t - 1] + shock[:, t]       # a share that is wide stays wide for weeks
    y = level + common + own
    y[:20, START:] += TRUE
    y[:20] += extra_trend * np.arange(WEEKS)
    return y


def did(y, start=START, last=WEEKS):
    """Change of each share, then treated minus untreated. One number per share, so the shares are the clusters."""
    change = y[:, start:last].mean(1) - y[:, :start].mean(1)
    a, b = change[:20], change[20:]
    return a.mean() - b.mean(), np.sqrt(a.var(ddof=1) / 20 + b.var(ddof=1) / 20)


def naive_se(y):
    """Pretends that every share-week is a separate piece of evidence."""
    before, after = y[:, :START], y[:, START:]
    r = np.concatenate([before - before.mean(1, keepdims=True), after - after.mean(1, keepdims=True)], 1)
    r = r - np.stack([r[:20].mean(0)] * 20 + [r[20:].mean(0)] * 20)
    return np.sqrt(r.var() * (1 / (20 * START) + 1 / (20 * (WEEKS - START))) * 2)


y = market()
t0, t1, c0, c1 = y[:20, :START].mean(), y[:20, START:].mean(), y[20:, :START].mean(), y[20:, START:].mean()
print("average spread in bp      before    after   change")
print(f"  with the new rule      {t0:7.2f}  {t1:7.2f}  {t1 - t0:7.2f}")
print(f"  without                {c0:7.2f}  {c1:7.2f}  {c1 - c0:7.2f}")
d, se = did(y)
print(f"  difference of the changes: {d:.2f}, standard error {se:.2f} (by share), {naive_se(y):.2f} (every week counted separately)")

gaps = y[:20].mean(0) - y[20:].mean(0)
base = gaps[START - 6:START].mean()
print("\ngap treated minus untreated in six-week blocks, last block before the change = 0")
print("  " + "  ".join(f"{gaps[k:k + 6].mean() - base:5.2f}" + (" |" if k == START - 6 else "") for k in range(0, WEEKS, 6)))
fake, fake_se = did(y, 15, START)
print(f"placebo: pretend the change came in week 15, use only weeks 0 to 29: {fake:.2f}, standard error {fake_se:.2f}")

w = market(extra_trend=-0.03, rng=np.random.default_rng(4))
d2, se2 = did(w)
f2, fs2 = did(w, 15, START)
print(f"\nsame market, but the treated shares were already improving by 0.03 a week: estimate {d2:.2f} (true -0.80), placebo {f2:.2f}, error {fs2:.2f}")

sims = [(did(m)[0], did(m)[1], naive_se(m)) for m in (market() for _ in range(2000))]
s = np.array(sims)
for name, col, z in (("by share", 1, 2.02), ("every week separately", 2, 1.96)):
    print(f"2,000 markets, 95% interval {name}: contains the truth in {np.mean(np.abs(s[:, 0] - TRUE) < z * s[:, col]):.1%}")

print("\ntwo rule dates, no untreated shares, effect grows by 1 each period (periods 0 to 4; early from 1, late from 3)")
Y = np.zeros((2, 5))
D = np.zeros((2, 5))
for g, first in enumerate((1, 3)):
    for t in range(5):
        if t >= first:
            Y[g, t], D[g, t] = -(t - first + 1), 1
demean = lambda a: a - a.mean(1, keepdims=True) - a.mean(0, keepdims=True) + a.mean()
dd = demean(D)
print("  true average effect", round(Y[D == 1].mean(), 2), "| regression with share and period effects", round((dd * Y).sum() / (dd * D).sum(), 2))
print("  weight of each treated period:", np.round(dd / (dd * D).sum(), 2)[0][1:], np.round(dd / (dd * D).sum(), 2)[1][3:])
```

</details>
