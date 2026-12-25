# Lab · Clean, order and average a batch of fills

These eight rows arrive from a broker feed, in this order. Every fee is 10. Prices are whole ticks.

| Row | Fill ID | Time | Sequence | Side | Quantity | Price |
|---:|---|---|---:|---|---:|---:|
| 1 | K7 | 10:00:02 | 5 | BUY | 2 | 812 |
| 2 | K4 | 10:00:01 | 3 | BUY | 1 | 805 |
| 3 | K5 | 10:00:01 | 4 | BUY | 1 | 805 |
| 4 | K4 | 10:00:01 | 3 | BUY | 1 | 805 |
| 5 | K9 | 10:00:03 | 7 | SELL | 2 | 830 |
| 6 | K8 | 10:00:02 | 6 | SELL | 1 | 815 |
| 7 | K2 | 10:00:00 | 1 | BUY | 3 | 801 |
| 8 | K9 | 10:00:03 | 7 | SELL | 3 | 830 |

Use paper, a spreadsheet or your own Python code.

1. Take rows 1 to 7 only. Remove safe duplicates by fill ID. Say which row goes and why.
2. Now look at row 8. Is it a safe duplicate? Write the message your program should give.
3. Sort the cleaned rows from step 1 by time, then sequence, then fill ID.
4. Compute the 3-fill rolling sum of the sorted prices twice: once by adding three prices each time, and once by adding the new price and subtracting the old one. The two lists must match. Then divide by 3.
5. Add up the signed quantities to get the final position.
6. **Break it on purpose.** Deduplicate rows 1 to 7 by side, quantity and price instead of by fill ID. Repeat steps 3 to 5. Which results change, and would a reader of the final report notice?

**Hand in:** the cleaned and sorted list of IDs, your message for row 8, both ways of getting the rolling sums, the position, and your comparison from step 6.
