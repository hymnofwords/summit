# Lab solution

### Part 1

1. The five orders:

| # | Gross | Net, worst case | Result |
|---|---|---|---|
| 1 | 7,500 | 7,500 | sent |
| 2 | 15,500 | 7,500 | sent |
| 3 | 17,500 | 9,500 | **refused**: old price |
| 4 | 19,500 | 11,500 | **refused**: leverage 19,500 ÷ 30,000 = 0.65 |
| 5 | 25,500 | 17,500 | **refused**: order size, gross, net and leverage |

For order 2 the worst net is still 7,500: the purchase of X may fill while the sale of Y does not. Order 5 costs 10,000, more than one order may.

2. Cash 30,000 − 5,000 = **25,000**. The other 50 X can still cost **2,500**, so that is reserved. Free: **22,500**.
3. The leverage limit allows 0.6 × 30,000 = 18,000, so it is stricter than 20,000. The two are equal at 20,000 ÷ 0.6 = **33,333**. Above that wealth the gross limit is the stricter one.

### Part 2

4. Halt this strategy, ask to cancel the rest of order 1, and write down the problem with a name and a time. Without the sale of Y you simply own X. A fall of the whole market now hurts you, and that was not the plan.
5. Cash 25,000 − 30 × 49.90 = **23,503.00**. Shares **130 X**. The 20 X that are left can still fill, so **1,000** stays reserved.
6. The list of fill IDs must have been saved before the crash. Then E2 is known and ignored. Without it the books would show 160 X.

### Part 3

7. **No.** Cash, shares and the open order match. But the cancel has not been answered, so the position can still change. The cause is not settled, and no person has agreed.
8. What to do about the missing hedge: find another one, or sell X. Then a named person agrees, and you start small. Matching books tell you **where** you are. They do not tell you whether you want to be there.

### Part 4

9. Wealth: 23,503 + 130 × 42 = 28,963. The loss is **1,037**, above the limit of 1,000.

| Order | Result |
|---|---|
| buy 10 X | refused: adds risk |
| sell 200 X | refused: it would end 70 short |
| sell 130 X | **allowed**: it only reduces |

10. Both can fill, and then you are **130 short**. The check must count the waiting sale: after it nothing is left to reduce, so the second order is new risk.

The first version of our own program had this mistake, and passed every other test.
