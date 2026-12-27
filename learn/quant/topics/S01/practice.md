# Practice · 6 problems

### Warm-up

**1.** Availability 99.9%: how many minutes a month may it be down?

<details class="answer">
<summary>Solution</summary>

**43**.

</details>

**2.** Rows or columns: "average price of all 10 years"? "All about order 81"?

<details class="answer">
<summary>Solution</summary>

**Columns**; rows.

</details>

### Core

**3.** A B-tree with 200 entries per node, 10⁹ rows. Depth?

<details class="answer">
<summary>Solution</summary>

log₂₀₀ 10⁹ = 3.9: **4** accesses.

</details>

**4.** A new column "currency" is added. Old readers? Old data?

<details class="answer">
<summary>Solution</summary>

Optional with a default: old readers ignore it, old rows mean "USD". Never change the *meaning* of an existing column.

</details>

**5.** 500 million rows a day at 40 bytes, compression 5. Per year (252)?

<details class="answer">
<summary>Solution</summary>

**1 TB**.

</details>

### Interview

**6.** *"How do you make a result of last year reproducible?"*

<details class="answer">
<summary>Solution</summary>

Unchangeable snapshots by checksum, code version, configuration; and a job that rebuilds one old result every month.

</details>
