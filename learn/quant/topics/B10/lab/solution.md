# Lab solution

**Step 1.** Store `study.py` and `data/tiny.csv`: both are small, and the invented rows let anyone run the test. Keep the other three out. `returns.csv` is licensed and very large. `broker_key.txt` is a secret, and Git keeps old versions, so deleting it later is not enough. `mean_chart.png` can be made again by the script.

**Step 2.**

| Line | Problem |
|---|---|
| `open("data/tiny.csv")` | works only when you start in the `study` folder |
| `random.choice(values)` | no seed, so the draws differ on every run |
| `datetime.datetime.now()` | the output differs on every run |
| `C:/Users/dana/...` in the last line | true on one computer only, and it shows a private folder name |

There are also no checks: a file with no rows fails with a division by zero, and a wrong column order would go unnoticed.

**Step 3.** One good answer:

- `load(path)` reads the file, checks the two column names, returns the rows and the SHA-256 of the file.
- `calculate(rows, seed)` uses `random.Random(seed)` and returns the metrics. It reads no files and prints nothing.
- `main()` takes `--in`, `--out` and `--seed`, calls the other two and writes the manifest.

**Step 4.** Mean: (0.012 − 0.004 + 0.007 + 0.001) / 4 = 0.016 / 4 = **0.004**. The differences from the mean are 0.008, −0.008, 0.003 and −0.003. Their squares add up to 0.000146. Divided by 3 and square-rooted, that gives **0.006976**. A tolerance of 1e-9 is fine if you use enough digits in the expected value; with 0.006976 use 1e-6.

**Step 5.** The manifest should hold the script version, Python version, input file name, input hash, seed, metrics and output hash.

| What changes | input name | input hash | seed | mean | resampled mean | output hash |
|---|---|---|---|---|---|---|
| run from another folder | same | same | same | same | same | same |
| the CSV file gets a new name | **changes** | same | same | same | same | same |
| another seed | same | same | **changes** | same | **changes** | **changes** |
| 0.007 becomes 0.006 | same | **changes** | same | **changes** | **changes** | **changes** |

This assumes that the output hash covers the metrics and the seed, but not the file name. If your hash covers the whole manifest, a new file name changes it too. Two seeds could also give the same resampled mean by chance.

**Step 6.** They can see that the input hash, the script version and the mean agree, so the data and the fixed part of the calculation are the same. They cannot tell whether the resampled mean differs because of another seed or because of a fault. The seed belongs in the manifest.

**Check your own work.** The finished script resamples 200 times instead of once, so its resampled mean will not match yours. The mean, the standard deviation and the table must match.

### Step 7 · Conflicting duplicate audit

Naive `drop_duplicates(subset=["date"], keep="first")` keeps `0.007` and drops `0.015` silently, leaving no trace that the vendor disagreed with itself. A keyed audit groups by `date`: if all rows agree, keep one; if any value differs (`0.007 != 0.015`), move **both** rows to a quarantine/rejection log with reason `conflicting_duplicate` and exclude `2026-11-11` from release until the official revision settles the value.

Step 8 is left open for your own run.
