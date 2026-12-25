# Lab solution

### Part 1

1. **Two.** B looks like a repeat of A, so a program that ignores repeats throws away a purchase of 300 shares. C keeps a place of its own but has the wrong ID, so it will not match the broker's list.
2. As text, in quotation marks.

### Part 2

3. Convert **A, B and C**. Leave **D** as it is: it is already version 2, and its notes do not matter for money. Set aside **E**, which has an unknown field that sounds like money. Set aside **F**: 20.01 is not a whole number of steps. It may mean a price of 20.01, but guessing is not the reader's job.

4. The accepted records:

| # | Price in steps of 0.0001 | Fee in steps of 0.0001 | Money |
|---|---|---|---|
| A | 413,000 | 5,000 | 100 × 41.30 = 4,130.00 |
| B | 412,500 | 15,000 | 300 × 41.25 = 12,375.00 |
| C | 199,900 | 2,000 | 40 × 19.99 = 799.60 |
| D | 200,550 | 500 | 10 × 20.055 = 200.55 |

5. **4** records, **450** shares and **17,505.15** in money, before and after. Also compare record by record, because totals can hide a swap.
6. 41,250,000 steps, which reads as **4,125.00** a share.
7. 25 steps of 0.01 are **0.25**. The amount is small. The danger is that nobody would ever learn about it.

### Part 3

8. One possible answer:

| Record | Text | Whole numbers | Must be refused |
|---|---|---|---|
| Instrument | instrument ID, ticker, currency, valid from | contract size | a record with an extra field such as "price step" |
| Quote | instrument ID, time it happened, time received | buy price, buy size, sell price, sell size | a buy price above the sell price |

A real market does show such crossed quotes for a moment. Setting them aside keeps the evidence without using it as a price. Both records also need a version number.

9. "Show fill B": a database table with an index on the fill ID. "Average price over ten years": a column file, because it reads one or two columns of many rows. "What did the broker send": a log, because it keeps the order of arrival.

Two records are still set aside. Until a person has settled them, the books are **incomplete**, and the day's report should say so.
