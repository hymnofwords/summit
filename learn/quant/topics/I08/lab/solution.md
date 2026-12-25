# Lab solution

**2. Seed 7, days 101 to 600.**

| Method | Error in β | Error in the hedge (y − estimate × x) |
|---|---|---|
| Fixed | 0.625 | 1.627 |
| Rolling 60 | 0.259 | 1.545 |
| Filtered | 0.252 | 1.539 |
| True β (not available in practice) | 0 | 1.523 |

The fixed value is 0.908 while the true β later ranges from about −0.20 to 0.77. Filter and rolling are very close on this run.

**3.** The hedge error includes the stock's own noise, with standard deviation about 1.5, which no β can remove. Even the true β leaves 1.523. Small differences in this column can still hide large differences in β.

**4.** With Q = 0.09 the filter chases noise: β error 0.502, and β moves on average 0.180 a day against 0.019 before, which would mean far more trading. With Q = 0.000009 it is sluggish: β error 0.390, moving 0.005 a day.

**5.** Estimates for days 101 to 401 are identical, because each uses earlier days only. The filtered value for day 402 does change.

**6.** The smoother's β error is 0.165, clearly lower, because it reads the days after each date. The fair comparison for it is not with anything you could have traded.

**7.** Over seeds 1 to 20 the filter has the smallest β error 16 times, rolling 3 times and fixed once. The filter was also given the true Q and R, which flatters it. Real data would not hand you those.

Without a true β you can still compute the hedge error on later days, the amount of trading each β path implies, and the scaled surprises.
