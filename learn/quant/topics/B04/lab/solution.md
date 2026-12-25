# Lab solution

**Step 1.** `exec_id` → `fill_id`, `timestamp` → `ts`, `company` → `issuer`, `trade_px` → `price_ticks`. `side` and `qty` keep their names. The byte-order mark must be removed first, or the first column would not be recognised as `exec_id`.

**Step 2.**

| Row | Decision | Why |
|---|---|---|
| G1 | valid | the comma is inside quotes, so it belongs to the company name |
| G2 | valid | |
| G3 | `BAD_TIMESTAMP` | November has 30 days. The shape of the text is right, the date is not real |
| G4 | `INVALID_QTY` | quantity 0 |
| G5 | `INVALID_SIDE` | `Buy` is not exactly `BUY` |
| G6 | valid | |
| G7 | `MISSING_PRICE` | the last field is empty |

**Step 3.** 3 valid + 4 rejected = 7 data rows. Net quantity: 3 − 2 + 4 = **+5**.

**Step 4.** Publish neither. Keep the last complete version.

- **A:** 4 + 4 + 1 = 9 rows arrived and 10 were promised. The total count stops it.
- **B:** 4 + 4 + 2 = 10, so the count agrees. But b7 appears twice and b8 is missing: only 9 different IDs. The check for repeated IDs stops it.

**Step 5.** In G1 the comma inside the quotes makes an extra piece, so the side becomes ` Lane & Co."` and the row fails. G4 fails for the same reason. G3, G5 and G7 fail as before. Only **G2 and G6** are left, and the net quantity is −2 + 4 = **+2** instead of +5. Five rows are gone and there is no message, because the program skips errors quietly.

**Check your own work.** If you have 4 valid rows, look again at G3 and G5. If your counts do not add up to 7, find the missing row before you do anything else.
