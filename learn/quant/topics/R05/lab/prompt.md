# Lab · Twins, signs and gaps

Everything here fits in a spreadsheet.

### Part A · Shuffle twins

Columns A and B are identical, and y is always 2 × A.

| Row | 1 | 2 | 3 | 4 |
|---|---|---|---|---|
| A and B | 1 | 2 | 3 | 4 |
| y | 2 | 4 | 6 | 8 |

Model 1 forecasts A + B. Model 2 forecasts 2 × A + 0 × B. To shuffle a column, **reverse its order**: 4, 3, 2, 1.

1. Check that both models forecast perfectly.
2. For each model calculate the mean squared error after shuffling only A, only B, and both together. Put the six numbers in a table.
3. A colleague compares the two scores of A and concludes that A matters less for the first forecast than for the second. What can you say?

### Part B · Line up two periods

The reference vector is (0.8, 0.6). Two later runs return (−0.6, −0.8) and (0.6, −0.8).

4. Calculate both dot products and align the sign where that makes sense. Which run found something else?
5. In the reference period, group 0 has a volatility of 0.5% and group 1 has 2.5%. In the new period, group 0 has 2.4% and group 1 has 0.6%. Four new days carry the numbers 0, 0, 1, 1. Rename them so that they match the reference.

### Part C · Gaps

| Day | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---|---|---|---|---|---|
| X | 2 | −2 | 1 | −1 | 4 | −4 |
| Y | 2 | missing | 1 | −1 | 4 | missing |

6. Calculate the correlation on the days with both values. Then fill the gaps with 0 and calculate it again.

### Failure case

In model 1, shuffle A by reversing it and B by swapping neighbours: 2, 1, 4, 3. Calculate the error and compare it with the result for the group. Name a row that could not exist in the real table, and write the rule that prevents this.

### Hand in

- the table of six errors and your answer to the colleague;
- the dot products, the aligned vector and the renamed days;
- both correlations;
- the failure case with your rule.
