# Lab solution

### Part 1

1. **Message 7 is missing**, so anything after message 6 is uncertain until it is sent again. We continue only because this is an exercise. Message 5 is crossed: do not use it. Message 6 is a late report: leave it out of the current price and record it for the earlier time. Message 11 cancels trade 4.
2. Message 1: mid **80.04**, microprice (80.00 × 600 + 80.08 × 200) ÷ 800 = **80.02**. Message 8: mid **80.06**, microprice (80.04 × 100 + 80.08 × 300) ÷ 400 = **80.07**.
3. Trade 2 is **+1**, trade 3 is **−1**, trade 9 is **+1** and trade 10 is **−1**.

### Part 2

4. By the minute:

| Minute | Open | High | Low | Close | Shares |
|---|---|---|---|---|---|
| 0 | 80.08 | 80.08 | 80.00 | 80.00 | 200 |
| 1 | none | none | none | none | 0 |
| 2 | none | none | none | none | 0 |
| 3 | 80.08 | 80.08 | 80.04 | 80.04 | 350 |

Minute 1 is empty: its only trades were cancelled or late.

5. Bar 1 holds trades 2 and 3, 200 shares. Bar 2 holds trade 9, 250 shares. Trade 10, 100 shares, is unfinished.
6. Shares: **550**. Money: 4,004 + 12,000 + 20,020 + 8,004 = **44,028**. Both sets of bars give the same totals.

### Part 3

7. Net **0**, larger side **2**, longest streak **1**.
8. Target and stop were both reached in the same minute, and the bar does not say which came first, so the result is **unclear**: plus 0.04 or minus 0.04 a share. The two feeds also disagree on the low (80.04 against 80.00), which is worth looking into first.
