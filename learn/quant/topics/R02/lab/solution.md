# Lab solution

1. Concurrency for bars 0 to 10: **1, 2, 2, 3, 2, 1, 1, 1, 0, 1, 1**.
2. and 5.

| Label | Shares | Uniqueness | Weight, sum 4 |
|---|---|---|---|
| P | 1, 1/2, 1/2, 1/3 | **0.583** | 0.831 |
| Q | 1/2, 1/2, 1/3, 1/2 | **0.458** | 0.653 |
| R | 1/3, 1/2, 1, 1, 1 | **0.767** | 1.092 |
| S | 1, 1 | **1.000** | 1.424 |

The uniqueness values add up to 2.808, so every weight is the value × 4 ÷ 2.808.

3. 4 × 0.583 + 4 × 0.458 + 5 × 0.767 + 2 × 1 = **10**. Each covered bar was split into shares that add up to one, and ten bars are covered.
4. With Q already drawn:

| Candidate | Shares | Average | Chance |
|---|---|---|---|
| P | 1, 1/2, 1/2, 1/2 | 0.625 | **21.4%** |
| Q again | 1/2 four times | 0.500 | **17.1%** |
| R | 1/2, 1/2, 1, 1, 1 | 0.800 | **27.4%** |
| S | 1, 1 | 1.000 | **34.2%** |

The averages add up to 2.925.

6. Weights: **−0.4, −0.12, −0.064, −0.0416**. The differenced value is 13 − 0.4 × 11 − 0.12 × 10 = **7.4**. A plain difference would be 2. The larger value still contains part of the price level.
7. From the share of ups: **1 bit**. Knowing the current bar: **0 bits**, since down always follows up and up always follows down. The first number ignores order.

### Failure case

The average of 10, 11, 13 is 11.33, so the value for 11 is **−0.33**. With 30 added the average is 16, and the value becomes **−5**. A number that was "known" on day 2 has changed because of day 4. A backtest using it would trade on future information.

One repair is the average of the values **up to that day**: for 11 it is 10.5, so the value is +0.5, and it stays +0.5 whatever comes later.

### How to check yourself

The recorded output also prints weights with time decay and a comparison on 400 simulated prices. There, d = 0.4 keeps a correlation of 0.886 with the price level, and d = 1 keeps 0.053. That shows memory. It does not show better predictions.
