# Lab solution

### Part A

| | Range | Direction | Claimed size |
|---|---|---|---|
| a | 0.18 to 0.42 | positive | **excluded**, far too high |
| b | −0.28 to 1.28 | not settled | not excluded |
| c | −0.34 to 0.44 | not settled | **excluded** |
| d | 0.31 to 1.09 | positive | not excluded |

Case b is underpowered. Case d supports the claim. Case a is a real effect of a much smaller size. Case c is evidence against the claim as stated and leaves open whether there is a small effect.

### Part B

3.

| Month | Position | Result | | Month | Position | Result |
|---|---|---|---|---|---|---|
| Jan | + | 2.0 | | Jul | + | 3.0 |
| Feb | − | 1.5 | | Aug | − | 0.5 |
| Mar | + | 1.0 | | Sep | − | 2.5 |
| Apr | + | 2.5 | | Oct | + | 1.5 |
| May | − | 2.0 | | Nov | − | −2.0 |
| Jun | + | −1.0 | | Dec | − | 1.0 |

The sum is 14.5 and the average **1.208%**. The claimed 1.2% is reproduced.

| Version | Average | Standard error | Range | After costs |
|---|---|---|---|---|
| 4. and 5. as claimed | **1.208** | 0.424 | 0.28 to 2.14 | 1.083 |
| 6. sign one month later | **0.625** | 0.526 | −0.53 to 1.78 | 0.500 |
| 7. always +1 | **0.292** | 0.552 | −0.92 to 1.51 | 0.283 |

5. The claimed version trades 1 unit at the start and 2 in February, March, May, June, August, October and November: 15 units, or 1.5% in the year.
6. The average halves, and zero is well inside the range. If the sign really arrives late, these twelve months do not show that the rule earns anything.

**A fair verdict.** The number is reproduced under the stated rule, and its range is above zero. Twelve months are few, and the claim describes only 2023. With a sign that arrives a month later the result is not settled, so before any use you must prove **when** the sign was published.

### Part C

8. The usual differences are the first month (which sign belongs to January?), the sample or population formula for the standard deviation, and the starting trade. Each one shows a line that the rules left open. Add it to the claim sheet.

### Failure case

The results are −2.0, −1.5, 1.0, −2.5, −2.0, −1.0, −3.0, 0.5, −2.5, −1.5, −2.0. The average is −16.5 ÷ 11 = **−1.5%**. The sign is known only at the end of the month, so nobody could hold that position during the month. The version is an implementation error. It says nothing about the claim, neither for nor against. A mistake in timing does not always flatter: here it makes a good rule look terrible.

### How to check yourself

- Changing one assumption must change only the positions. The returns stay the same.
- The recorded output also shows a daily series whose whole profit comes from three days. Without them the Sharpe ratio turns negative.

### Independent challenge (instructor reference check, Project P11)

For 1,000 cases with sensitivity 80% and specificity 90%:
- **10% prevalence** (100 pos, 900 neg): `80` TP, `90` FP → precision `80 / 170 =` **47.06%**.
- **30% prevalence** (300 pos, 700 neg): `240` TP, `70` FP → precision `240 / 310 =` **77.42%**.

Prevalence alone cannot determine precision without sensitivity and specificity. Reject `next_month_vol` because it is timestamped after the prediction date; removing it requires a clean refit and freshly measured sensitivity, specificity, and precision (never assume the old scores survive).
