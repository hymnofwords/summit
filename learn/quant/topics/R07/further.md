# Going further · Why a rich model learns noise

*Optional. This sheet goes deeper than the five lessons and does not count towards completing the topic.*

### R07.05.b · A family is as dangerous as its best excuse

You do not fit *one* model. You search a **family** and keep the member that fits best. How much does the past flatter you?

Here is a test that needs no market data. Toss a coin for each day: +1 or −1. Then look for the member of your family that agrees best with the coins. There is nothing to learn. The better the family does nevertheless, the more it can "explain" chance.

The average best agreement is called the **Rademacher average** of the family:

$$R_n = E\Big[\sup_f \Big|\frac1n\sum_i \varepsilon_i f(x_i)\Big|\Big]$$

(The ε_i are the coins.) If you did T03's sheet, you have already calculated one: "search on a market without a signal" is exactly this.

**The theorem (symmetrisation).** For independent observations:

average of the largest gap between past and future ≤ **2 × R_n**.

So one number, which you can simulate, limits the overfitting of an entire family.

<details class="proof">
<summary>Why coins appear in the proof</summary>

Imagine a second, fresh sample x′ of the same size. The true mean of f is the average over fresh samples. So the largest gap is, on average, at most the largest difference between the two samples:

E sup |mean over x − truth| ≤ E sup |(1/n)Σ(f(x_i) − f(x′_i))|

Now x_i and x′_i are interchangeable: independent, with the same distribution. Exchanging them changes only the sign of the term. So we can decide by coin whether to exchange, without changing the average:

= E sup |(1/n)Σε_i(f(x_i) − f(x′_i))| ≤ 2 × E sup |(1/n)Σε_i f(x_i)|.

The *exchangeability* was the decisive step. Daily returns with volatility clusters are not independent, and then this step fails. For time series one uses blocks, or treats the bound as a guide only.

</details>

### Measuring richness

```output
rules    unrelated    slowly varied    limit sqrt(2 ln(2m) / n)
    1        0.036            0.036         0.053
   10        0.085            0.058         0.109
  100        0.122            0.072         0.146
 1000        0.153            0.077         0.174
```

![Average agreement with coins against the number of rules.](figures/richness.svg)

**Number of rules.** With m rules, R_n grows only like √(ln m/n). From 10 to 1,000 unrelated rules it does not even double.

**How different they are.** 1,000 moving-average rules with lookbacks from 20 to 900 days achieve 0.077, less than 10 unrelated ones. What counts is not the number of buttons but how many *different* behaviours they produce.

```output
linear forecasts with d inputs and weights of total length 1: average best agreement, and sqrt(d / n)
  d =   1: 0.036   0.045
  d =  10: 0.141   0.141
  d =  50: 0.317   0.316
  d = 200: 0.631   0.632
```

**Number of inputs.** For linear forecasts it is √(d/n), if the total length of the weights is limited to 1. With 200 inputs on 500 days, a purely random target is fitted with an agreement of 0.63. A ridge penalty keeps the weights short, and thereby reduces R_n directly.

> [!watch] And networks?
> A network with a million weights can fit any coin sequence perfectly: R_n = 1, and the bound says nothing. Nevertheless such networks sometimes predict well. Why is not fully understood; the training method itself seems to prefer simple solutions. In finance do not rely on it. Test it (T07).

### R07.04.b · Learning a representation without labels

Labels are scarce: 5,000 days are 1,000 separate weeks. But there are many *prices*. The idea of **self-supervised learning**: invent a task for which the data itself has the answers. Hide parts of a series and let the network guess them from the rest. What it learns in the process is an internal description, a **representation**. Afterwards a small linear model on top of it learns the actual task.

**PatchTST** (Nie and co-authors, ICLR 2023) uses two simple ideas for series:

1. **Patches.** Not every day is a token, but a piece of 16 days, starting every 8 days.
2. **Channel independence.** Each series passes through the same network separately. The network does not get to see that series 3 is the dollar.

```output
patches: length 16, step 8
  96 days: 12 patches, attention table 9,216 -> 144 (64 times smaller)
  336 days: 42 patches, attention table 112,896 -> 1,764 (64 times smaller)
  512 days: 64 patches, attention table 262,144 -> 4,096 (64 times smaller)
```

