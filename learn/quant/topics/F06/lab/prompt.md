# Lab · Will it fill?

1. Simulate 4,000 orders: distance from the mid x uniform from 0 to 2, fill chance 1/(1 + exp(-(1 - 2x))). Use one seed.
2. Split in time order: first 3,000 to fit, last 1,000 to judge.
3. Baseline: always predict the training fill rate. Model: fit a logistic regression by gradient descent.
4. Compare Brier and log loss on the last 1,000. Draw a calibration table in five buckets.
5. A filled order earns 2, but placing an order that does not fill costs 1. Which orders should you place?
