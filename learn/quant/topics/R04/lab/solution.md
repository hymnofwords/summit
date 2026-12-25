# Lab solution

### Part A

1.

| Split after x = | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|
| Sum of squared errors | 76 | 58 | **10** | 58 | 62.8 |

The best split is after x = 3. Its leaves predict 3 and −5.

2.

| Tree | Training | Later rows |
|---|---|---|
| no split, forecast −1 | 106 | 111 |
| one split | 10 | **23** |
| one leaf per row | 0 | 59 |

The largest tree is perfect on the training rows and more than twice as bad as the single split on later ones.

### Part B

3. The average is −1. The residuals are 5, 3, 4, −4, −2, −6 and the first tree predicts 4 and −4.

| | Rows 1 to 3 | Rows 4 to 6 | Training error |
|---|---|---|---|
| start | −1 | −1 | 106 |
| after round 1 | 1 | −3 | 34 |
| after round 2 | 2 | −4 | 16 |

### Part C

4. Row 50 covers days 51 to 60. Row 47 covers 48 to 57 and shares **7**. Row 49 shares **9**. Row 55 covers 56 to 65 and shares **5**.
5. Row **190**, which covers days 191 to 200. Row 200 starts with day 201.

### Part D

6. and 7.

| Forecasts | Brier | Log-loss |
|---|---|---|
| model, 80% and 40% | 0.260 | 0.725 |
| constant 50% | 0.250 | 0.693 |
| repaired, 60% and 40% | **0.240** | **0.673** |

For the first group the Brier score is 0.6 × 0.04 + 0.4 × 0.64 = 0.28, for the second 0.4 × 0.36 + 0.6 × 0.16 = 0.24. The model is worse than a constant 50%. Its **order** is useful, since the first group won more often. Its **80%** was too confident.

### Failure case

The Brier score is **1**, its largest value. The log-loss is −log(0), which is infinite, so the average over all trades is infinite too. Many programs quietly replace 0 and 1 by something like 0.000001 and report a large but finite number. Look for that limit before you compare two programs. A better repair is to ask why the model claims certainty, and to calibrate it.

Step 7 must be repeated on new trades because the 60% was calculated from the same ten trades it was judged on. It could not fail to look better.

### How to check yourself

- A split can never raise the training error. All five sums are below 106.
- Each boosting round with rate 0.5 halves the distance to the leaf averages 3 and −5.
- The recorded output also shows a random series with 10-day labels: the out-of-bag accuracy is 0.80 although nothing can be predicted. The later test gives 0.59. That covers only about ten separate 10-day periods, so luck alone can explain the distance from 0.5.
