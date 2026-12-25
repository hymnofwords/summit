# Lab · Run the order desk by hand

You start with **2,000** in cash and no shares. Keep a table with these columns: cash, reserved, free, shares. Fill in one row for each event.

| No. | Event |
|---|---|
| 1 | You send P: buy 12 at 60 |
| 2 | You send Q: buy 20 at 55 |
| 3 | You want R: buy 5 at 40 |
| 4 | P is accepted. Q gets no answer |
| 5 | Fill x1: P, 5 shares at 59 |
| 6 | You ask to cancel P |
| 7 | You try R again |
| 8 | Fill x1 again: P, 5 shares at 59 |
| 9 | Fill x2: P, 3 shares at 60 |
| 10 | The exchange confirms: 4 of P cancelled |
| 11 | You try R again |
| 12 | Fill x2 again, but now it says **4** shares at 60 |
| 13 | You ask about Q. The exchange says it was rejected |

### Questions

1. At which event does R first get through? Say why not earlier.
2. After event 10, give filled, cancelled and working for P. Do they add up?
3. What do you do at event 12? What would happen to cash if you booked it?
4. After event 4, a colleague wants to treat Q as rejected and use its cash. What could go wrong?
5. **A different order.** S is for 9 shares at 30. Three fill, you send a cancel, and you hear "4 cancelled". How many shares are unexplained, and how much stays reserved?
6. Your program crashes at event 9, after changing the cash and before saving x2. What happens when x2 arrives again? What should have been done?

**Hand in:** the full table, the event where you stopped, and one sentence for each question.
