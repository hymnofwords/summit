# Lab solution

**Step 1.**

| Stock | 10 February | 10 March |
|---|---|---|
| ALDR | `ELIGIBLE` | `ELIGIBLE` |
| BRIX | `ELIGIBLE` | `STALE_DATA` |
| CORA | `ELIGIBLE` | `DELISTED` |
| DELF | `NOT_IN_INDEX` | `ELIGIBLE` |
| ELMO | `ELIGIBLE` | `QUARANTINED` |
| FENN | `NOT_IN_INDEX` | `NOT_IN_INDEX` |

10 February: 4 eligible + 2 excluded = 6. 10 March: 2 eligible + 4 excluded = 6. FENN still has prices, but it left the index in December.

**Step 2.** 10 February: (3 − 1 − 62 + 2) / 4 = **−14.50%**. 10 March: (1 + 4) / 2 = **+2.50%**.

**Step 3.** On 10 February only 1.10 was known. On 10 March the figure is 0.70. With 1.10 the rule **buys** on 10 February. With 0.70, which was published two weeks later, it would **not** buy. A backtest that uses the restated figure avoids a purchase that a real trader would have made.

**Step 4.** 0.95 / 3.80 − 1 = **−75%**. If the position simply disappears on the day of the delisting, the backtest leaves out this loss.

**Step 5.** The members of 10 March are ALDR, BRIX, DELF and ELMO. Their mean on 10 February is (3 − 1 + 5 + 2) / 4 = **+2.25%**. The true value was −14.50%, so today's list is **16.75 percentage points** too good. CORA is wrongly missing. DELF is wrongly there, because it joined on 2 March.

**Check your own work.** If CORA is not on your February list, you used something that was known only in March. If DELF is on it, you made the same mistake in the other direction.

### One market, eight topics

1. KITE: sells `76 × 52.45 − 2 = 3,984.20`, plus dividend `38`, minus purchase `38 × 101.05 + 1 = 3,840.90`, giving **+181.30**. LARK: payout `60 × 20 = 1,200`, minus purchase `60 × 42.55 + 1 = 2,554`, giving **−1,354.00**. True total: **−1,172.70** (final wealth **8,827.30**). Dropping LARK wrongly turns that loss into **+181.30**.
2. On Day 3 the 2-day return from 100 to 99 is negative, so KITE is not bought on Day 4. Real orders must stay frozen to what was known on Day 3.
