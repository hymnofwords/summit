# Lab solution

### Part 1

1. **No.** The copy has not reached change 80, so it does not contain your last fill, nor changes 79 and 81. It would show too much or too little free cash.
2. **Three**: 79, 80 and 81. The broker's list of fills and open orders still has what belongs to them.

### Part 2

3. **650** if the withdrawal is written last, **860** if the deposit is written last. The right answer is 800 − 150 + 60 = **710**.
4. Both read 800 with version 1. The first write succeeds and makes it version 2. The second asks for version 1, finds none, and changes **0 rows**. That program reads again, sees the new cash, works out its change again and writes with version 2. The result is 710 in either order.

### Part 3

5. The answers:

| # | Answer | Cash afterwards |
|---|---|---|
| 1 | accepted | 3,800 |
| 2 | accepted: the ledger has not heard of owner 5 yet | 3,300 |
| 3 | accepted, the highest number is now 5 | 3,300 |
| 4 | accepted | 2,400 |
| 5 | **refused**, 4 is lower than 5 | 2,400 |
| 6 | K3 is already known, nothing changes | **2,400** |

Three orders are booked: K1, K2 and K3. Check: 5,000 − 1,200 − 500 − 900 = 2,400.

6. It believes in 3,800, while the ledger holds 3,300. It is **500** too high, exactly the cost of K2. Announce first, then read.
7. Mark K1 as unknown and keep 1,200 reserved. Ask for K1 by its ID. If it is known, use that answer and send nothing. If it is unknown, it may still be on its way. Send it again with the same ID K1 only if the broker refuses a second order with the same ID, or has confirmed that the first cannot arrive any more. Otherwise a person asks the broker.

### Part 4

8. The machine falls behind by 500 a second, so **10,000** are waiting after 20 seconds. Then it catches up by 800 − 300 = 500 a second and needs another **20 seconds**. For most of those 40 seconds its prices were old.

If you wrote a program, add up the accepted costs in a separate place and compare them with the cash. The two should never differ.
