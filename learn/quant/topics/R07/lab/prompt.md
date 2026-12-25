# Lab · Catch the model that looks ahead

Do the small cases by hand or in a spreadsheet.

### Part A · A sliding window

Series: 1, 2, 3, 4, 5. The window has the weights 0.2, 0.5, 0.3 from its oldest to its newest value.

1. Calculate all five outputs with a causal window (zeros in front).
2. Calculate them with a centred window (one zero in front, one behind).
3. Change the last two inputs to 999. Which of the first three outputs change in each version?

### Part B · Attention at step 2

The values of steps 1 to 4 are 5, 1, 3, 40. The scores that step 2 gives to steps 1 to 4 are 1, 0, 2, 2.

4. Calculate the result for step 2 without a mask, and with the scores of later steps set to −∞.
5. Replace the value 40 by 0. Which of the two results changes?

### Part C · What had the model seen?

You test from January 2023 to December 2024. Decide what to write beside each result, and which months may count.

| Model | What the documents say |
|---|---|
| P | "trained on public data", no date |
| Q | data ends December 2022, version recorded |
| R | data ends June 2023, version recorded |
| S | data ends December 2022. The team tried 12 models and kept S because it did best in 2023 and 2024 |

### Part D · Is it worth it?

| Day | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---|---|---|---|---|---|
| Real value | 100 | 102 | 101 | 104 | 103 | 105 |
| Large model | | 101 | 101.5 | 102 | 103.5 | 104 |

6. Calculate the average absolute error on days 2 to 6 for the large model and for "same as yesterday".
7. The large model brings an extra 20,000 a year and costs 25,000 to run. A linear model brings 8,000 and costs 200. Which one do you keep, and at which running cost would you change your mind?

### Failure case

In Part B, set the scores of the later steps to **0** instead of −∞. Calculate the result, then replace 40 by 0 again. Explain why this "mask" does not work and write the test that would have caught it.

### Hand in

- the outputs of Part A and Part B, with the changed ones marked;
- a label and the usable months for each model;
- the two average errors and your decision;
- your test from the failure case, written as numbered steps.
