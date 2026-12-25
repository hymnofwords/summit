# Lab · Clean a small batch of fills

You have 500.00 cash, no shares, and the last known price is 25.00. A file gives you six rows, in time order:

| Row | Side | Quantity | Price | Fee |
|---:|---|---:|---:|---:|
| 1 | BUY | 4 | 25.00 | 1.50 |
| 2 | SELL | 1 | 27.00 | 1.50 |
| 3 | buy | 2 | 26.00 | 1.50 |
| 4 | BUY | 2 | (blank) | 1.50 |
| 5 | BUY | 1 | 24.00 | 0.00 |
| 6 | SELL | 2 | 24.00 | 1.50 |

Rules: the side must be exactly `BUY` or `SELL`. Quantity and price must be present and above zero. A fee of zero is allowed. A rejected row changes nothing. After each accepted row, mark all shares at that row's price.

Work by hand, in a spreadsheet, or in your own Python function.

1. Mark each row accepted or rejected. Give the reason for every rejection.
2. For each accepted row, write cash, shares, mark and wealth.
3. Check every accepted row a second way: change in wealth = shares held **before** the row × (new price − old mark) − fee.
4. Work out the simple return of each accepted row and of the whole batch.
5. **Break it on purpose.** Someone writes the side test as `if side == "BUY": ... else: ...`, so everything that is not `BUY` is sold. Apply that rule to row 3 only, straight after row 2. What are cash, shares and wealth now? Which of the three would make you suspicious?

**Hand in:** the list of rejected rows with reasons, your table, the two kinds of return, and two or three sentences on step 5.
