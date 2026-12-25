# Lab solution

### Trade 1

1. 1,500 ÷ 550 = 2.73, so sell **3 B**. Left over: 1,500 − 3 × 550 = **−150**. (Two B would leave +400.)
2. Leg A swings by 1,500 and leg B by 1,650. The spread swings by the square root of 1,500² + 1,650² − 2 × 0.8 × 1,500 × 1,650 = square root of 1,012,500 = **about 1,006**. The −150 says what happens if both legs move by one typical day together. The 1,006 allows for the days when they do not.
3. The two measures disagree about which missing leg is worse:

| Missing | Dollar volatility held | Notional held |
|---|---|---|
| A | **1,650** (short) | 99,000 (short) |
| B | 1,500 (long) | **100,000** (long) |

4. 6,000 + 3 × 2,000 = **12,000**. Any loss on the spread comes on top.

### Trade 2

5. All prices up 5: 5 − 10 + 5 = **0** before costs. Middle down 0.6: +1.2 before costs. Four contracts to open and four to close make 8 sides, so costs are 0.80 and the net result is **+0.40**. The first case also pays 0.80, so it ends at −0.80.

### Trade 3

6. Interest plus storage is 9% a year.

| Convenience yield | Exponent | Forward |
|---|---|---|
| 1% | 0.08 × 0.5 = 0.04 | 104.08 |
| 5% | 0.04 × 0.5 = 0.02 | 102.02 |
| 20% | −0.11 × 0.5 = −0.055 | 94.65 |

Only the last one is above 9%, so only the last one puts the forward below 100.

### Failure case

You hold +1 and +1. A fall of 5 costs **10**, before fees. A usable rule names a time and an action, for example: "if any leg is missing after 5 seconds, close the filled legs at market".

### How to check yourself

- Step 1: try one B more and one B fewer. Both must leave a larger amount.
- Step 2: put in correlation 1. The answer must become 150, the amount left over.
- Step 6: put in a convenience yield of 9%. The answer must be exactly 100.

The order of the figures is your judgement. A good reason links the figure to a decision, for example: the cash without offsets decides whether the account can hold the trade at all.
