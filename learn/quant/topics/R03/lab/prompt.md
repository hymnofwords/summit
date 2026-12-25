# Lab · Weights by hand, then money

Three small exercises on made-up numbers. A spreadsheet is enough.

### Part A · Four rows, two inputs

| x₁ | −1 | −1 | 1 | 1 |
|---|---|---|---|---|
| **x₂** | −1 | 1 | −1 | 1 |
| **y** | −4 | −2 | 1 | 5 |

Each input has average 0, and x₁ × x₂ adds up to 0. The charge is added to the plain sum of squared errors, as in lesson 2.

1. Find both weights with least squares, with ridge at λ = 4, and with lasso at λ = 12.
2. Three later rows arrive: (1, 1) with y = 2.5, (1, −1) with y = 1.0, and (−1, 1) with y = −1.5. Calculate the mean squared error of each method on these rows. Which one is best here?
3. Record x₁ in a unit that makes its numbers ten times larger: −10, −10, 10, 10. Repeat ridge with λ = 4 and convert the weight back to the old unit. What changed?

### Part B · Scaling

A column has the training values 10, 20, 30, 40. A later test row has 100.

4. Calculate the average and standard deviation (divide by the number of rows) from the training rows, then from all five rows. What is the scaled value of the first row, 10, in each case?

### Part C · Two forecasts

Daily figures in basis points. The position is +1 when the forecast is positive and −1 when it is negative. You start with no position. Every unit traded costs 30, and going from +1 to −1 trades two units. The final position stays open.

| Day | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---|---|---|---|---|---|
| Real return | 40 | −30 | 20 | −10 | 50 | −20 |
| Forecast A | 10 | −10 | 10 | −10 | 10 | −10 |
| Forecast B | 8 | 8 | 8 | 8 | 8 | 8 |

5. For each forecast calculate the root mean squared error, the gain before costs, the units traded and the net gain.

### Failure case

Do Part B the wrong way on purpose: scale with all five rows. Describe exactly how the test row has reached into the training rows, and say how you would notice this in somebody else's code.

### Hand in

- a table of weights and later errors, and your sentence on units;
- both scalings;
- the comparison of A and B, with your choice and the level of cost at which you would change it.
