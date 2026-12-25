# Lab · One split, two rounds, twenty probabilities

Four short exercises with made-up numbers. A spreadsheet is enough.

### Part A · Split and prune

| x | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---|---|---|---|---|---|
| y, training | 4 | 2 | 3 | −5 | −3 | −7 |
| y, later rows | 2 | 5 | 1 | −4 | −8 | −3 |

1. For each of the five possible splits, calculate the sum of squared errors on the training rows. Which split wins?
2. Compare three trees on the later rows: no split, the best single split, and one leaf per row.

### Part B · Boosting

3. Start from the training average. Use the split you found, a learning rate of 0.5 and two rounds. Write the forecasts and the training error after each round.

### Part C · Overlapping labels

The label of row i is the return over days i + 1 to i + 10.

4. Row 50 is out-of-bag. Rows 47, 49 and 55 are in the tree. How many label days does each share with row 50?
5. The test period starts with row 200. Which is the last training row that shares no day with it?

### Part D · Probabilities

A model gave 80% to ten trades, of which 6 won, and 40% to ten others, of which 4 won.

6. Calculate the Brier score and the log-loss (natural logarithm) of the model over all 20 trades. Do the same for a constant forecast of 50%.
7. Replace 80% by the share that won in that group and calculate both scores again. What was wrong with the model, and what was right?

### Failure case

A new model gives a losing trade a probability of 100%. Calculate its Brier score and its log-loss for that one trade. Explain what a program that averages the log-loss will report, and what you would do about it.

### Hand in

- the five split sums and the comparison of three trees;
- the boosting table;
- shared days and the last training row;
- the scores, with your judgement of the model;
- your answer to the failure case, and one sentence on why step 7 has to be repeated on new trades.
