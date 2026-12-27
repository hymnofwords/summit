# Practice · 8 problems

### Warm-up

**1.** Two series with different days are added. Result?

<details class="answer">
<summary>Solution</summary>

Union of the days, **NaN** where one is missing.

</details>

**2.** From wide (day × ticker) to long?

<details class="answer">
<summary>Solution</summary>

`df.stack()` or `melt`; back with `pivot`.

</details>

### Core

**3.** A merge of 1,000 trades with master data gives 1,040 rows. What has happened? How do you prevent it?

<details class="answer">
<summary>Solution</summary>

Double keys in the master data. `validate="many_to_one"` raises an error.

</details>

**4.** Rank of the signals per day?

<details class="answer">
<summary>Solution</summary>

`df.groupby("date")["signal"].rank(pct=True)`.

</details>

**5.** Difference of `groupby(...).agg("mean")` and `.transform("mean")`?

<details class="answer">
<summary>Solution</summary>

One row per group; **as many rows as before** (e.g. to subtract the group mean).

</details>

**6.** `df.ffill()` on a long table with several tickers. Error?

<details class="answer">
<summary>Solution</summary>

The last price of A flows into B. **Per ticker**: `df.groupby("ticker").ffill()`.

</details>

**7.** `df[df.a > 0]["b"] = 1` changes nothing. Right?

<details class="answer">
<summary>Solution</summary>

`df.loc[df.a > 0, "b"] = 1`.

</details>

### Think further

**8.** `pct_change()` with gaps (halt on 3 days). What must you decide?

<details class="answer">
<summary>Solution</summary>

Whether the return over the gap belongs to *one* day. Do not fill first and then pretend that the days were quiet.

</details>
