# Lab solution

### 1. The three books, 50 on each name

| Book | Long | Short | Net money | Net beta money | Blocked |
|---|---|---|---|---|---|
| Momentum | A, B | F, E | 0 | 50 × (2.9 − 1.4) = **+75** | F |
| Value | F, D | A, B | 0 | 50 × (1.5 − 2.9) = **−70** | none, F is bought |
| Reversal | F, D | A, C | 0 | 50 × (1.5 − 2.7) = **−60** | none |

All three are balanced in money. None is balanced in market risk. If the market rises by 1%, the momentum book gains 0.75 and the value book loses 0.70, whatever the signals do.

Note also that A is bought by one book and sold by the other two. Run together, they would partly trade against each other.

### 2. When F cannot be borrowed

| Momentum book | Net money | Net beta money |
|---|---|---|
| on paper, short E and F | 0 | +75 |
| F simply missing | **+50** | **+105** |
| D instead of F | 0 | 50 × (2.9 − 1.7) = **+60** |

Leaving the short out quietly turns a balanced book into a bet on the market. And F was the weakest share of all, the one the signal wanted most. A test that shorts it anyway earns money you could not have earned. Write the failed borrow into the log.

### 3. Beta neutral

The shorts E and D carry 50 × 0.8 + 50 × 0.9 = 85 of beta money. The average beta of A and B is 1.45. So the longs must be 85 ÷ 1.45 = **58.6 in total**, 29.3 each.

Now the beta is 0, and the money is not: 58.6 long against 100 short. You cannot have both with equal amounts per name. Decide which one you want, and remember that the betas are only estimates.
