# Lab · A bad morning on a paper account

You start with **30,000** in cash and no positions. There are no fees.

| Limit | |
|---|---|
| One order | 9,000 at most |
| Gross, long plus short | 20,000 |
| Net, long minus short, either way | 15,000 |
| Leverage, gross divided by wealth | 0.6 |
| Free cash | must cover every buy |
| Age of the price | 1 second |
| Loss in one day | 1,000 |

Prices: X 50, Y 80, Z 20. Count waiting orders in the worst way: all buys fill and no sells, or all sells and no buys. For the gross, take the larger of the two for each stock.

### Part 1: may it go out?

Go through the orders one by one. A refused order leaves no trace.

| # | Order | |
|---|---|---|
| 1 | buy 150 X at 50 | then 100 of them fill at 50.00 |
| 2 | sell 100 Y at 80, as a hedge | waits |
| 3 | buy 100 Z at 20 | the price is 2 seconds old |
| 4 | buy 200 Z at 20 | fresh price |
| 5 | buy 500 Z at 20 | fresh price |

1. For each order give gross and net if it were sent, and **every** check that fails.
2. How much cash do you have after these steps, how much is reserved, and how much is free?
3. Which is stricter in this account, the gross limit or the leverage limit? At what wealth would that change?

### Part 2: things go wrong

4. The broker rejects order 2: nobody has Y to lend. What do you do at once, and why is order 1 suddenly a different kind of risk?
5. You have asked to cancel the rest of order 1. Before the answer comes, 30 X fill at 49.90 (fill E2). Give cash, shares and reserve.
6. Your program crashes and restarts, and the broker sends E2 again. What must be true for the books to stay right?

### Part 3: the gate

7. The broker reports 23,503.00 in cash, 130 X and one open order: 20 X. Prices are fresh. May you resume? List everything that is missing.
8. Order 1 is now confirmed as cancelled. What else has to be settled before you trade?

### Part 4: the limit that must let you out

9. X falls to 42. How large is today's loss? Decide for each order, alone: buy 10 X, sell 200 X, sell 130 X.
10. **Break it.** The sale of 130 X is waiting. A second order to sell 130 X arrives. Many programs let it pass, because "it reduces". What can happen?

**Hand in:** the table for step 1, the books after step 6, and your list for step 7. If you write a program, give it a second function that works out cash and shares from the fills alone.
