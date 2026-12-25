# Lab · Review a fictional morning

Venue rulebook "Demo Exchange rules, version 3". Share ORC.

| Time | Event |
|---|---|
| 10:00:00 | best bid 52.00, best ask 52.02 |
| 10:00:05 | account K enters buy 9,000 at 51.99 |
| 10:00:06 | account K sells 100 at 52.02 (its resting order) |
| 10:00:07 | account K cancels the 9,000 |
| 10:01:10 | same sequence again with 8,000 |
| 10:02:00 | feed shows ask 5.20 for one message; no trade prints |
| 10:03:00 | venue halts ORC: company news pending |

Write a short review.

1. Which event looks like a data problem, and how would you test that?
2. Which events deserve escalation? Separate observed, inferred and unknown.
3. What must your own paper system do at 10:03?
4. What must you not conclude?