The number of patches: (336 − 16)/8 + 1 = 41, plus one because the end is padded: 42. Attention compares every token with every other one, so the table becomes 64 times smaller, and the network can look back further at the same cost.

### What the paper shows, and what it does not

It shows lower forecast errors than earlier Transformers on public series, among them electricity use, traffic and weather. It does *not* show a profit. Electricity follows the clock and the season; daily returns do not. A result on *forecast error* does not carry over to *returns after costs*. That is a new experiment, with its own assumptions. We do it in T07.

Before it, four questions for every such paper:

- Was the simple rival (a linear model) given the **same tuning budget** and the same history? PatchTST's authors test six history lengths for the rival models and take the best one, a fair concession.
- Was the network *pre-trained* on data from after the test period (R07.04)?
- What remains if the learned part is removed or replaced by a *random* one?
- How large is the scatter between starting values?

### Exercises

**1.** A family has 40 rules that say ±1, on 1,000 days. Give the limit √(2 ln(2m)/n) and what it means for the hit rate.

<details class="answer">
<summary>Solution</summary>

√(2 × ln 80/1,000) = **0.094**. An agreement of a corresponds to a hit rate of ½ + a/2. So the best of 40 useless rules reaches on average at most about 54.7%.

</details>

**2.** How many patches does a history of 256 days give, with length 16 and step 8, padded once?

<details class="answer">
<summary>Solution</summary>

(256 − 16)/8 + 2 = **32**.

</details>

**3.** You double the training data, and R_n for your linear family falls from 0.32 to?

<details class="answer">
<summary>Solution</summary>

It behaves like √(d/n): 0.32/√2 = **0.226**.

</details>

**4.** Give an example of an assumption of the symmetrisation theorem that daily FX returns violate, and how you would adapt the coin experiment.

<details class="answer">
<summary>Solution</summary>

Independence: volatility clusters, so neighbouring days belong together. Toss *one coin per block* (for example per 20 days) instead of per day. Then the number of separate pieces of evidence is n/20, and R_n becomes larger, that is, more honest.

</details>

### The whole program

Run it with `python learn/quant/topics/R07/lab/further.py` from the project folder. Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""How well can a family of rules explain pure chance? Rademacher averages, and the arithmetic of patches."""
import numpy as np

rng = np.random.default_rng(8)
N = 500


def rademacher(outputs, draws=2000):
    """outputs: rules x days. Average over coin sequences of the best agreement with the coins."""
    eps = rng.choice([-1.0, 1.0], (draws, outputs.shape[1]))
    return np.abs(eps @ outputs.T).max(1).mean() / outputs.shape[1]


print("500 days, rules that say +1 or -1. Best agreement with coins, averaged over 2,000 coin sequences")
print("rules    unrelated    slowly varied    limit sqrt(2 ln(2m) / n)")
walk = np.cumsum(rng.standard_normal((1, N + 1000)), 1)
total = np.concatenate([[0.0], np.cumsum(walk[0])])
for m in (1, 10, 100, 1000):
    free = rng.choice([-1.0, 1.0], (m, N))
    looks = np.linspace(20, 900, m).astype(int)
    ma = np.array([[np.sign(walk[0, t] - (total[t + 1] - total[t + 1 - k]) / k) for t in range(1000, 1000 + N)] for k in looks])
    print(f"{m:5}    {rademacher(free):9.3f}    {rademacher(ma):13.3f}    {np.sqrt(2 * np.log(2 * m) / N):10.3f}")

x = rng.standard_normal((N, 200))
print("\nlinear forecasts with d inputs and weights of total length 1: average best agreement, and sqrt(d / n)")
for d in (1, 10, 50, 200):
    eps = rng.choice([-1.0, 1.0], (2000, N))
    print(f"  d = {d:3}: {np.linalg.norm(eps @ x[:, :d], axis=1).mean() / N:.3f}   {np.sqrt(d / N):.3f}")

print("\npatches: length 16, step 8")
for L in (96, 336, 512):
    k = (L - 16) // 8 + 2                                    # one more because the end is padded
    print(f"  {L} days: {k} patches, attention table {L * L:,} -> {k * k:,} ({L * L / k / k:.0f} times smaller)")
```

</details>
