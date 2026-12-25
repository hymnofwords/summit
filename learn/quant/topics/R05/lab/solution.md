# Lab solution

### Part A

1. A + B and 2 × A both give 2, 4, 6, 8. The errors are 0.
2. Mean squared error after shuffling:

| | only A | only B | both, same order |
|---|---|---|---|
| Model 1 | 5 | 5 | **20** |
| Model 2 | 20 | 0 | **20** |

In model 1, reversing A gives 4 + 1, 3 + 2, 2 + 3, 1 + 4, so the forecast is always 5. The errors are −3, −1, 1, 3 and the average square is 20 ÷ 4 = 5.

3. The scores of A differ because the weight was shared differently. The two models rely equally on the pair (20 each) and make identical forecasts. The columns cannot be told apart, so the data cannot say which one "really" matters.

### Part B

4. (−0.6) × 0.8 + (−0.8) × 0.6 = **−0.96**: change the signs to (0.6, 0.8), which is close to the reference. 0.6 × 0.8 + (−0.8) × 0.6 = **0**: a right angle. This run found a different direction, and no change of sign repairs that.
5. New group 0 (2.4%) matches old group 1, and new group 1 (0.6%) matches old group 0. The days become **1, 1, 0, 0**.

### Part C

6. On the four days with both values the correlation is **1**. After filling with 0 it is **0.849**. Two invented zeros broke a perfect relationship, because they fell on days when X moved.

### Failure case

The forecasts are 4 + 2, 3 + 1, 2 + 4, 1 + 3 = 6, 4, 6, 4. The errors against 2, 4, 6, 8 are −4, 0, 0, 4, and the mean squared error is **8**, far below the 20 for the group. A row such as A = 4, B = 2 cannot exist, since the columns are identical. Rule: draw **one** order and apply it to every column of the group.

### How to check yourself

- With a common order, both models must give the same group result, because their forecasts are the same.
- The aligned vector must have a positive dot product with the reference.
- The recorded output repeats the experiment with 400 random rows and near twins. There, the two single scores add up to much less than the group score.
