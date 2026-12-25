# Lab · Size, limit, repeat, release

Four short parts. A spreadsheet has everything you need, including the normal distribution.

### Part A · From chance to size

A model gives these chances on six days: 0.60, 0.62, 0.58, 0.61, 0.80, 0.60.

1. Calculate the size m for each day with the formula of lesson 1.
2. Round each size to the nearest step of 0.25.
3. Add up the changes from day to day for both versions. How much trading does rounding save, and what do you give up?

### Part B · Limits

The model wants A 0.60, B 0.50, C −0.40, D 0.30. No name may be larger than 0.25 in size, and the gross exposure may not exceed 0.90.

4. First cap each name, then scale all weights if the gross is still too high.
5. Do it in the other order: scale first, then cap.
6. Compare gross and net exposure. Which order would you choose?

### Part C · The same answer twice

Four folds have the scores 10, 20, 30, 40. Each worker multiplies its score by (1 + a random number). All workers share one list of random numbers: 0.1, 0.2, 0.3, 0.4. The next worker to finish takes the next number.

7. Calculate the total when the folds finish in the order 1, 2, 3, 4, and when they finish in the order 4, 3, 2, 1.
8. Change the rule so that both orders give the same total.

### Part D · Release

The champion has a Brier score of 0.242, a Sharpe ratio after costs of 0.95 and answers in 2.0 milliseconds. The limit is 10 milliseconds. All figures come from 60 shadow days.

| Challenger | Brier | Sharpe after costs | Milliseconds |
|---|---|---|---|
| X | 0.236 | 0.80 | 1.8 |
| Y | 0.235 | 1.15 | 40 |
| Z | 0.237 | 1.12 | 3.5 |

9. Decide for each challenger and name the gate that decided.
10. Look at the winner again. What does 60 days allow you to say?

### Failure case

A trade has a 60% chance to win. A win pays 1, a loss costs 1.8. Calculate the size from the formula, then the average result. What has the formula left out, and where in the process would you add the missing check?

### Hand in

- sizes, rounded sizes and both trading totals;
- both sets of weights with gross and net;
- the two totals of Part C and your new rule;
- your release decisions, with one sentence about certainty, and the failure case.
