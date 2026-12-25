# Lab · Array rules on paper

You can do every step by hand or in a spreadsheet. If you use NumPy, write your answer first and run it afterwards.

Five daily prices: **80, 84, 84, 63, 70**.

1. Calculate the daily returns with `p[1:] / p[:-1] - 1`. How many are there? What is their mean?
2. **Break it on purpose.** Calculate `p / np.roll(p, 1) - 1`. `np.roll(p, 1)` moves every price one place later and puts the last price in the first place. How many returns are there now, what is the first one, and what is the mean? Compare the sign of the two means.
3. Three weights 0.6, 0.3, 0.1 are stored with shape `(3, 1)`. Three asset returns 0.02, −0.04, 0.05 are stored with shape `(3,)`. What is the correct portfolio return? What shape does `w * r` have, and what is the sum of all its elements?
4. Follow this code line by line and write the final content of `raw`:

```python
raw = np.array([80.0, 84.0, 84.0, 63.0, 70.0])
a = raw[1:4]
b = raw[1:4].copy()
a[2] = 0.0
b[0] = 999.0
```

5. Translate to Python: `p(2:4)` from MATLAB, and `p[-1]` from R. Write the elements each one returns for the five prices.
6. How much memory does a `float64` table with 5,000 days and 400 symbols need? And a 50,000 × 50,000 table?

**Hand in:** the two lists of returns with their means, the two portfolio numbers, the content of `raw`, the two translations and the two sizes. Add one sentence on which mistake would be hardest to notice in a report.
