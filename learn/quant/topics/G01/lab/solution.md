# Lab solution

**Step 1.**

| Lookup | Instrument |
|---|---|
| KLP, NORD, 2025-02-28 | I-07 |
| KLP, NORD, 2025-03-01 | none: the old interval has ended and the new one has not begun |
| KLPX, NORD, 2025-03-01 | I-07 |
| KLP, NORD, 2025-06-02 | I-22 |
| KLP, SUDR, 2025-06-02 | I-07 |

KLP to KLPX on 2025-03-01 is a rename: same instrument, new label. KLP for I-22 is a reuse: same label, new instrument. On 2025-06-02 the ticker KLP means one company on NORD and another on SUDR, so a lookup needs the exchange as well as the date.

**Step 2.** Shares: 300 × (40.90 − 41.20) × 1 = **−90 EUR**. Futures: −2 × (1,198.25 − 1,204.50) × 50 = **+625 EUR**. Exposure at the last price: 300 × 40.90 = **12,270 EUR** long and 2 × 1,198.25 × 50 = **119,825 EUR** short.

**Step 3.**

| Exchange | Revision | Close | Known from | Known to |
|---|---:|---:|---|---|
| NORD | 1 | 40.90 | 2026-03-10 17:05 | 2026-03-12 09:30 |
| NORD | 2 | 40.60 | 2026-03-12 09:30 | open |
| SUDR | 1 | 41.05 | 2026-03-10 21:10 | open |

**Step 4.** Nothing yet, nothing yet, **40.90**, **40.60**, **41.05**. At exactly 09:30 on 12 March, revision 2 applies, because the first moment counts and the last one does not.

**Step 5.** With the table from step 3 the rule sees 40.90, which is not below 40.75, so it does **not** buy. With the overwritten table it sees 40.60 and **buys**, using a number that arrived a day later. The backtest contains a trade that could not have happened.

Joined by ticker, the return is 9.50 / 38.00 − 1 = **−75%**. Nobody lost that money. The two prices belong to two companies.

**Check your own work.** Table C had three rows and your revision table must have three rows too. If you have two, you overwrote one.
