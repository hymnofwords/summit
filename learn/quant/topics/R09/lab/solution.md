# Lab solution

### Part A

1. Gain per risk: E 1.40, B 1.24, C 1.20, A 1.17, D 1.00. Take E (risk 1), then B (risk 6). C and A do not fit. D fits (risk 9). **E, B, D: risk 9, gain 10.6.**
2. The best allowed subset is **B and C: risk 10, gain 12.2**. The next best are A, D, E with 11.4 and B, D, E with 10.6.
3. E, B and four fifths of C: 1.4 + 6.2 + 4.8 = **12.4**, using 2.8 trades and all of the risk. Nothing real can beat 12.4.
4. Exact gap: 12.2 − 10.6 = **1.6**, or 13% of the best. Without the exact answer: at most 12.4 − 10.6 = **1.8**.

### Part B

5. Each trade is taken or skipped. 2²⁵ = 33,554,432 subsets need **33.6 seconds**. 2⁴⁰ is about 1.1 trillion and needs about **12.7 days**. The limit of 3 trades would reduce this enormously: for 40 trades only 10,701 subsets have at most 3 members.

### Part C

6.

| Plan | Time in milliseconds |
|---|---|
| one worker | 100 × 0.5 = **50** |
| 100 packages | 100 × 5.5 ÷ 4 = **137.5** |
| 4 packages | (50 + 20) ÷ 4 = **17.5** |

In the measured 1-worker vs 4-worker Python benchmark (`compute_lab.py`), both workers return the identical feasible optimum (**`B+C`, risk 10, gain `12.2`** on the 5-trade problem and **`[4, 5]`, gain `16.0`** on the 10-trade problem), while wall-clock time and peak memory depend on chunk size and thread/process coordination overhead (measured live with `--time`).

7. 20,000 × 20,000 × 8 = 3.2 billion bytes = **3.2 GB**. Work in blocks, for example 1,000 rows at a time: 0.16 GB.

### Failure case

The nearest whole trades are E, B and C. Three trades are allowed, but the risk is **11**. The check belongs directly before the order is sent, on the final whole numbers: stop if the total risk is above 10 or more than 3 trades are chosen.

### Test plan for the supplier

1. Our real problem in three sizes, not a demonstration case.
2. Time from raw data to checked answer, ten runs each, middle value and spread.
3. Highest memory use on computer and card.
4. Gain and gap of the answers, with all limits checked.
5. The same against our best current program, with the cost per run.

### How to check yourself

- quick method ≤ exact best ≤ bound: 10.6 ≤ 12.2 ≤ 12.4.
- The recorded output also has a case with ten trades. There the greedy method reaches only 7.2 of 16.0, so the gap of five trades says little about ten.
