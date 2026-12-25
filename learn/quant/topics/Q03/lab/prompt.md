# Lab · Post, miss, finish

1. Simulate buying 100 lots over 100 steps with a random-walk middle and spread 0.02.
2. Posted lot fills when a random step goes down; otherwise it may fill with small probability.
3. Add one step of cancel latency and random queue loss.
4. Force the remainder at the end at the ask plus a size penalty.
5. Compare with crossing evenly: mean and worst 5%.
