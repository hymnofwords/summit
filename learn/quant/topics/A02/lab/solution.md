# Lab solution

1. Short 3 contracts: position **−3**. Price up a quarter point: change **+0.25**.
2. Down. A short earns when the price falls, and it rose.
3. (−3 contracts) × (+0.25 points) × (50 cash per point per contract) = **−37.50 cash**. Contracts cancel, points cancel, and only cash is left. If any other unit remains, a factor is missing.
4. Change one sign at a time:

| Position | Price | Cash |
|---|---|---|
| −3 | +0.25 | **−37.50** |
| +3 | +0.25 | +37.50 |
| −3 | −0.25 | +37.50 |
| +3 | −0.25 | −37.50 |

One sign changed: the result flips. Both changed: it is back where it was.

5. The fees are 3 × 1.25 = 3.75, so the result is −37.50 − 3.75 = **−41.25**. A fee is always subtracted, whatever the position. If you put it inside the product with the −3, the short would be **paid** a fee.
