# Lab solution

**Step 1.** 8 rows, 1 blank price, no repeated pair.

**Step 2.**

| Symbol | Open days without a price |
|---|---|
| LUMO | 11 November (a blank cell) |
| NOVA | 10, 11, 12 and 13 November (no rows at all) |

Counting blanks finds 1 missing price. There are 5. The four NOVA gaps only show up when you compare the rows with the list of open days. The weekend is not missing, because no price was expected.

**Step 3.** Unit SIM, as of 2026-11-16.

| Symbol | Prices | Missing open days | Mean | Median | Std | Min | Max |
|---|---:|---:|---:|---:|---:|---:|---:|
| LUMO | 5 | 1 | 29.76 | 29.40 | 1.486 | 28.20 | 31.60 |
| NOVA | 2 | 4 | 7.35 | 7.35 | 0.212 | 7.20 | 7.50 |

The finished script prints `n_missing` as 0 for NOVA, because that column counts blank cells only. This is the weakness from step 2, and it is why the script also prints the open days without a price.

**Step 4.** Two pieces: 9 to 10 November, and 12 to 16 November. The line breaks at the 11th. The 13th and the 16th are joined, because no open day lies between them. A good label set: title `LUMO closing price`, axes `Date` and `Price (SIM)`, note `as of 2026-11-16 · 5 prices · 1 missing`.

**Step 5.** The frozen input file and its checksum, the as-of date, the unit, the list of open days, the sort key (date, then symbol), the rule for repeated rows, the rule for the standard deviation, and the number of decimals shown.

**Step 6.** New row last: 7.50 is kept and the mean is (7.20 + 7.50) / 2 = **7.35**. New row first: 7.90 is kept and the mean is (7.20 + 7.90) / 2 = **7.55**. Sorting does not help, because both rows have the same date and symbol. The report should stop and show both rows. Somebody has to find out which price is right.

**Check your own work.** Shuffle your rows and repeat step 3. No number may change.
