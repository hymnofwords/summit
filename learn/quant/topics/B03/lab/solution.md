# Lab solution

**Step 1.** Row 4 goes. It has the same ID as row 2 and every other value is the same, so it is a repeat of one fill. Row 3 stays: it has the same side, quantity and price as row 2 but a different ID, so it is a second real fill.

**Step 2.** Row 8 is not safe. K9 was a sale of 2 in row 5 and is a sale of 3 in row 8. Stop and show both versions, for example: `conflicting duplicate for K9: had SELL 2 at 830, got SELL 3 at 830`. Neither version should be chosen silently.

**Steps 3 and 4.** Sorted: K2, K4, K5, K7, K8, K9. K4 and K5 share a time, and so do K7 and K8. The sequence number decides both ties.

| Window | Full sum | Running sum | Mean |
|---|---:|---|---:|
| K2, K4, K5 | 801 + 805 + 805 = 2411 | 2411 | 803.667 |
| K4, K5, K7 | 805 + 805 + 812 = 2422 | 2411 + 812 − 801 = 2422 | 807.333 |
| K5, K7, K8 | 805 + 812 + 815 = 2432 | 2422 + 815 − 805 = 2432 | 810.667 |
| K7, K8, K9 | 812 + 815 + 830 = 2457 | 2432 + 830 − 805 = 2457 | 819.000 |

**Step 5.** Bought 3 + 1 + 1 + 2 = 7, sold 1 + 2 = 3. The position is **+4**.

**Step 6.** K5 disappears together with the true repeat. Five fills are left, the rolling sums are 2418, 2432 and 2457, and the position is **+3**. The last two averages are the same as before, so the end of the chart looks right. The clues are the count of fills (5 instead of 6) and the position (3 instead of 4). Comparing your position with the broker's position would catch it.

**Check your own work.** Six IDs must survive step 1. Six prices with a window of 3 give 6 − 3 + 1 = 4 averages.
