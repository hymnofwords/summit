# Lab solution

### 1. Profit for one contract of 100

| Final price | Long call | Short call | Long put | Short put |
|---|---|---|---|---|
| 40 | −240 | +240 | +810 | −810 |
| 50 | −240 | +240 | −190 | +190 |
| 60 | +760 | −760 | −190 | +190 |

For example, the long call at 60: (60 − 50 − 2.40) × 100 = 760.

### 2. Break-even

Call: 50 + 2.40 = **52.40**. Put: 50 − 1.90 = **48.10**. The buyer and the seller share the same point. All four lines are flat on one side of 50 and sloped on the other.

### 3. Holder and writer

In every row the first two columns add to zero, and so do the last two. No money is created. What one side earns, the other pays (before fees).

### 4. A final price of 57

| | Physical | Cash |
|---|---|---|
| You pay | 5,000 | 0 |
| You receive | 100 shares worth 5,700 | 700 |
| After the premium of 240 | **+460** | **+460** |

The profit is equal, the cash you need is not. With physical delivery you must find 5,000 on that day, and you hold shares over the night.

### 5. Three different numbers

| Position | Premium | Largest loss |
|---|---|---|
| Long call | pays 240 | 240 |
| Short call | receives 240 | **no limit** |
| Long put | pays 190 | 190 |
| Short put | receives 190 | 4,810, if the share goes to 0 |

**Margin** is neither of the two. It is what the broker wants to hold as security today. It is set by the broker or the exchange and can be raised tomorrow, even if the price stays where it is.
