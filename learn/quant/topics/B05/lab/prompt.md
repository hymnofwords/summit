# Lab · Import fills without losing or repeating any

Four orders are already stored:

| Order | Side | Quantity |
|---|---|---:|
| P-1 | BUY | 8 |
| P-2 | SELL | 5 |
| P-3 | BUY | 6 |
| P-4 | BUY | 3 |

The `fills` table is empty. These batches arrive one after another. Every fee is 5.

| Batch | Fills in the batch (ID, order, quantity, price) |
|---|---|
| 1 | F1 P-1 3 @ 410 · F2 P-2 5 @ 415 · F3 P-1 2 @ 411 |
| 2 | F4 P-3 4 @ 409 · F5 P-9 1 @ 409 |
| 2 corrected | F4 P-3 4 @ 409 · F5 P-1 1 @ 409 |
| 2 corrected, sent again | the same two fills |
| 3 | F6 P-4 3 @ 408 · F2 P-2 5 @ 416 |

Rules: each batch is one transaction. A fill must belong to an existing order. A fill ID that is already stored is skipped when every value is the same, and stops the batch when any value differs.

Work on paper, in a spreadsheet, or in your own SQLite database.

1. After each batch, write whether it was committed or rolled back, and how many rows `fills` holds.
2. After each batch, write the open quantity of all four orders.
3. After the last batch, list the orders that a report with `INNER JOIN` would show. Which open order is missing?
4. Write the error message you would want to see for each batch that was rolled back.
5. **Break it on purpose.** Load batch 3 with `INSERT OR IGNORE` and no comparison of values. What is stored now, and what does nobody hear about?

**Hand in:** a table with one line per batch, the `INNER JOIN` list, two error messages, and your answer to step 5.
