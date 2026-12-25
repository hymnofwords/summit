# Lab solution

### Part A

1. and 2.

| p | 0.60 | 0.62 | 0.58 | 0.61 | 0.80 | 0.60 |
|---|---|---|---|---|---|---|
| m | 0.162 | 0.195 | 0.129 | 0.178 | 0.547 | 0.162 |
| rounded | 0.25 | 0.25 | 0.25 | 0.25 | 0.50 | 0.25 |

3. The exact version trades **0.903**, the rounded version **0.50**. You give up accuracy: on most days you hold 0.25 where the formula asked for 0.13 to 0.20. If that is too much, use smaller steps or round down.

### Part B

| | A | B | C | D | Gross | Net |
|---|---|---|---|---|---|---|
| wish | 0.60 | 0.50 | −0.40 | 0.30 | 1.80 | 1.00 |
| 4. cap, then scale | 0.225 | 0.225 | −0.225 | 0.225 | **0.90** | 0.45 |
| 5. scale, then cap | 0.25 | 0.25 | −0.20 | 0.15 | **0.85** | 0.45 |

6. Both respect the limits. The first treats all four alike, although the model wanted twice as much A as D. The second keeps more of the order of preference and uses less of the gross limit. Either can be right. Write the order into the rules, because the two give different trades.

### Part C

7. In the order 1 to 4: 11 + 24 + 39 + 56 = **130**. In the order 4 to 1: 44 + 36 + 26 + 14 = **120**. Nothing changed except who finished first.
8. Tie each number to the fold: calculate a seed from the run number and the fold name, and draw from that. Then sort the results by fold name and add. Both orders now give the same total.

### Part D

9. X is rejected: it predicts better and earns less after costs. Y is rejected: 40 milliseconds is over the limit. Z passes all listed gates.
10. Very little. The standard error of a yearly Sharpe ratio over 60 days is about √(252 ÷ 60) = 2.0, so a gain of 0.17 can easily be luck. A fair decision is to keep Z in shadow until a length that you fix now, or to give it a small share of the capital with a stop rule.

### Failure case

The size is **0.16**, as for every p of 0.60. The average result is 0.6 × 1 − 0.4 × 1.8 = **−0.12**. The formula knows neither the size of wins and losses nor the costs. Check the average result after costs before sizing, and trade nothing if it is not positive.

### How to check yourself

- p = 0.5 must give a size of 0.
- After every limit, recalculate gross and net from the final weights.
