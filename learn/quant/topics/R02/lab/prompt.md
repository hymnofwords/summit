# Lab · Weigh rows that overlap

Four labels cover these bars. Bar 8 belongs to none of them.

| Label | P | Q | R | S |
|---|---|---|---|---|
| Bars | 0 to 3 | 1 to 4 | 3 to 7 | 9 to 10 |

### Steps

1. Draw the timeline for bars 0 to 10 and write the concurrency under each bar.
2. Calculate the average uniqueness of each label to three decimals.
3. Check your work: multiply each uniqueness by the number of bars of that label and add up. What should the sum be, and why?
4. Rows are drawn one at a time and put back. **Q** was drawn first. Calculate the chance of each label on the next draw.
5. Apply the uniqueness values as weights and rescale them so that they add up to 4.
6. Calculate the first four fractional differencing weights after w₀ = 1 for d = 0.4. Then apply d = 0.4 with only w₀ to w₂ to the last value of this series: 10, 11, 13.
7. The sequence up, down, up, down, … is 100 bars long. Calculate its entropy from the share of ups. Then calculate the entropy of the next bar when you know the current one.

### Failure case

Turn the series 10, 11, 13 into "distance from the average of the whole table". Write the value for 11. Then add a new last value, 30, and calculate the value for 11 again. Say what this means for a backtest, and change the recipe so that the value for 11 stays the same.

### Hand in

- the timeline, uniqueness values, check sum and next-draw chances;
- the weights and the differenced value;
- the two entropies, with one sentence on why they differ;
- your repaired recipe from the failure case.
