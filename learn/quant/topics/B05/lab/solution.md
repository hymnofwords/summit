# Lab solution

**Steps 1 and 2.**

| Batch | Result | Rows in `fills` | P-1 open | P-2 open | P-3 open | P-4 open |
|---|---|---:|---:|---:|---:|---:|
| 1 | committed | 3 | 3 | 0 | 6 | 3 |
| 2 | rolled back | 3 | 3 | 0 | 6 | 3 |
| 2 corrected | committed | 5 | 2 | 0 | 2 | 3 |
| sent again | committed, nothing added | 5 | 2 | 0 | 2 | 3 |
| 3 | rolled back | 5 | 2 | 0 | 2 | 3 |

Batch 2 fails because order P-9 does not exist. F4 was fine by itself, but it belongs to the same transaction, so it goes too. In batch 3, F6 is fine, but F2 is already stored at 415 and now arrives at 416. The whole batch is refused.

**Step 3.** `INNER JOIN` shows P-1, P-2 and P-3. **P-4 is missing**, with 3 shares still open. It has no fills, so it has nothing to join to.

**Step 4.** For example: `batch 2 refused: fill F5 names order P-9, which does not exist` and `batch 3 refused: fill F2 is stored as 5 @ 415 and arrived as 5 @ 416`. A good message names the fill, the two versions and the fact that nothing was stored.

**Step 5.** F6 is stored, so the table holds 6 rows and P-4 looks finished. The second version of F2 is thrown away and the table still says 415. The difference of 1 on 5 shares may be a real correction from the broker or an error in the file. Either way nobody is told, and your cash will not match the broker's.

**Check your own work.** Filled + open must equal the order quantity on every line: for P-1 at the end, 3 + 2 + 1 filled and 2 open make 8.
