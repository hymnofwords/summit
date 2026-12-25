# Lab · Write out every fold

Rows are days 0 to 35. Row t is decided after the close of day t, and its outcome runs from that close to the close of day **t + 3**. You train after the close of days **18, 24 and 30**. Each time you test the next **6** rows.

### Part 1: the folds

1. **Known rule, expanding.** For each fold, list the training rows, the rows whose outcome is unfinished, and the test rows.
2. **Known rule, rolling.** Do the same using only the latest **8** usable rows.
3. **Share-nothing rule.** Repeat both. A training outcome may not use any closing price that a test outcome uses. Which row leaves in each fold?
4. The training job for day 18 starts at 15:00, before the close. What is the latest row under the known rule?

### Part 2: preparing inputs

5. Make an input column: 10, 11, 12, 13, repeating, for rows 0 to 35. Scale row 0 with the mean and spread of the first fold's training rows.
6. Add 500 to every row from 20 onwards. Scale row 0 again, first with the fold's own numbers and then with numbers from the whole table. Which one moved, and why does that matter?

### Part 3: fool yourself on purpose

7. Make 400 or more random moves and let each row's outcome be the sum of the next 5. Use a "model" that copies the outcome of the training row with the nearest date. Score it with shuffled five-way splits, then walking forward one day at a time.
8. Explain the gap between the two scores in two sentences.

**Hand in:** the fold tables, the row that separates the two rules, and both scores from step 7.

### One market, eight topics

In the shared KITE/LARK market, the replay itself spans only **10 sessions** (2 to 13 March 2026), with a late Day 3 close correction (104 → 99, known before Day 5 open). A separate fixed-seed companion history provides **1,250 earlier weekday sessions** (2021-05-17 to 2026-02-27):

- KITE (1.12% daily vol): fast 1-day reversal `−11.1%` gross / `−282.5%` net at 20 bp (`1,357` turnover); slow 40-day trend `+160.9%` gross / `+144.3%` net at 20 bp (`83` turnover).
- LARK (1.25% daily vol): fast 1-day reversal `−96.0%` gross / `−377.0%` net at 20 bp (`1,405` turnover); slow 40-day trend `+93.7%` gross / `+63.9%` net at 20 bp (`149` turnover).

1. Give the rough standard error of an annualised Sharpe ratio measured on 10 sessions (`√(252 ÷ 10)`) versus 1,250 sessions (`√(252 ÷ 1,250)`).
2. Why can the 10-session replay test timing and accounting bugs, yet never support a claim that one trading rule beats another?
