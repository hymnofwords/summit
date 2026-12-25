# Lab · Repair a script that only works on one computer

A colleague gives you a folder with these files:

```text
study/
  study.py
  data/returns.csv        licensed prices, 2 GB
  data/tiny.csv           four invented rows
  broker_key.txt          password for the broker
  mean_chart.png          made by study.py
```

This is `study.py`:

```python
import random, datetime
rows = open("data/tiny.csv").read().splitlines()[1:]
values = [float(r.split(",")[1]) for r in rows]
picks = [random.choice(values) for _ in range(4)]
print("mean", sum(values) / len(values))
print("resampled mean", sum(picks) / 4)
print("made at", datetime.datetime.now(), "from C:/Users/dana/study/data/tiny.csv")
```

And this is `tiny.csv`:

```text
date,ret
2026-11-09,0.012
2026-11-10,-0.004
2026-11-11,0.007
2026-11-12,0.001
```

You can do this on paper, or repair the script in your own Python.

1. Sort the five files into "store in Git" and "keep out of Git". Give a reason for each.
2. Find every line of the script that can give a different output on another run, from another folder or on another computer.
3. Rewrite the script as three parts: load and check, calculate, write. Pass in the input path, the output folder and the seed. Describing each part in one or two lines is enough if you do not write code.
4. Calculate the mean and the standard deviation (divide by n − 1) by hand. Use them as the expected values of a test. Choose a tolerance.
5. Write a manifest for the run. Then copy this table and mark which fields change in each case:

| What changes | input name | input hash | seed | mean | resampled mean | output hash |
|---|---|---|---|---|---|---|
| run from another folder | | | | | | |
| the CSV file gets a new name | | | | | | |
| another seed | | | | | | |
| 0.007 becomes 0.006 | | | | | | |

6. **Break it on purpose.** Leave the seed out of the manifest. A colleague gets the same mean and another resampled mean. What can they find out from the manifest, and what can they not?

**Hand in:** the two lists of files, the problem lines, your three parts, the hand-checked numbers, the manifest, the table and your answer to step 6.

### Step 7 · Conflicting duplicate audit (Project P1)

A late second row for **2026-11-11** arrives in `tiny.csv` with **`ret = 0.015`** (conflicting with the original **0.007**).

- Show why calling naive `drop_duplicates(subset=["date"], keep="first")` silently hides the conflict and keeps 0.007 without warning.
- Write a keyed duplicate rule that checks `(date)` for identical values: keep exact duplicates once, and **quarantine both conflicting rows** into a rejection log until the official revision arrives.

### Step 8 · Unanswered variation

A late duplicate for **2026-11-10** arrives with **`ret = +0.004`** (conflicting with −0.004), and **2026-11-12** is missing from the delivery. Record the quarantine entries, gap flag, and which downstream reports must wait.

### Empty-folder rerun checklist

- [ ] Copy your own script and fixed inputs into an empty folder, run it from scratch, and confirm every number matches your first run.
- [ ] Verify exact duplicates deduplicate once and conflicting duplicates quarantine **both** rows.
- [ ] Confirm no personal paths, secrets, or unpinned seeds appear in the manifest.
