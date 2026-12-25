# Lab · A two-sided stream

Buys arrive at 3 a minute, sells at 2 a minute.

1. Simulate 20,000 minutes using one seed. Compare the mean and variance of the total count with 5.
2. Check the share of arrivals that are buys and the mean gap between any two arrivals.
3. Make the stream clustered: each arrival brings a follower with chance 0.5 within 0.01 minute. Predict mean and variance of the count, then run.
4. Estimate E[e^U] with 1,000 evaluations: plain, antithetic and with U as control. Repeat over 200 seeds and compare the spread.
5. Say how much longer the plain method would need to run to match.
