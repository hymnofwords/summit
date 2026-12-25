# Lab · Orders that never gave an answer

Use paper, a spreadsheet or your own code.

### Part A · One curve

Six orders, in seconds: filled at 2, still open at 3 when the session ended, filled at 5, still open at 7, filled at 9, filled at 12.

1. For every time write how many orders were waiting just before it.
2. Calculate the Kaplan–Meier curve and mark where it stays level.

### Part B · Two groups

Group A: filled at 1, filled at 2, still open at 3. Group B: filled at 2, filled at 4, filled at 5.

3. At every fill time calculate the expected number of fills in A. Add up observed and expected.
4. The standard error of the difference is the square root of 0.61. Calculate z and say what it shows.

### Part C · Ten orders with two endings

| Time | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
|---|---|---|---|---|---|---|---|---|---|---|
| Ending | cancel | fill | cancel | fill | cancel | cancel | fill | cancel | fill | still open |

5. Go through the times and calculate the cumulative incidence of fills and of cancellations, and the share still open.
6. Now treat cancellations as censoring and calculate the filled share with Kaplan–Meier. Do the same the other way round. Add the two shares.

### Part D · Half the rate

An order fills at a constant rate of 0.3 per second. A longer queue has a hazard ratio of 0.5. Every order is cancelled at a rate of 0.1 per second.

7. What is the average wait of each order if nobody ever cancels?
8. With cancellations, what share of each kind is finally filled?

### Failure case

Delete the five cancelled orders in Part C and the one that was still open. What share of the remaining orders is filled? Say which question this number answers, and why it says nothing about the next order you send.

### Hand in

- the curve of Part A, z with one sentence, and the table of Part C;
- the sum from step 6 and why it is impossible;
- the answers to Part D and the failure case.
