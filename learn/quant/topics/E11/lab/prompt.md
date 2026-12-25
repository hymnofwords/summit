# Lab · Same correlation, different crashes

1. Simulate 200,000 pairs from the Gaussian and the t(4) constructions with rho = 0.5.
2. Rank each column to percentiles (using average/mid-ranks divided by n + 1 for any ties). Check both margins are flat.
3. Compare Spearman correlation, then the share of pairs in both worst 1%. Clearly distinguish **fixed population cutoffs** (knowing the true 1% margin quantile) from **estimated empirical ranks** (computed from the sample).
4. Put a standard error on each joint share. Is the difference larger than the noise? Note why joint-tail uncertainty when thresholds are fitted from sample ranks needs repeated simulations (bootstrap or Monte Carlo) rather than a single binomial SE alone.
5. Repeat with only 2,500 pairs (about ten years). What can you still tell?
