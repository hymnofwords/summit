# Lab solution

### Part 1

1. Six fills:

| New order | Meets | Shares | Price |
|---|---|---|---|
| B1 | S2 | 4 | 100 |
| B1 | S3 | 3 | 100 |
| B2 | S1 | 5 | 101 |
| S4 | B2 | 2 | 101 |
| S5 | B3 | 5 | 102 |
| S5 | B2 | 1 | 101 |

At the end **S5** is waiting to sell 2 at 101. S4 was willing to sell at 99 and gets 101, because B2 was already waiting at 101.

2. The **first**. The newest order at 100 is S3, so B1 would buy 6 from S3 and then 1 from S2.
3. The **third**. S3 still has 3 shares, so B2 would first buy 3 from S3 at 100. The owner of S3 had cancelled, and now has a trade they did not want.

### Part 2

4. **A: look further, probably use it.** Same fills, nothing dropped, and much faster on most messages. The slowest are a little slower. If those matter to you, find out why.

**B: do not use it.** The three messages may have been cancelled later, or their prices may never have been reached. Then the fills are the same by luck. We dropped three messages from each of 30 random tapes, and on **16** of them the fills did not change. So equal fills do not prove that nothing was lost. You also need the count.

**C: do not use it.** It gives different fills. Its speed says nothing.

### Part 3

5. Average (2,208 + 990 + 10,000) ÷ 200 = **65.99 µs**. The 100th is 12, the 190th is 90 and the 198th is 2,000, so p50 = **12**, p95 = **90** and p99 = **2,000 µs**. For "normally", show p50. For "what can go wrong", show p99 and the slowest one.
6. The queue grows by 15,000 a second: **180,000** after 12 seconds. A new message then waits 180,000 ÷ 25,000 = **7.2 seconds**. The queue shrinks by 15,000 a second and is empty after another **12 seconds**, 24 seconds after the start.

### Part 4

7. On our computer, with a tape of 2,000 messages, the simple matcher needed about 7.9 µs at p50 and 48 µs at p99. The one with queues needed 0.4 and 2.1. It used more memory, about 100 kB against 83. A second run gave slightly different times. Yours will be different, but both matchers must give the same fills and the same waiting orders on every tape.
