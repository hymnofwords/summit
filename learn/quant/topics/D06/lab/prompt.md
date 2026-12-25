# Lab · Fit, then break

1. Fit y = (2, 3, 5) on x = (1, 2, 3) with an intercept using your own two formulas.
2. Show the residuals are at right angles to both columns.
3. Fit again with numpy `lstsq` and compare.
4. Duplicate the x column. Predict what changes and what does not, then run `lstsq` and `pinv`.
5. Change the copy to x + small noise of size 0.001. Refit after dropping each single day.
