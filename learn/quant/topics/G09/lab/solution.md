# Lab solution

### Part 1

1. Q has two different dividends. R has two different IDs, so the two rows may be about different companies. S has one day too many in B. T is only in A.
2. Release 1:

| Stock | Decision | Reason |
|---|---|---|
| P | release | both agree |
| Q | hold back | dividend not settled |
| R | hold back | the company is not certain |
| S | release, from A | A matches the calendar |
| T | release, marked "one source" | nothing contradicts it, and nothing confirms it |

For T, find out why B does not have it. If B only covers large companies, that is harmless. If T stopped trading, its last days need a check. Holding T back is also defensible. Hiding that it has one source is not.

3. **Test 1**, **report 1** and **report 3**. Report 1 never mentions Q, but it rests on test 1. Report 3 uses R. Test 2 and report 2 are fine.

### Part 2

4. 1,998 − 3 = 1,995 different numbers, so **5** are missing.
5. **39%** with 50 checks and **95%** with 300.

### Part 3

6. Release 2 adds Q with 0.95 and names the notice as the source. Test 1 used A's 0.80, so it must be **run again**, and then report 1. R is still held back, so report 3 stays out of date.
7. For example: "No company paid 0.875, so every result that uses it would be wrong for certain. We will run tonight without Q, say so in the report, and add it as soon as we have the notice."

### Part 4 · Project P3: Reference replay ledger (`992`)

| Event | Decision or event | Cash | Units | Equity at stated mark |
|---:|---|---:|---:|---:|
| 0 | Start | 1,000 | 0 | 1,000 |
| 1 | Close 99, request Buy 4 for next open | 1,000 | 0 | 1,000 |
| 2 | Buy 4 at 100 and pay 1 | 599 | 4 | 999 |
| 3 | Close 102, hold | 599 | 4 | 1,007 |
| 4 | Split 2:1, reference mark 51 | 599 | 8 | 1,007 |
| 5 | Receive 0.25 each (+2). Close 50, request Exit | 601 | 8 | 1,001 |
| 6 | Sell 8 at 49 and pay 1 | **992** | **0** | **992** |

8. **Economic reconciliation:** Capital P&L `8 × 49 − 4 × 100 = 392 − 400 =` **−8**. Dividend `+8 × 0.25 =` **+2**. Fees `−1 − 1 =` **−2**. Total change: `−8 + 2 − 2 =` **−8**, so `1,000 − 8 =` **992**.
9. **Future-price invariance (`49 → 35` at Event 6):** Events `0..5` remain completely unchanged (same orders, same cash `601`, same `8` units, same equity `1,001`). Only Event 6 changes: cash and equity become `601 + 8 × 35 − 1 =` **880**. A leaking engine that peeked at Event 6's open would change its Event 5 decision (for instance, holding or hedging before the drop).

Step 10 (the partial-fill tape) is left open for your own check.
