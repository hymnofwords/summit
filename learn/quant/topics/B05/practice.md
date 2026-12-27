# Practice · 8 problems

### Warm-up

**1.** SELECT for the total quantity per ticker from trades(ticker, qty, px).

<details class="answer">
<summary>Solution</summary>

`SELECT ticker, SUM(qty) FROM trades GROUP BY ticker;`

</details>

**2.** Difference between INNER JOIN and LEFT JOIN?

<details class="answer">
<summary>Solution</summary>

LEFT keeps rows without a partner, with NULL.

</details>

### Core

**3.** prices has two rows for (ABC, 2024-01-02) by mistake. What does a join with one trade give?

<details class="answer">
<summary>Solution</summary>

**Two** rows: quantity counted twice. A unique key on (ticker, date) prevents it.

</details>

**4.** Tickers without a single trade?

<details class="answer">
<summary>Solution</summary>

`SELECT s.ticker FROM shares s LEFT JOIN trades t ON t.ticker = s.ticker WHERE t.ticker IS NULL;`

</details>

**5.** Why does `WHERE fee = NULL` find nothing?

<details class="answer">
<summary>Solution</summary>

NULL is "unknown", every comparison with it is unknown. `IS NULL`.

</details>

**6.** Booking of a purchase: cash −, position +. Crash in between. Cure?

<details class="answer">
<summary>Solution</summary>

One **transaction**: both or neither.

</details>

**7.** An index on (ticker, date). Which query benefits, which does not?

<details class="answer">
<summary>Solution</summary>

`ticker = 'A' AND date > …` yes; only `date > …` **no** (like a telephone book, sorted by surname).

</details>

### Think further

**8.** Latest price per ticker with one query.

<details class="answer">
<summary>Solution</summary>

`SELECT ticker, px FROM (SELECT ticker, px, ROW_NUMBER() OVER (PARTITION BY ticker ORDER BY date DESC) AS n FROM prices) WHERE n = 1;`

</details>
