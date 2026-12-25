# Lab · Six days, two engines

| Day | Open | Close |
|---|---|---|
| 0 | 50 | 50 |
| 1 | 51 | 52 |
| 2 | 53 | 52 |
| 3 | 52 | 49 |
| 4 | 48 | 51 |
| 5 | 52 | 50 |

After each close: if the price rose, own **10** shares. If it fell, be short 10. If it did not change, own **nothing**. Orders fill at the next open. The fee is **0.10 per share**. You start with 1,000 in cash and no shares. Borrowing is allowed.

### Part 1: agree

1. Write the wanted position after each close. Day 2 is the one to be careful with.
2. Build the event table: fill, cash, shares and wealth for each day.
3. Build the column version: overnight part, day part and fee. Compare day by day.
4. Do both again for "always own 10".

### Part 2: break it

5. Fill each order at the same close it was decided on. How different is the result, and why could you not have traded it?
6. Use each wanted position one day too early. On which day do the two tables first differ?
7. Change the last close to 500. Which of your orders change?

### Part 3: when money runs out

8. You have 200 in cash. The rule wants 10 shares, the open is 31, the fee is 0.10 per share and the close is 33. Give shares, cash and wealth under "refuse", "cap" and "borrow".
9. Next day you try to sell what you hold, and only half fills. What do you own, and what must your next order start from?

**Hand in:** both tables, the first differing day from step 6 with its cause, and the three outcomes from step 8.

### One market, eight topics

Shared market order timing and restart (KITE/LARK, 2 to 13 March 2026):

- After Day 3 close (KITE 104, LARK 42; 2-day returns both positive): orders decided to buy **38 KITE** and **95 LARK** at Day 4's open.
- Day 4 open fills: **F1** (+38 KITE @ 101.05), **F2** (+60 LARK @ 42.55).
- Day 9 open (selling 76 KITE): **F3** (−40 KITE @ 52.45), process restarts, **F3** arrives again, then **F4** (−36 KITE @ 52.45).

1. What happens to KITE's position on Day 9 if F3 is booked twice instead of ignored?
2. Why must Day 3's buy orders execute at Day 4's open and never at Day 3's close?
