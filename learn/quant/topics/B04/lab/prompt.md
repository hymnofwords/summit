# Lab · Account for every row of a vendor file

A vendor sends this file. It also starts with an invisible byte-order mark, which you can ignore after noting it.

```text
exec_id,timestamp,company,side,qty,trade_px
G1,2026-11-03T14:30:00Z,"Harbor, Lane & Co.",BUY,3,1205
G2,2026-11-03T14:30:05Z,Northfield,SELL,2,1210
G3,2026-11-31T14:30:09Z,Northfield,BUY,1,1208
G4,2026-11-03T14:30:12Z,"Harbor, Lane & Co.",BUY,0,1207
G5,2026-11-03T14:31:00Z,Quill & Sons,Buy,2,1206
G6,2026-11-03T14:32:00Z,Quill & Sons,BUY,4,1199
G7,2026-11-03T14:33:20Z,Northfield,SELL,1,
```

Your own column names are `fill_id`, `ts`, `issuer`, `side`, `qty` and `price_ticks`. Rules: a real UTC date and time, side exactly `BUY` or `SELL`, quantity a whole number above zero, price present and above zero. Use these reject codes: `BAD_TIMESTAMP`, `INVALID_SIDE`, `INVALID_QTY`, `MISSING_PRICE`.

Work by hand, in a spreadsheet, or with your own Python code.

1. Match each vendor column to your own column name.
2. Decide on every row: valid, or rejected with one code.
3. Show that valid + rejected equals the number of data rows. Give the net quantity (buys minus sells) of the valid rows.
4. Two downloads each promise 10 rows in total. Every reply has status 200.
   - Download A returns pages with 4, 4 and 1 rows.
   - Download B returns the IDs b1 to b4, then b5, b6, b7, b7, then b9, b10.

   For each download, say whether you would publish it and which check decides.
5. **Break it on purpose.** Read the file with `line.split(",")`, take the pieces by position, and skip any row that causes an error without telling anyone. Which rows are left, and what is the net quantity now?

**Hand in:** the column map, one decision per row, the row count check, your decision on A and B, and the comparison from step 5.
