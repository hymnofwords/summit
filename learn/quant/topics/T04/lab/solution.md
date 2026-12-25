# Lab solution

### Part A

1. Ordinary weeks: 5 ÷ (1 + 4 × 0.20) = **2.78**. Bad weeks: 5 ÷ (1 + 4 × 0.80) = **1.19**. When it matters most, there is about one bet.

### Part B

One Z contract is worth 27,500 dollars.

| Rule | X | Y | Z | Left over X, Y, Z | Gross | Net |
|---|---|---|---|---|---|---|
| 2. nearest | 4 | −4 | 3 | −10,000, +10,000, +7,500 | **402,500** | +42,500 |
| 3. never larger | 3 | −3 | 3 | +25,000, −35,000, +7,500 | **322,500** | +52,500 |

3. The nearest version breaks the limit of 400,000 by 2,500, although the targets themselves add up to only 390,000. The second version respects it.
4. Halved targets give 1.86, −1.89 and 1.64 contracts, so **1, −1, 1**. The gross falls from 322,500 to **107,500**, which is a cut of two thirds. With few contracts, "half" is often impossible.
5. X = 1, Y = −3, Z = 1: gross **197,500** and net **−72,500**. The portfolio was net long and is now net short, because the largest short could not be reduced. Possible answers: reduce X and Z only when Y opens, or hedge part of Y in a related market that is open. Write the choice down beforehand.

### Part C

6. Margin: 27,000 + 36,000 + 21,000 = **84,000**. Cover: 92,000, so 8,000 are spare. In the bad week the margin is **105,000** and the cover **80,000**: **25,000** are missing, before any loss on the positions.
7. 600,000 × 0.015 = **9,000** a year, or **1.8%** of the capital.

### Part D

8.

| | Cash | Percent | Running total |
|---|---|---|---|
| signal | +37,000 | +7.4 | 7.4 |
| financing | −8,000 | −1.6 | 5.8 |
| currency | +15,500 | +3.1 | 8.9 |
| trading costs | −4,500 | −0.9 | **8.0** |

Without the currency: 24,500, or **4.9%**.

### Failure case

Floor gives X = 3, Y = **−4**, Z = 3. For Y, −3.78 rounded down is −4, a position of −180,000 against a target of −170,000. For positive numbers floor and "toward zero" give the same answer, so tests with long positions pass. Every rounding test needs a negative target.

### Part E · An example of a record

This one is invented to show the form. It is not a result from the book.

| Line | Entry |
|---|---|
| Rule and parent | 6, slow trend long and short. Parent 5 |
| One change | short positions are allowed when the trend is down |
| Data | daily settlement prices and roll dates of 3 made-up markets |
| Times | decide after the close, order at the next open |
| Sizing | same yearly risk target for rules 5 and 6 |
| Costs | half a spread plus fee per contract, and the same with doubled costs |
| Compared with | rule 5 at the same risk |
| Should fail | when markets turn quickly in both directions |
| Conclusion | not replicated, made-up data only. No statement about real markets |

### How to check yourself

- Left over = target − position, so target = position + left over for each market.
- The four pieces of the bridge must add up to the change in the account.
- An experiment record has exactly one change against its parent. If you find two, split it.
