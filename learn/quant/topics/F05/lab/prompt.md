# Lab · How wide is the error really?

1. Simulate 1,000 days of an AR(1) series with phi = 0.5. Compute the naive standard error of the mean.
2. Repeat the simulation 2,000 times and measure the true spread of the means. Predict the ratio first.
3. Estimate it from one series with block bootstraps of length 1, 5, 20 and 50.
4. Compute Newey-West with lag 10 and compare.
5. Build five-day overlapping sums of independent noise and check the autocorrelations 0.8, 0.6, 0.4, 0.2.
