# Lab · Coupled paths

1. Generate 1,024 normal increments for t in [0, 1] with a fixed seed.
2. Build coarser paths by summing blocks of 2, 4, 8, ... 256.
3. For each, compute the sum of squared increments and of absolute increments. Predict the trend first.
4. Over 10,000 paths, check the variance of the end value at t = 1 and t = 4.
5. Introduce the sigma * dt bug and show which check catches it.
