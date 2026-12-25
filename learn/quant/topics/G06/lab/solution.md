# Lab solution

| No. | Cash | Reserved | Free | Shares |
|---|---|---|---|---|
| Start | 2,000 | 0 | 2,000 | 0 |
| 1 | 2,000 | 720 | 1,280 | 0 |
| 2 | 2,000 | 1,820 | 180 | 0 |
| 3 | 2,000 | 1,820 | 180 | 0 |
| 4 | 2,000 | 1,820 | 180 | 0 |
| 5 | 1,705 | 1,520 | 185 | 5 |
| 6 | 1,705 | 1,520 | 185 | 5 |
| 7 | 1,705 | 1,520 | 185 | 5 |
| 8 | 1,705 | 1,520 | 185 | 5 |
| 9 | 1,525 | 1,340 | 185 | 8 |
| 10 | 1,525 | 1,100 | 425 | 8 |
| 11 | 1,525 | 1,300 | 225 | 8 |
| 12 | stop | | | |
| 13 | 1,525 | 200 | 1,325 | 8 |

### Questions

1. At **event 11**. R needs 200. At event 3 only 180 is free. At event 7 the cancel has been asked for but not confirmed, so free is still 185. The confirmation at event 10 releases 4 × 60 = 240.
2. Filled **8**, cancelled **4**, working **0**. 8 + 4 = 12.
3. **Stop.** x2 is already booked with 3 shares, and now it says 4. Booking it would take another 240 of cash for shares you probably do not have. Find out which version is right before trading on. Event 13 is only a question to the exchange, so it is still allowed.
4. Q might be live. If you use its 1,100 and Q then fills, you owe money you do not have.
5. 9 − 3 − 4 = **2** unexplained, and **60** stays reserved until the missing message arrives.
6. x2 looks new and is booked a second time. Cash, shares and the ID must be saved in one step.

In event 5, free cash rises by 5: the shares cost 59 and 60 had been set aside for each.
