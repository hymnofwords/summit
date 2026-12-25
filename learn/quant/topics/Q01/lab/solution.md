# Lab solution

### 1. The three schedules

| Interval | 1 | 2 | 3 | 4 | 5 | Average price |
|---|---|---|---|---|---|---|
| TWAP, equal pieces | 280 | 280 | 280 | 280 | 280 | **50.260** |
| VWAP, from the forecast | 400 | 200 | 200 | 200 | 400 | **50.229** |
| 20% of actual volume | 400 | 200 | 800 | 0 | 0 | **50.300** |

The participation schedule is finished in interval 3. The surprise volume of 5,000 pulled 800 shares into the most expensive price of the day.

### 2. Two ways to judge

The market VWAP is 553,600 ÷ 11,000 = **50.327**.

| | Against arrival, 50.00 | Cash | Against the market VWAP |
|---|---|---|---|
| TWAP | +0.260 | 364 | −0.067 |
| Forecast VWAP | +0.229 | 320 | −0.099 |
| 20% | +0.300 | 420 | −0.027 |

All three **beat** the market VWAP and all three **cost** money against the price at which you decided. Both statements are true. Choose the measure before the trade, not after.

### 3. What was known in time

TWAP needs only a clock. The forecast VWAP needs a forecast made before the open. The 20% rule needs the volume of the current interval, which you know only as it is printed, so in reality it runs a little behind. The market VWAP of the day is known at the end. You can use it to judge, never to trade.

### 4. At most 10%

200 + 100 + 500 + 100 + 200 = **1,100** filled, 79% of the order. 300 are missing. At the final price they cost 300 × 0.30 = **90** more than at arrival. The filled part cost 360. Report both, together **450**. A report with only the filled part would make the slowest schedule look cheap.
