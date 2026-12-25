# Lab · Twenty days and one bad one

A paper strategy ran for 20 days. Its input had the average 4.0 in training, with a spread of 1.0 for single values. "Input" below is the average of 100 values from that day.

| Day | Rows of 500 | Input | Days since training | Clock wrong by | Result in bp |
|---|---|---|---|---|---|
| 1 | 498 | 4.05 | 1 | 0.1 s | 8 |
| 2 | 500 | 3.92 | 2 | 0.2 s | −5 |
| 3 | 497 | 4.21 | 3 | 0.1 s | 14 |
| 4 | 499 | 4.02 | 4 | 0.1 s | 3 |
| 5 | 500 | 3.88 | 5 | 0.3 s | 9 |
| 6 | 360 | 4.06 | 1 | 0.2 s | 0 |
| 7 | 498 | 3.97 | 2 | 0.1 s | 12 |
| 8 | 500 | 4.11 | 3 | 0.2 s | −4 |
| 9 | 496 | 3.95 | 4 | 0.1 s | 10 |
| 10 | 499 | 4.08 | 5 | 0.1 s | 6 |
| 11 | 500 | 4.52 | 6 | 0.2 s | 2 |
| 12 | 498 | 4.47 | 7 | 0.1 s | −9 |
| 13 | 497 | 4.61 | 8 | 0.2 s | 5 |
| 14 | 500 | 4.44 | 9 | 0.1 s | −3 |
| 15 | 499 | 4.55 | 10 | 0.3 s | 6 |
| 16 | 498 | 4.49 | 11 | 0.2 s | 4 |
| 17 | 500 | 4.58 | 12 | 20.0 s | −19 |
| 18 | 499 | 4.51 | 13 | 0.1 s | 0 |
| 19 | 500 | 4.46 | 14 | 0.2 s | 3 |
| 20 | 498 | 4.54 | 15 | 0.1 s | 2 |

The rules were fixed before the month: more than 5% of the rows missing; input more than 3 steps away from 4.0; more than 10 days since training; clock wrong by more than 1 second.

### Part 1: what went wrong, and when?

1. Mark every day that breaks a rule, and say which. Give each of the four problems a likely name: an outage, a changed market, an old model, a wrong clock.
2. When could you have known that the market had changed from the inputs? Could you have known it from the results?

### Part 2: the gap

3. On the same 20 days the backtest earned 10.0 bp a day. It assumed costs of 4.0, and in fact they were 5.5. The delay cost 2.0, and missed trades 3.0. How much is not explained?

### Part 3: rebuild day 17

What you have:

- You owned 300 X from the day before. X fell from 40.00 to 37.00.
- Our log shows one fill: F31, buy 200 X at 41.50, fee 20.
- The broker reports a loss of 1,900 for the day and 520 X at the end. The broker's list also has F30: buy 20 X at 41.00, no fee.
- The program for that day was release 5. Release 4 is the last good one.
- The order for F31 was sent at 11:19:58 on our clock. The price it used was stamped 11:20:03. Our clock was 20 seconds **behind**.
- Release 5 sends an order if the age of the price is at most 2 seconds. Release 4 also refuses an age below −0.5 seconds.
- The price file does not fit the fingerprint in the record of the release. A backup copy does.

4. Which price file do you use, and what do you do with the other one?
5. Explain the loss of 1,900 line by line. What did our log miss?
6. How old did the price seem to be, and how old was it?
7. Play the day again with release 4. The order for F30 was fine and stays. What would the day have cost?
8. Write the list of what is still unknown. For each line: how to find out, what it can cost, who.
9. **Break it.** Somebody says: "We are back on release 4, so old prices are refused." The clock is still 20 seconds behind. Find an age at which an old price passes the check of release 4.
10. Write the checks you need before the strategy may trade again.

### Part 4: the end of the contract

11. The price supplier's contract ends. List every place where the data may be. What would you like to keep, and what can you no longer do afterwards?

**Hand in:** the list from step 1, the table from step 5, the unknowns from step 8 and the checks from step 10.
