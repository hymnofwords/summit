# Lab · Regimes and impossible correlations

Regimes: calm (0.8, mean 2, sd 5), storm (0.2, mean -3, sd 20).

1. Compute the overall mean and variance by hand with the within and between split.
2. Simulate 200,000 draws (normal within each regime) and compare.
3. Write `valid_corr3(a, b, c)` for three assets: all entries in [-1, 1] and 1 + 2abc - a*a - b*b - c*c >= 0.
4. Test (-0.6, -0.6, -0.6), (-0.5, -0.5, -0.5) and (0.9, 0.9, -0.9). Predict first.
5. Build Y = X*X for X in {-1, 0, 1} and print the covariance and the table of Y given X.
