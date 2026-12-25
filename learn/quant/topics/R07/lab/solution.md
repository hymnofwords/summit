# Lab solution

### Part A

1. and 2.

| Step | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|
| causal | 0.3 | 1.1 | 2.1 | 3.1 | 4.1 |
| centred | 1.1 | 2.1 | 3.1 | 4.1 | 3.3 |

3. Causal: none of the first three changes. Centred: the **third** changes, since it uses the fourth input. It becomes 0.2 × 2 + 0.5 × 3 + 0.3 × 999 = 301.6.

### Part B

4. e¹ = 2.718, e⁰ = 1, e² = 7.389.

- No mask: (2.718 × 5 + 1 × 1 + 7.389 × 3 + 7.389 × 40) ÷ 18.496 = **17.97**.
- With −∞: (2.718 × 5 + 1 × 1) ÷ 3.718 = **3.92**.

5. Without a mask the result falls from 17.97 to 1.99. With −∞ it stays at 3.92.

### Part C

| Model | Label | Months that may count |
|---|---|---|
| P | exploratory | none as evidence |
| Q | no direct overlap | all 24, if the documents can be trusted |
| R | contaminated until June 2023 | July 2023 to December 2024 |
| S | no overlap, but **chosen on the test** | none. It needs a new period |

S is the hard one. The training data is clean, and the best of 12 on the same two years looks good partly by luck.

### Part D

6. "Same as yesterday": errors 2, 1, 3, 1, 2, average **1.8**. Large model: 1, 0.5, 2, 0.5, 1, average **1.0**.
7. Large: 20,000 − 25,000 = −5,000. Linear: 8,000 − 200 = 7,800. Keep the linear model. The large one becomes better when it costs less than 20,000 − 7,800 = **12,200** a year. Five days of errors are also far too few to trust the 1.0.

### Failure case

With zeros the weights come from e¹, 1, 1, 1: (13.59 + 1 + 3 + 40) ÷ 5.718 = **10.07**. After replacing 40 by 0 the result is **3.08**. It moved, so the future still counts: a score of 0 is an ordinary score.

A test:

1. Save the outputs for the raw series.
2. Replace all inputs after step t by large nonsense values.
3. Run the whole path again, including the scaling.
4. Stop with an error if any output up to t differs by more than rounding.
5. Repeat for several values of t.

### How to check yourself

The weights after a correct mask add up to 1. Here 0.731 + 0.269 = 1.
