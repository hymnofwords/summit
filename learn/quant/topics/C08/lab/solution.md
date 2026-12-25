# Lab solution

1. One tick on 100 units is 0.25 × 100 = **25**.
2. Start: 2 × 1,500 = 3,000. The account may not fall below 2 × 1,100 = 2,200.

| Day | Settlement | Change × 100 | Balance | Call | After the call |
|---|---|---|---|---|---|
| 1 | 396.00 | −400 | 2,600 | none | 2,600 |
| 2 | 390.00 | −600 | **2,000** | **1,000** | 3,000 |
| 3 | 401.00 | +1,100 | 4,100 | none | 4,100 |
| 4 | 403.25 | +225 | 4,325 | none | 4,325 |

The call brings you back to the **initial** 3,000, not only up to 2,200.

3. The notional is 400 × 100 = 40,000. You deposited 3,000 + 1,000 = 4,000 and end with 4,325. The profit is **325**. Leaving the top-up out would show a profit of 1,325, which is wrong.
4. The forward pays once: (403.25 − 400) × 100 = **+325**. The same total. The future moved it in four pieces.
5. The call on day 2. If you cannot pay 1,000 in time, the position is closed at 390 with a loss of 1,000. The price then rises to 403.25 without you. Being right in the end is no help if you run out of cash on the way. The forward has its own problem: you depend on the other side paying at the end.
