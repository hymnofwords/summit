# Lab · Which signal did you know?

All times are UTC on 10 March 2026. Message numbers give the true order.

| Message | Stock | Describes | Published | Signal |
|---|---|---|---|---|
| 1 | A | 10:00 | 10:02 | 5 |
| 2 | B | 10:00 | 10:03 | 8 |
| 3 | A | 10:10 | 10:12 | 6 |
| 4 | B | 10:10 | 10:13 | 9 |
| 5 | A | 10:00 | 10:14 | 4 |
| 6 | A | 10:20 | 10:22 | 7 |
| 7 | A | 10:20 | 10:22 | 3 |

You decide on **A** at 10:05, 10:12, 10:15, 10:21 and 10:23, and on **B** at 10:24.

The rules: same stock, published **strictly before** the decision, at most **10 minutes** old (exactly 10 is allowed). Use the newest period, then its latest version.

### Part 1: match

1. For each decision, give the signal and its age, or "nothing".
2. Change one rule: use whatever was published last. Which decisions change, and why?
3. Drop the "same stock" rule. What does A get at 10:05?
4. Add message 8 for A, published 10:30, signal 99. Which of your answers change?

### Part 2: clocks and bars

5. Two trades happen in New York on 1 November 2026, at 05:40 UTC and 06:10 UTC. What does the New York clock show for each? What gap would you get from those clock readings?
6. Trades at 10:00:05, 10:02:30, 10:04:59 and 10:05:00 have prices 50, 53, 51 and 58. Build 5-minute bars that include their start. Give each bar's close and the time you should stamp on it.
7. A signal is published on Thursday 2 April at 19:59 UTC. Friday is a holiday. You decide on Monday at 13:31 with a limit of one hour. What do you get?

### Part 3: windows

8. Closes for days 1 to 6 are 30, 33, 36, 30, 39 and 42. What 3-day average is known before day 6 opens? What does the row for day 6 show if you forget to shift?

**Hand in:** the table from step 1, the two changes from step 2 with one sentence each, and a check that would catch a peek into the future.
