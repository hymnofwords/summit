# Lab · Who was really in the index?

The master table holds six stocks. Intervals include the first day and leave out the last one.

| Stock | In the index from | to | Return on 10 Feb 2026 | Return on 10 Mar 2026 |
|---|---|---|---:|---:|
| ALDR | 2024-01-02 | open | +3% | +1% |
| BRIX | 2024-01-02 | open | −1% | no fresh price |
| CORA | 2024-01-02 | 2026-03-02 | −62% | none, delisted 2026-03-02 |
| DELF | 2026-03-02 | open | +5% | +4% |
| ELMO | 2024-01-02 | open | +2% | +2%, but the price failed a check |
| FENN | 2024-01-02 | 2025-12-01 | +1% | 0% |

ALDR's earnings per share were first published as 1.10 on 2025-11-04. On 2026-02-24 they were restated to 0.70.

Give each stock exactly one label per session. Test the labels in this order and stop at the first that fits: `QUARANTINED`, `DELISTED`, `NOT_IN_INDEX`, `STALE_DATA`, `ELIGIBLE`.

Use paper, a spreadsheet, or your own code.

1. Label all six stocks for 10 February and for 10 March. Check that the labels add up to six in each session.
2. Calculate the equal-weight mean return of the eligible stocks in each session.
3. Which ALDR earnings figure may a decision on 10 February use? Which one may a decision on 10 March use? A rule buys when earnings are above 1.00. What does it do on 10 February with each figure?
4. CORA closed at 3.80 on 10 February. In the end its holders received 0.95 per share. What return must be booked for somebody who bought at 3.80?
5. **Break it on purpose.** Take the index members of 10 March (whether or not their price can be used) and calculate the mean return of those stocks on 10 February. How far is it from your answer in step 2? Name each stock that is wrongly missing and each one that is wrongly there.

**Hand in:** two tables of labels, the means, your answers on the earnings, the return on CORA, and the comparison from step 5.

### One market, eight topics

This topic shares one ten-session market (2 to 13 March 2026) with seven other topics. Key rules and rows here (start cash **10,000**, budget **4,000** per stock, half-spread **0.05**, fee **1** per fill):

- **Decision rule:** After close of day `d` (`d ≥ 3`), compute the **2-day total return** from close `d − 2` to close `d` (including dividends/splits). If positive and flat, order `floor(4,000 ÷ close_d)` shares at Day `d + 1`'s open; if `≤ 0` and holding, sell all shares at Day `d + 1`'s open.
- **Day 1 closes:** KITE **100.00**, LARK **40.00**.
- **Day 3 close:** KITE is published as **104.00** (2-day return `+4%`, so buy 38 KITE at Day 4 open); before the open of Day 5 it is corrected to **99.00**.
- **Day 4 fills:** buy **38 KITE** at 101.05 (fee 1) and **60 LARK** at 42.55 (fee 1).
- **Day 5:** KITE goes ex-dividend (**1** per share, paid Day 8). **Day 6:** KITE splits **2 for 1** (38 → 76 shares).
- **Day 7:** no price row for KITE, and **LARK is delisted** with a payout of **20** per share (paid Day 9).
- **Day 9:** all **76 KITE** sell at 52.45 (two fills: **F3** of 40 and **F4** of 36, fee 1 each). **Final mark (Day 9/10 close):** KITE **57.00**.

1. Compute the true final profit or loss (start cash 10,000), and the profit you would wrongly report if LARK were dropped because it no longer exists.
2. What changes if Day 3 uses the corrected close of 99 before Day 5?
3. If duplicate fill F3 (sell 40 KITE at 52.45, fee 1) is booked twice, compute the extra cash received (`+2,097.00`), the phantom short mark at **57.00** (`−40 × 57 = −2,280.00`), and the wrong ending wealth (`8,644.30`).
