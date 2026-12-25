# Lab solution

### Part A

1. Trades 1 and 2 add up to 4,000 + 7,070 = **11,070**, so the first bar closes at time **2**. Trades 3 and 4 add up to 1,020 + 10,300 = **11,320**, so the second closes at time **4**.
2. Events fire at numbers **3** and **5**.

| Number | Log return | Up-sum | Down-sum |
|---|---|---|---|
| 1 | +0.0030 | 0.0030 | 0 |
| 2 | +0.0010 | 0.0040 | 0 |
| 3 | +0.0304 | **0.0344** → event, back to 0 | 0 |
| 4 | −0.0029 | 0 | −0.0029 |
| 5 | −0.0335 | 0 | **−0.0364** → event |

### Part B

3. 100 × (1 + 2 × 0.02) = **104** and 100 × (1 − 2 × 0.02) = **96**.
4. Bar 1 stays inside. Bar 2 reaches 105 and its low is 100. Label **+1**, `label_end` = bar **2**.
5. Neither barrier is touched and the time limit arrives. Label **0**, `label_end` = bar **2**.
6. Bar 1 touches both barriers. One policy records **unknown**. The cautious policy records **−1**. Both are known at bar 1.

### Part C

7. **1**, **0**, **0**, **unknown**. The short trade that reached the lower barrier won. An unclear outcome stays unclear.

### Failure case

The time limit is bar 5 and the data ends at bar 2, so the outcome is **not known yet**. A 0 would say that three more bars passed without a touch. A check: if no barrier was hit and `entry + limit > last bar`, return "unresolved".

Path 1 may not be used at bar 1, because its answer appears at bar 2. Training on it at bar 1 would use the future.

### How to check yourself

- Dollar bars: the cash in the bars plus any unfinished rest must equal the total cash traded, 22,390.
- CUSUM: the sums must be zero straight after an event on that side.
- Barriers: a label of +1 needs a high at or above 104 on the `label_end` bar and on no earlier bar.
