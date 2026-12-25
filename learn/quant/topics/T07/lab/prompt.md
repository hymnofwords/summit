# Lab · Repeat a dated result, change one thing

All data is made up. A spreadsheet is enough. The aim is a verdict that a second person would also reach.

### Part A · Four results

The programs are checked and the data is right.

| | Claimed | Your estimate | Standard error |
|---|---|---|---|
| a | 1.5 | 0.3 | 0.06 |
| b | 0.9 | 0.5 | 0.40 |
| c | 1.2 | 0.05 | 0.20 |
| d | 0.6 | 0.7 | 0.20 |

1. Calculate the range, estimate ± 1.96 × standard error, for each.
2. Answer two questions for each: is the direction settled, and is the claimed size excluded?

### Part B · A dated replication

**The claim:** "In 2023 the rule earned 1.2% a month before costs, by holding +1 or −1 according to the sign published at the end of the **previous** month."

| Month | Sign published at month end | Market return in the month, % |
|---|---|---|
| Nov 2022 | + | |
| Dec 2022 | + | |
| Jan 2023 | − | 2.0 |
| Feb | + | −1.5 |
| Mar | + | 1.0 |
| Apr | − | 2.5 |
| May | + | −2.0 |
| Jun | + | −1.0 |
| Jul | − | 3.0 |
| Aug | − | −0.5 |
| Sep | + | −2.5 |
| Oct | − | 1.5 |
| Nov | − | 2.0 |
| Dec | | −1.0 |

3. Write the position for each month of 2023, then its result. Calculate the average.
4. Calculate the standard error (sample standard deviation ÷ √12) and the range with 2.2 standard errors.
5. Trading costs 0.1% per unit. You start with no position, and going from +1 to −1 trades 2 units. What is the average after costs?
6. **Change exactly one assumption:** the sign really arrives a month late, so the position for March uses the sign of January. Repeat steps 3 and 4.
7. Compare with a simple challenger: always +1.

### Part C · A blind rerun

8. Give a second person the claim, the table and your rules, but **not** your numbers. If you are alone, put your work away for a day and start again from the rules only. Compare the twelve positions first, then the averages.

### Failure case

Use the sign published at the end of the **same** month for each month from January to November. Calculate the average of these eleven months. Explain why this version is not allowed, whatever it gives, and whether its bad or good result is evidence about the claim.

### Hand in

- the four ranges with two answers each;
- a table with month, position, result, and the averages of the three versions;
- the differences found in the blind rerun, or "none";
- a verdict in three sentences: direction, size, and what the late sign means for real use.

### Independent challenge (unanswered, Project P11)

Do **not** look for an answer key for this challenge:

- Evaluate a frozen classifier on a labelled sample of **1,000 cases** under two prevalence regimes — **10% prevalence** (100 positives, 900 negatives) and **30% prevalence** (300 positives, 700 negatives) — assuming the frozen base classifier has **sensitivity 80%** and **specificity 90%**. One candidate input (`next_month_vol`) is timestamped after the prediction date.
  1. Compute true positives, false positives, and precision at both prevalences.
  2. Explain why prevalence alone cannot determine precision without knowing sensitivity and specificity.
  3. Reject `next_month_vol`, and explain why removing a leaked feature requires a clean refit and fresh evaluation scores rather than assuming sensitivity and specificity stay unchanged.

### Empty-folder rerun checklist

- [ ] Copy your own script and fixed inputs into an empty folder, run it from scratch, and confirm every number matches your first run.
- [ ] All four Part A ranges separate direction from claimed magnitude.
- [ ] Dated replication, blind rerun diff, and holdout prevalence/leakage challenge recorded.
