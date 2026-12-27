# Practice · 7 problems

### Warm-up

**1.** What is the checksum of a raw file good for?

<details class="answer">
<summary>Solution</summary>

To prove that it is the **same** file. It does not prove that the content is right.

</details>

**2.** Growth: first 2.1%, revised 1.4%, 0.3%. What did a strategy in the first month know?

<details class="answer">
<summary>Solution</summary>

**2.1%**.

</details>

### Core

**3.** A share is delisted at 4.00 after a price of 10, payment 1.50. Return in the last step? In a data set that ends at 10?

<details class="answer">
<summary>Solution</summary>

Total −85% from 10; the data set shows **0%**: from this, errors of several points a year arise for small, weak shares.

</details>

**4.** A backward join with tolerance 3 days: price from Friday, decision on Tuesday after a long weekend (4 days). Result?

<details class="answer">
<summary>Solution</summary>

**Empty**. Count trading days, or mark as stale; never silently fill.

</details>

**5.** The quarantine holds 0.3% of rows, all from days with falls above 10%. Leave out?

<details class="answer">
<summary>Solution</summary>

**No**: errors that are not random. They distort exactly the tail. Repair or bound them.

</details>

**6.** A vendor adds 200 new companies with a history back to 2005 in 2020. Consequence?

<details class="answer">
<summary>Solution</summary>

Backfill: the added ones are survivors. Use a company only from the day it was **added**.

</details>

### Interview

**7.** *"How would you prove that your panel is point-in-time?"*

<details class="answer">
<summary>Solution</summary>

Rebuild it as of a past date from raw snapshots and compare with the version stored at the time: identical, row by row.

</details>
