# Lab · A dealer in two worlds

The value jumps up or down by 1, equally likely, after you quote. Your half-spread is h.

- One trader arrives. With probability q they know the jump and trade only if it beats h.
- Otherwise they are ordinary: they trade with probability max(0, 1 - h / 1.2), buying or selling at random.
- Fee per fill: 0.02.

1. Predict which h is best for q = 0.1 and q = 0.4.
2. Compute expected profit per arrival for h = 0.2, 0.4, 0.6, 0.8 and 0.99 in both worlds.
3. Split each into spread captured, price move and fees.
4. Add inventory: simulate 100 arrivals with a price that keeps each jump, and report the spread of final profit across 1,000 runs.
