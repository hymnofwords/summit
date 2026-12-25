# Lab solution

**Part A.** Work backwards over (green, black) left, as in lesson 3.

2. The value is **17/20 = 0.85**. Draw first.
3. Green now pays 2. The states and the method stay; every value must be recomputed. The value becomes **15/4 = 3.75**. It is more than double, because a richer green also makes it worth continuing in more states.

**Part B.**

4. **No.** Each move changes the three counts by −1, −1 and +2. Those are all the same remainder when divided by 3, so the **differences** between trays, taken as remainders by 3, never change. 8, 13, 15 have remainders 2, 1, 0: all different. "36, 0, 0" has remainders all equal to 0.
5. **Yes.** 7, 13, 16 all have remainder 1, so the invariant does not forbid it, but you still have to show the moves. Take one from trays 1 and 3 into tray 2: 6, 15, 15. Then 15 times, take one from trays 2 and 3 into tray 1: 36, 0, 0. That is 16 moves.

**Part C.** Store the **first** place each running position appears. A later visit to position P closes a stretch that began where P − K was first seen.

```python
def longest(q, k=0):
    first = {0: 0}
    position = best = 0
    for i, x in enumerate(q, 1):
        position += x
        if position - k in first:
            best = max(best, i - first[position - k])
        first.setdefault(position, i)
    return best
```

6. Longest with net 0: **9**.
7. Longest with net 2: **7**.
8. One pass, O(n) time and O(n) memory. A two-loop version that sums every stretch is the referee.
