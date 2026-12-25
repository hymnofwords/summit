# Lab solution

### Part A

1. The sums with y are 4 + 2 + 1 + 5 = 12 for x₁ and 4 − 2 − 1 + 5 = 6 for x₂. Squares add up to 4.

| Method | β₁ | β₂ | Error on the later rows |
|---|---|---|---|
| Least squares | 12 ÷ 4 = 3 | 6 ÷ 4 = 1.5 | 1.417 |
| Ridge, λ = 4 | 12 ÷ 8 = 1.5 | 6 ÷ 8 = 0.75 | **0.229** |
| Lasso, λ = 12 | (12 − 6) ÷ 4 = 1.5 | (6 − 6) ÷ 4 = **0** | 0.417 |

2. The least-squares predictions are 4.5, 1.5 and −1.5, so the errors are 2, 0.5 and 0. Ridge is best on these three rows. Three rows cannot show that ridge is better in general.
3. The new sum is 120 and the new squares add up to 400. Ridge gives 120 ÷ 404 = 0.297 per new unit, or **2.97** in the old unit instead of 1.5. The charge now hardly touches x₁.

### Part B

4.

| Based on | Average | Standard deviation | Scaled value of 10 |
|---|---|---|---|
| training rows | 25 | 11.18 | **−1.34** |
| all five rows | 40 | 31.62 | **−0.95** |

### Part C

5.

| | Root mean squared error | Gain before costs | Units | Net |
|---|---|---|---|---|
| A | **22.7** | 170 | 1 + 5 × 2 = 11 | 170 − 330 = **−160** |
| B | 30.2 | 50 | 1 | 50 − 30 = **+20** |

A has the smaller error and loses money. At a cost of c per unit, A earns 170 − 11c and B earns 50 − c. They are equal at c = **12**. Below 12, A is better.

### Failure case

The test value 100 raised the average and the spread, so every training row was scaled with a number from the future. In code, look for a scaler that is fitted before the split, or a fit call that receives the full table. Another check: change the test rows. The scaled training rows must not move.

### How to check yourself

The recorded output repeats these figures. It also shows a larger made-up case with 20 inputs, of which 2 matter. There, lasso set 15 of 20 weights to zero and ridge none.
