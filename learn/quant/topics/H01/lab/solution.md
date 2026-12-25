# Lab solution

### Signals

| Day | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|---|---|
| Sum of the last 3 returns | +0.8 | −2.2 | −0.1 | −0.3 | +2.0 | −2.8 | −2.0 | −0.9 |
| Trend holds | 1 | 0 | 0 | 0 | 1 | 0 | 0 | 0 |
| Yesterday's return | +0.6 | −2.5 | +1.8 | +0.4 | −0.2 | −3.0 | +1.2 | +0.9 |
| Reversion holds | 0 | 1 | 0 | 0 | 0 | 1 | 0 | 0 |

### Results

| | Trend | Reversion |
|---|---|---|
| Returns on held days | −2.5 − 3.0 = −5.5 | 1.8 + 1.2 = 3.0 |
| Changes of position | 4 | 4 |
| Rule net | −5.5 − 0.4 = −5.90 | 3.0 − 0.4 = 2.60 |
| w | 2 ÷ 8 = 0.25 | 0.25 |
| Benchmark net | 0.25 × (−2.0) − 0.025 = −0.525 | −0.525 |
| D | −5.375 | 3.125 |
| D2, costs doubled | −5.750 | 2.750 |
| Verdict | **Reject** | **Pass** |

The benchmark holds as much as the rule does on average. Otherwise a rule would look good only because it was rarely in a falling market.

### Reading the result

"Pass" is what the written plan says, so that is what you report. It is still weak: **two** trades, on invented numbers. In a real study it would earn the rule one single run on sealed data, nothing more.

A stranger would probably have asked: What happens on a missing day? What if the sum is exactly 0? Which day pays the cost when a position changes? If your plan did not say, add a dated line. Here a missing or doubled day makes the run invalid, and the log keeps it.

### The log

Each entry's fingerprint includes the one before. Change a word in the first entry of a copy, and every later fingerprint changes, the last one too. That proves the log was not edited **after** you gave somebody the last fingerprint. It does not prove that you wrote down everything.
