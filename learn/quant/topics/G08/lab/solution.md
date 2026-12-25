# Lab solution

### Part 1

1. Wanted: 0, +10, **0**, −10, +10, −10. The close of day 2 equals the close of day 1, so the rule holds nothing. The last order never fills inside the test.
2. Events:

| Day | Fill at the open | Cash | Shares | Wealth |
|---|---|---|---|---|
| 0 | none | 1,000.00 | 0 | 1,000 |
| 1 | none | 1,000.00 | 0 | 1,000 |
| 2 | buy 10 at 53 | 469.00 | +10 | 989 |
| 3 | sell 10 at 52 | 988.00 | 0 | 988 |
| 4 | sell 10 at 48 | 1,467.00 | −10 | 957 |
| 5 | buy 20 at 52 | 425.00 | +10 | 925 |

3. Columns give the same wealth. Day 5, for example: overnight −10 × (52 − 51) = −10, day 10 × (50 − 52) = −20, fee 2, total −32. And 957 − 32 = 925.
4. Always own 10 ends at **989**.

### Part 2

5. It ends at **965** instead of 925. The rule needs the closing price to decide, and by then that price has gone.
6. **Day 1.** The early version already owns 10 shares on day 1, before the rise that caused the order was complete.
7. **None** that filled. Only the final wanted position changes, and it would fill on day 6. If an earlier order moved, the rule would be reading the future.

### Part 3

8. One share costs 31.10.

| Policy | Shares | Cash | Wealth at 33 |
|---|---|---|---|
| Refuse | 0 | 200.00 | 200.00 |
| Cap | 6 | 13.40 | 211.40 |
| Borrow | 10 | −111.00 | 219.00 |

Borrowing looks best only because the price rose and no interest was charged.

9. You own the half that did not sell, still at market price. The next order starts from that number, not from zero.

### One market, eight topics

1. Booking F3 twice leaves `76 − 40 − 40 − 36 =` **−40 KITE** (an accidental short position) instead of **0**. At Day 10's close of 57.00, that phantom short drags wealth down to **8,644.30** instead of **8,827.30**.
2. The signal uses Day 3's closing prices, which are not known until Day 3 has ended. Filling at Day 3's close would trade on the future.
