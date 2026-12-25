# Lab solution

```python
import random, math

def run(seed, skew, steps=500, gamma=0.1, sigma=0.3, half=0.6):
    rng = random.Random(seed)
    mid, q, cash, worst, peak, dd = 100.0, 0, 0.0, 0, 0.0, 0.0
    for t in range(steps):
        left = 1 - t / steps
        r = mid - (q * gamma * sigma ** 2 * left * 20 if skew else 0)
        bid, ask = r - half, r + half
        # Prevent self-crossing quotes: clamp if skew pushes bid >= ask or crosses mid aggressively
        if bid >= ask:
            bid, ask = mid - half, mid + half
        u1, u2 = rng.random(), rng.random()
        if u1 < 0.45 * math.exp(-1.5 * max(mid - bid, 0)):
            cash -= bid; q += 1
        if u2 < 0.45 * math.exp(-1.5 * max(ask - mid, 0)):
            cash += ask; q -= 1
        mid += rng.gauss(0, sigma)
        worst = max(worst, abs(q))
        value = cash + q * mid
        peak = max(peak, value)
        dd = max(dd, peak - value)
    # Terminal liquidation (flattened state) — update peak & drawdown AFTER paying liquidation fee
    value = cash + q * mid - abs(q) * (0.1 + 0.02 * abs(q))
    peak = max(peak, value)
    dd = max(dd, peak - value)
    return value, worst, dd

for skew in (False, True):
    res = [run(s, skew) for s in range(500)]
    m = sum(r[0] for r in res) / len(res)
    sd = math.sqrt(sum((r[0] - m) ** 2 for r in res) / len(res))
    mean_dd = sum(r[2] for r in res) / len(res)
    worst_dd = max(r[2] for r in res)
    print(f"skew={skew}: mean={m:.1f} sd={sd:.1f} mean_q={sum(r[1] for r in res)/500:.1f} mean_max_dd={mean_dd:.1f} worst_path_dd={worst_dd:.1f}")
```

- **Terminal liquidation in drawdown:** Drawdown is updated *after* flattening the terminal position. For example, holding `q = 10` at a flat mark equal to the prior peak pays `10 × (0.1 + 0.02 × 10) = 10 × 0.30 =` **`3.0`** in liquidation fees, causing **`3.0`** of drawdown on its own.
- **Both tail summaries reported:** Report both the **mean of path max-drawdowns** and the **worst single path max-drawdown**.
- **Crossed-quote rule:** Clamp or reject any skewed quote where `bid >= ask` rather than submitting a crossed market.
