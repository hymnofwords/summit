# Lab solution

### Part 1

1. The matches:

| Decision | Signal | Age | Note |
|---|---|---|---|
| A 10:05 | 5 | 3 min | |
| A 10:12 | 5 | 10 min | message 3 has the same time, so it does not count |
| A 10:15 | 6 | 3 min | message 5 is newer but describes 10:00 |
| A 10:21 | 6 | 9 min | |
| A 10:23 | 3 | 1 min | message 7 came after message 6 |
| B 10:24 | nothing | | 9 is 11 minutes old |

2. A at **10:15** and **10:21** both become 4, the late correction of an old number. It was published last, but it says nothing about 10:10.
3. **8**, which belongs to B.
4. **None.** It is published after every decision.

### Part 2

5. **01:40** and **01:10**. The clock readings give −30 minutes. The real gap is +30.
6. The first bar closes at **51** and is stamped **10:05**. The second bar holds the trade at 10:05:00, has 58 so far, and is stamped **10:10**.
7. **Nothing.** The signal is more than three days old.

### Part 3

8. (36 + 30 + 39) ÷ 3 = **35**. Without the shift, the row for day 6 shows 37, which contains day 6 itself.

A good check: change a later value to something absurd, run everything again, and confirm that no earlier match or average moved.
