# Lab solution

### Part 1

1. One step for the input is 1.0 ÷ √100 = 0.1, so the alarm rings above 4.3 or below 3.7.

| Days | Rule | Likely name |
|---|---|---|
| 6 | 140 of 500 rows missing, 28% | outage |
| 11 to 20 | input 4.4 or more steps away | changed market |
| 16 to 20 | more than 10 days since training | old model: the training that should have run on day 11 did not |
| 17 | clock wrong by 20 seconds | wrong clock |

Day 3 is 2.1 steps away. That is not an alarm, and 1 day in 20 will look like this.

2. From the inputs: on **day 11**, with 5.2 steps. From the results: hardly at all. The average falls from 5.3 bp in the first ten days to −0.9 in the last ten. The difference of 6.2 is about 2 steps of luck (one step is 3.1), and it is known only after day 20.

### Part 2

3. The average on paper is 44 ÷ 20 = **2.2 bp**. The gap is 7.8. Extra costs are 5.5 − 4.0 = 1.5. Explained: 2.0 + 1.5 + 3.0 = 6.5. **Not explained: 1.3 bp.**

### Part 3

4. Use the **backup**, because it fits the fingerprint. Keep the other file as evidence and find out who changed it, and when. Probably somebody "repaired" it afterwards. That is exactly why you must not play the day again with it.
5. The day:

| | |
|---|---|
| 300 X from the day before, 40.00 to 37.00 | −900 |
| F31: 200 X, 41.50 to 37.00 | −900 |
| Fee | −20 |
| Total from our log | −1,820 |
| F30: 20 X, 41.00 to 37.00, **missing in our log** | −80 |
| **Total, as the broker says** | **−1,900** |

The shares agree as well: 300 + 200 + 20 = 520.

6. It seemed to be **−5 seconds** old. The true time was 11:20:18, so it was **15 seconds** old.
7. Release 4 refuses an age of −5 seconds. Then F31 does not happen: −900 − 80 = **−980**. The missing check cost 920.
8. For example:

| Unknown | How to find out | What it can cost | Who |
|---|---|---|---|
| Why did F30 not reach our log? | look for a gap in the numbers of the broker's messages | every fill in that gap | a name, today |
| Who changed the price file? | the history of the folder | trust in every other file | a name, this week |
| Since when was the clock wrong? | the log of the time service | all orders since then | a name, today |
| Why was the check removed in release 5? | the record of the release | the same fault again | a name, before release 6 |

9. A price that is **20 seconds** old appears to have an age of 0 and passes. Every true age from 19.5 to 22 seconds does. A fresh price seems to be −20 seconds old and is refused. So release 4 with this clock refuses the good prices and accepts some old ones. The clock must be repaired too.
10. Fingerprints of release 4 checked. Day 17 played again, and the order refused. An ordinary day played again, with the same orders as before. Clock right and watched. Our books corrected by F30, and 520 X, cash and open orders match the broker's. A decision on the 200 X that release 5 bought. The model trained again, since it is 12 days old. A named person agrees, and the first day is small.

### Part 4

11. The original file, the backup, the "repaired" copy, tables made from it, laptops, notebooks and emails. You would like to keep the record of the release with the fingerprints, your orders and fills, and this report. Check first whether the contract allows it, and whether you have to keep trade records. Afterwards you can still show **which** file was used, if someone else has it. You can no longer play day 17 again yourself.
