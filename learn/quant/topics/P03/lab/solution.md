# Lab solution

```python
import random
from functools import lru_cache
from fractions import Fraction

@lru_cache(None)
def up(a, b):
    if a == 0: return 1.0
    if b == 0: return 0.0
    return 0.5 * (up(a - 1, b) + up(a, b - 1))

def exact_deplete(N=4, p=Fraction(2, 5)):
    """Exact depletion probabilities h(1..N-1) for unit-step random walk hitting 0 before N."""
    r = (1 - p) / p
    return {k: (r ** k - r ** N) / (1 - r ** N) for k in range(1, N)}

def simulate(n, N, p, trials=100000, seed=1, sizes=(1,), small_q_p=None):
    rng, hits = random.Random(seed), 0
    for _ in range(trials):
        q = n
        while 0 < q < N:
            pj = small_q_p if (small_q_p is not None and q == 1) else p
            q += 1 if rng.random() < pj else -rng.choice(sizes)
        hits += q <= 0
    return hits / trials

print("exact (p=0.4, N=4):", {k: f"{v} ({float(v):.5f})" for k, v in exact_deplete().items()})
print("sim (2,4,0.4):", simulate(2, 4, 0.4))
print("sim small-queue cancel (q=1 -> p=0.25):", simulate(2, 4, 0.4, small_q_p=0.25))
```

1. **Exact internal hitting probabilities (`N = 4, p = 0.4`, barriers 0 and 4):**
   - `h(1) =` **`57/65`** (`0.87692`)
   - `h(2) =` **`9/13`** (`0.69231`)
   - `h(3) =` **`27/65`** (`0.41538`)
2. `simulate(2, 4, 0.4)` lands near **`0.692`** with standard error `√(0.692 × 0.308 ÷ 100,000) ≈` **`0.0015`**.
3. The two-queue race `up(a, b)` is kept separate from the single-queue barrier depletion.
4. Larger removal sizes (`1..5`) raise the depletion probability sharply above `9/13`.
5. **State-dependent small-queue cancellation (`p_join = 0.25` at `q = 1`, `0.40` for `q ≥ 2`):** solve `h(1) = 0.75 + 0.25 h(2)`, `h(2) = 0.6 h(1) + 0.4 h(3)`, `h(3) = 0.6 h(2)` → depletion probability rises above `9/13` across all three internal states.
