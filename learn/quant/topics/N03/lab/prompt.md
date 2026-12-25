# Lab · Build a payoff engine

Write a small program (or a careful spreadsheet) that takes a list of signed legs and reports the facts of the position at expiry.

A leg is: type (call, put or share), strike, quantity (plus bought, minus sold), price paid or received. Use 0 as the strike for a share. All options share one expiry. Ignore fees and interest.

Your engine must report:

- the kinks;
- the slope of the profit line below the lowest strike and above the highest;
- **every** break-even, including any stretch where the profit is exactly zero;
- the best and worst profit for prices from zero upwards, or "unlimited".

Do not find break-evens by trying many prices one at a time. Use the kinks and the end slopes.

Run it on these:

| | Legs (quantity, type, strike, at price) |
|---|---|
| A | +1 call 200 at 9.00; −1 call 220 at 3.00 |
| B | −1 put 190 at 5.50; −1 call 210 at 4.50 |
| C | +1 call 200 at 9.00; −2 call 210 at 5.50 |
| D | +1 share at 200; +1 put 190 at 5.50; −1 call 215 at 3.20 |
| E | −1 put 190 at 4.50; +1 call 210 at 4.50 |
| F | +1 call 200 at 9.00; −2 call 210 at 5.50; +2 call 230 at 1.50 |

Then:

1. Before running, predict how many break-evens each position has.
2. Check two of your break-evens by hand, leg by leg.
3. Someone asks your engine to handle "sell a 30-day call, buy a 90-day call". What should it do, and why?
