# Lab · Lock two plans, then judge them

Two invented rules on one invented fund. Write the plan for both **before** computing anything.

Daily returns in percent. The three warm-up days only feed the signals and are not scored.

| Day | warm-up | warm-up | warm-up | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| Return | +0.5 | −0.3 | +0.6 | −2.5 | +1.8 | +0.4 | −0.2 | −3.0 | +1.2 | +0.9 | −0.6 |

- **Trend rule:** hold on day t if the returns of the previous 3 days add to more than 0.
- **Reversion rule:** hold on day t if the return on day t − 1 was −2.0% or lower.
- Position is 1 or 0. Cost is 0.10% per change of position, starting in cash, with no closing cost. Returns are added, not compounded. Cash earns nothing.
- Benchmark: a fixed holding w equal to the rule's average position over days 1 to 8, with one entry cost of 0.10% × w.
- D is rule net minus benchmark net over the 8 days, in percentage points. D2 is the same with all costs doubled.
- Reject if D ≤ 0 or D2 ≤ 0. Pass if D ≥ 0.50 and D2 > 0. Otherwise inconclusive.

### Do this

1. For each rule write a plan: payer and mechanism, one thing that should not happen if you are right, eligibility, metric, benchmark, trials and verdicts.
2. Give your plan and only your plan to another person, or reread it a day later. Note every question it fails to answer, and fix it by adding, not editing.
3. Now compute positions, w, D, D2 and the verdict for both rules by hand. Then check them with code.
4. Keep a log with at least: both plans, one failed run (make one by feeding in a duplicated day and have your code refuse it), the good runs, and one idea you dropped without running.
5. Chain the log with SHA-256. Edit the first entry in a copy and confirm that the last fingerprint changes.

Eight days prove nothing about either rule. The lab is about whether your plan can be followed.
