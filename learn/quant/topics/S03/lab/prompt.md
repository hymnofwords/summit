# Lab · The same log, twice

You start the day with **8,000.00** in cash and no shares. Five events are in the log.

| Place | Fill | |
|---|---|---|
| 0 | F1 | buy 10 at 50.00, fee 1.00 |
| 1 | F2 | buy 5 at 52.00, fee 1.00 |
| 2 | F2 | buy 5 at 52.00, fee 1.00 (the broker sent it twice) |
| 3 | F3 | sell 8 at 51.50, fee 1.00 |
| 4 | F4 | sell 4 at 49.00, fee 1.00 |

### Part 1: at night

1. Work out cash and shares after each event. Book every fill once.

### Part 2: during the day, with a crash

The live program crashes while it handles the event at place 3. Work out cash and shares at the end of the day in each case.

2. The books were saved, the place was not. The program remembers fill IDs.
3. The same crash, but the program does **not** remember IDs. Look closely at the number of shares. Why is this result dangerous?
4. The place was saved and the books were not. The program remembers IDs. Do the IDs help?
5. For F3 the program also sent an order H3 to the broker before the crash. Write down what must be done about H3 after the restart, and why the log alone cannot decide it.

### Part 3: a bar

Trades arrive in this order. You build the bar from 10:00:00 to 10:01:00.

| Happened | Arrived | Shares |
|---|---|---|
| 10:00:12 | 10:00:12 | 30 |
| 10:00:58 | 10:00:58 | 20 |
| 10:01:02 | 10:01:02 | 70 |
| 10:00:57 | 10:01:03 | 50 |
| 10:01:06 | 10:01:06 | 10 |
| 10:00:59 | 10:01:09 | 40 |

6. How many shares does the bar hold if you sort by arrival? How many if the watermark is the newest event time minus 5 seconds? How many are complete?
7. What is the shortest wait, in whole seconds, that catches every trade? What does it cost?

### Part 4: a correction

8. The next morning the broker corrects F1: the price was 50.20. Write the entries. By how much does the cash change?

**Hand in:** cash and shares for steps 1 to 4, your plan for H3, and the three numbers for the bar.
