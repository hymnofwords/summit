# Lab · Split fifty rows without leaking

You have 50 daily rows, numbered 0 to 49. Row t predicts an outcome covering days **t to t + 4**, both included. Rows **20 to 29** are the test. The embargo is **2 days**.

### Part 1: the split

1. Write the first and last day the test outcomes use.
2. List the purged rows, the embargoed rows and the rows left for training. The four groups must add to 50.
3. Prove it: write the days used by your training rows nearest the test, on each side, and show that none is a test day.
4. Now row 12 holds for ten days, so its outcome covers days 12 to 22. What changes?
5. **Break it on purpose.** Pretend the test ends at its last start day, 29, with the same embargo. Which rows now leak?
6. You are trading live on the morning of day 20. Which of the 50 rows could you train on? Why is that fewer than in step 2?

### Part 2: paths

7. Cut the history into 5 blocks and test 2 at a time. How many splits, and how many full paths? Do the same with 8 blocks.

### Part 3: a small slip

A strategy makes 200 independent bets a year. A win pays 1 and a loss costs 1.2. It won 60% of 400 bets so far. The target is a yearly Sharpe ratio of 1.0.

8. Work out the yearly Sharpe ratio at a 60% hit rate.
9. Find the hit rate that gives exactly 1.0. Trial and error in a spreadsheet is fine.
10. How likely is it that the true hit rate is below that? Use a bell curve and say what the answer does **not** tell you.

**Hand in:** the four groups, your proof from step 3, the leak from step 5, and one sentence each for steps 6 and 10.
