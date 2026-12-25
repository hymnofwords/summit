# Lab · Pick a winner from nothing

You can do parts 1 and 3 by hand. For part 2, use a spreadsheet or a short program.

### Part 1: the race

These are yearly Sharpe ratios of 12 rules.

| Rule | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Year 1 | −1.82 | 1.91 | 1.40 | 1.49 | −1.77 | −0.68 | 2.14 | 1.72 | 3.00 | −0.77 | −0.97 | 0.11 |
| Year 2 | −0.22 | −1.18 | −1.17 | −0.40 | 0.99 | −1.19 | −0.48 | −0.95 | −0.30 | 0.61 | 0.99 | −2.27 |

1. Pick the best rule of year 1. What did it do in year 2?
2. Take the five best rules of year 1. What is their average in each year?
3. Start a log. What must it contain, so that someone else can judge the winner?

### Part 2: the best of nothing

4. Make 12 columns of 252 random daily returns with an average of zero. Work out each column's yearly Sharpe ratio and write down the highest.
5. Repeat at least 30 times. What is the average winner? How often is the winner above 2?
6. For each winner, make 252 new random days. What is the average now?
7. **Repeat with choosing inside.** For each run, choose the winner on the first 126 days and score it on the next 126. Compare the two scores.

### Part 3: be careful

8. A friend's rule scores well at every length from 18 to 24 days. They say this proves it is real. Reply.
9. Replace your 12 columns with 12 copies of one column. What is the best of them now? What does this say about counting tries?

**Hand in:** your log, the average winner from step 5, the average from step 6, and your reply to step 8.
