# Lab · Is the fast one still right?

### Part 1: match by hand

Rule: best price first, and at the same price the oldest first. A trade happens at the price of the order that was **waiting**. What does not fill stays and waits.

| # | Message |
|---|---|
| 1 | S1 sells 5 at 101 |
| 2 | S2 sells 4 at 100 |
| 3 | S3 sells 6 at 100 |
| 4 | B1 buys 7 at 100 |
| 5 | S3 is cancelled |
| 6 | B2 buys 8 at 101 |
| 7 | S4 sells 2 at 99 |
| 8 | B3 buys 5 at 102 |
| 9 | S5 sells 8 at 101 |

1. Write down every fill in order: new order, waiting order, shares, price. Which orders are waiting at the end?
2. A fast program puts the **newest** first at the same price. Which fill is the first that differs?
3. Another program loses message 5. Which fill is the first that differs? What would the owner of S3 say?

### Part 2: which program would you use?

Four programs were run on one large tape. The old one is simple, slow and trusted.

| | Old | A | B | C |
|---|---|---|---|---|
| Fills the same as the old one | | yes | yes | first difference at fill 11 |
| Messages dropped | 0 | 0 | 3 | 0 |
| p50 | 12 µs | 2 µs | 1 µs | 1 µs |
| p99 | 40 µs | 45 µs | 3 µs | 3 µs |

4. For each of A, B and C: use it, do not use it, or look further? B dropped messages and still shows the same fills. How is that possible?

### Part 3: times and queues

5. 200 messages: 184 take 12 µs, 11 take 90 µs and 5 take 2,000 µs. Give the average, p50, p95 and p99. Which number would you show to someone who asks "how fast is it normally?", and which to someone who asks "what can go wrong?"
6. For 12 seconds 40,000 messages a second arrive, and you handle 25,000. Then 10,000 a second arrive. How many are waiting at the worst moment, how long does a new message wait then, and when is the queue empty?

### Part 4: build it, if you program

7. Write the simple matcher and a faster one. Compare them on the nine messages and on at least 20 random tapes. Measure p50, p95, p99 and peak memory for both, on the same tape. Never let the matcher itself ask for the time of day.

**Hand in:** the list of fills, your decision on A, B and C, and the numbers for steps 5 and 6.
