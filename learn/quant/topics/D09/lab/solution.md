# Lab solution

```python
def solve(cap, cap2=1.0):
    if cap + cap2 < 1:
        raise ValueError("infeasible: the caps cannot hold all the money")
    w1 = min(max(0.8, 1 - cap2), cap)
    w2 = 1 - w1
    lam_minus = 0.16 * w2 - 0.04 * w1
    mu = max(lam_minus, 0.0)          # price of the first cap
    mu2 = max(-lam_minus, 0.0)        # price of the second cap
    lam = 0.16 * w2 + mu2
    return w1, w2, lam, mu, mu2
def verify_kkt(w1, w2, lam, mu, mu2, cap, cap2=1.0, tol=1e-9):
    checks = {
        "budget": abs(w1 + w2 - 1.0) <= tol,
        "primal_cap1": w1 <= cap + tol,
        "primal_cap2": w2 <= cap2 + tol,
        "dual_mu1_nonneg": mu >= -tol,
        "dual_mu2_nonneg": mu2 >= -tol,
        "stationarity_1": abs(0.04 * w1 - lam + mu) <= tol,
        "stationarity_2": abs(0.16 * w2 - lam + mu2) <= tol,
        "slack_1": abs(mu * (w1 - cap)) <= tol,
        "slack_2": abs(mu2 * (w2 - cap2)) <= tol,
    }
    return all(checks.values()), [k for k, ok in checks.items() if not ok]

sol = solve(0.7)
ok, bad = verify_kkt(*sol, cap=0.7)
assert ok and bad == []
# Wrong-sign multiplier must fail even when the weights are unchanged
ok_bad, bad_list = verify_kkt(sol[0], sol[1], sol[2], -sol[3], sol[4], cap=0.7)
assert not ok_bad and "dual_mu1_nonneg" in bad_list
```

At cap 0.7: (0.7, 0.3), lambda 0.048, mu 0.020, mu2 0.0. All five KKT groups pass (budget, primal caps, multiplier signs, stationarity, complementary slackness). Flipping `mu` to `−0.020` with unchanged weights fails dual feasibility and stationarity. The objective falls from 0.01700 to 0.01681 at cap 0.71.
