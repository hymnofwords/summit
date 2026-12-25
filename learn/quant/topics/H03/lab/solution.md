# Lab solution

### Part 1

1. Known rule, expanding:

| Fold | Train | Unfinished | Test |
|---|---|---|---|
| Day 18 | 0–15 (16 rows) | 16, 17 | 18–23 |
| Day 24 | 0–21 (22 rows) | 22, 23 | 24–29 |
| Day 30 | 0–27 (28 rows) | 28, 29 | 30–35 |

2. Rolling, 8 rows: **8–15**, **14–21** and **20–27**. The unfinished and test rows are the same.
3. Rows **15, 21 and 27** leave, one in each fold. Row 15's outcome ends at close 18, where row 18's begins. Expanding becomes 0–14, 0–20 and 0–26. Rolling becomes 7–14, 13–20 and 19–26.
4. Row **14**. At 15:00 the close of day 18 does not exist yet.

### Part 2

5. About **−1.30**.
6. With the fold's own numbers it stays at −1.30. With numbers from the whole table it becomes about **−0.89**. A jump that happens after day 20 has changed an input on day 0. A model trained in the first fold would be seeing the future.

### Part 3

7. Your numbers will differ, because the moves are random. Over 40 runs, the shuffled score averaged **0.79** and the forward score **−0.04**.
8. After shuffling, the nearest training row is usually one day away and shares four of its five moves with the test row. Walking forward, no finished outcome shares any move with the test row, so nothing useful can be copied.

One good run proves little. If your forward score is 0.1 or −0.1, that is ordinary luck: run it several times and average.

### One market, eight topics

1. Over 10 sessions: `√25.2 ≈` **5.02** (far too wide to distinguish skill from noise). Over 1,250 sessions: `√0.2016 ≈` **0.45** (about 11 times tighter).
2. Ten sessions give you one dividend, one split, one delisting, one late correction, and one restart — ideal for checking mechanics — while statistical claims need hundreds or thousands of clean chronological sessions.
