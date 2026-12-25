# Lab · Size a spread, then break it

You are planning three small trades on made-up contracts. Work by hand or in a spreadsheet.

**Trade 1, a two-contract spread.** You buy **1 A** and sell some B.

| Per contract | A | B |
|---|---|---|
| Notional value | 100,000 | 33,000 |
| Dollar volatility (typical daily gain or loss) | 1,500 | 550 |
| Standalone margin | 6,000 | 2,000 |

The daily moves of A and B have correlation 0.8.

**Trade 2, a butterfly.** Buy 1 at 100, sell 2 at 102, buy 1 at 104. Every contract costs 0.10 per side in fees and spread. One point is worth 1.

**Trade 3, a forward price.** Spot 100, interest 4% a year, storage 5% a year, delivery in half a year.

### Steps

1. Choose the whole number of B that comes closest to matching the risk of one A. Write the signed amount left over.
2. Calculate the spread's typical daily swing with the correlation of 0.8. Compare it with the amount left over and explain the difference.
3. Remove leg A, then leg B. For each case write the dollar volatility and the notional value you still hold. Which case is worse on each measure?
4. Add up the margin with no offset between the legs.
5. Butterfly: find the result when all three prices rise by 5, and when only the middle price falls by 0.6. Take off the cost of opening **and** closing.
6. Forward: calculate the price for a convenience yield of 1%, 5% and 20% a year. Before you calculate, write which ones will be above 100.

### Failure case

The middle order of the butterfly is rejected and both outer orders fill. All prices then fall by 5. Work out the result and write the rule that would have stopped you from holding this position.

### Hand in

- your numbers for steps 1 to 6, with units;
- the result of the failure case and your rule;
- two sentences: which of the figures above would you show first to someone who must approve the trade, and why?
