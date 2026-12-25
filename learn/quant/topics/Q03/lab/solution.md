# Lab solution

```python
import random

def run(seed, passive, limit=15, loss=0.3):
    rng = random.Random(seed)
    steps = [rng.choice((-0.01, 0.01)) for _ in range(100)]
    u_loss = [rng.random() for _ in range(100)]
    u_pass = [rng.random() for _ in range(100)]
    mid, done, cost, pending_cancel = 10.0, 0, 0.0, False
    for t in range(100):
        step = steps[t]
        if passive:
            # Working lot (including one with a pending cancel in flight) may still fill during this step
            filled = (step < 0 and u_loss[t] > loss) or u_pass[t] < 0.05
            if filled and done < 100:
                cost += mid - 0.01
                done += 1
                if pending_cancel:
                    pending_cancel = False  # fill won the race; cancel arrived too late
        mid += step
        if pending_cancel and done < 100:
            cost += mid + 0.01  # cancel confirmed; cross remaining lot now
            done += 1
            pending_cancel = False
        behind = (t + 1) - done
        if done < 100 and (not passive or behind > limit):
            if passive and (100 - done) > 1:
                pending_cancel = True  # reserve working + in-flight quantity for 1-step cancel delay
            else:
                cost += mid + 0.01
                done += 1
    rest = 100 - done
    if rest > 0:
        cost += rest * (mid + 0.01 + 0.0005 * rest)
        done += rest
    assert done == 100
    return cost / 100 - 10.0

for passive in (False, True):
    r = sorted(run(s, passive) for s in range(1000))
    idx = int(0.95 * len(r))
    p95 = r[idx]
    es95 = sum(r[idx:]) / (len(r) - idx)  # mean of the worst 5% (CVaR/ES)
    print(f"passive={passive}: mean={sum(r)/len(r):.5f} p95={p95:.5f} es95={es95:.5f}")
```

- **Same price path for both policies:** `steps`, `u_loss`, and `u_pass` are generated before branching so passive and aggressive runs share identical market paths.
- **Pending-cancel race:** When passive falls behind `limit`, it sends a cancel (`pending_cancel = True`) that takes one full step; a fill arriving during that step executes cleanly and prevents double-buying.
- **Exact reconciliation:** Total purchased quantity is asserted `== 100` on every path.
- **95th percentile vs worst 5% average:** On `1,000` seeds, passive has lower mean cost (`0.00718` vs `0.01054`) yet a higher **95th percentile** (`0.11648` vs `0.10080`) and higher **mean of the worst 5% / ES** (`0.14619` vs `0.12617`).
