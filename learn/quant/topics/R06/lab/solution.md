# Lab solution

### Part A

| Time | 2 | 3 | 5 | 7 | 9 | 12 |
|---|---|---|---|---|---|---|
| Waiting before | 6 | 5 | 4 | 3 | 2 | 1 |
| Factor | 5/6 | 1 | 3/4 | 1 | 1/2 | 0 |
| Still waiting | 0.833 | **0.833** | 0.625 | **0.625** | 0.3125 | 0 |

It stays level at 3 and 7, where orders were only censored.

### Part B

| Time | Waiting A, B | Fills | Fills in A | Expected in A |
|---|---|---|---|---|
| 1 | 3, 3 | 1 | 1 | 0.5 |
| 2 | 2, 3 | 2 | 1 | 0.8 |
| 4 | 0, 2 | 1 | 0 | 0 |
| 5 | 0, 1 | 1 | 0 | 0 |

Observed 2, expected 1.3. z = 0.7 ÷ √0.61 = 0.7 ÷ 0.781 = **0.90**. That is well within ordinary luck. Six orders cannot show that A is faster, and they do not show that both are equal.

### Part C

5. No order is censored before time 10, so every ending adds exactly 1/10. Filled: **0.4**. Cancelled: **0.5**. Still open: **0.1**.
6. Kaplan–Meier for fills: still unfilled = (1 − 1/9)(1 − 1/7)(1 − 1/4)(1 − 1/2) = 0.286, so **71.4%** "filled". For cancellations: (1 − 1/10)(1 − 1/8)(1 − 1/6)(1 − 1/5)(1 − 1/3) = 0.35, so **65%** "cancelled". Together **136.4%**. No group of orders can do that. Each figure pretends that the other ending never happens.

### Part D

7. 1 ÷ 0.3 = **3.3 seconds** and 1 ÷ 0.15 = **6.7 seconds**. The factor of 2 holds because the rate is constant. The recorded output also shows a rate that jumps after two seconds. There the ratio is still 0.5, and the wait grows by less than a factor of 2.
8. 0.3 ÷ 0.4 = **75%** and 0.15 ÷ 0.25 = **60%**.

### Failure case

Four of four remaining orders are filled: **100%**. The number answers "Of the orders that were filled, how many were filled?". You only know that an order belongs to this group after it has ended. For a new order, use the 40% from step 5, for the same cancelling habits.

### How to check yourself

- Filled + cancelled + open must be 1 after every line.
- The Kaplan–Meier share of fills may never be smaller than the cumulative incidence.
