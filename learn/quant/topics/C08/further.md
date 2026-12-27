# Going further · Every euro has two ends

*Optional. This sheet goes deeper than the five lessons and does not count towards completing the topic.*

### C08.03.b · One trade, seen from both sides

You buy 3 futures contracts at 50.20, 100 units each. Somebody sells them to you. Between you stands the clearing house. What flows where in the next three days?

A trade is easy to misjudge if you only look at your own account. So write down **every** flow with a sender and a receiver. Then there is a check that never lies: what one pays, another receives. *All sums together must be zero.*

Initial margin 400 per contract, minimum 300, fee 1.50 per contract and direction. Settlement prices: 50.60, 48.90, 49.70.

```output
day 1: settlement 50.60, variation +120.00 for the buyer; margin accounts {'buyer': '1320.00', 'seller': '1080.00'}
day 2: settlement 48.90, variation -510.00 for the buyer; margin accounts {'buyer': '1200.00', 'seller': '1590.00'}
day 3: settlement 49.70, variation +240.00 for the buyer; margin accounts {'buyer': '1440.00', 'seller': '1350.00'}
```

**Day 1.** (50.60 − 50.20) × 300 = +120 for the buyer, −120 for the seller. The clearing house passes it through.

![On day 2 the buyer pays 510 to the clearing house, which passes it to the seller; the buyer also tops up 390.](figures/flows.svg)

**Day 2.** (48.90 − 50.60) × 300 = −510. The buyer's account would be at 1,320 − 510 = 810, below the minimum of 900. **Margin call:** top up to the *initial* amount of 1,200, that is 390.

**Day 3.** +240. Both positions are closed.

### The reconciliation

```output
buyer : paid in 1590.00, got back 1440.00, fees 9.00, result -159.00; from the prices -159.00
seller: paid in 1200, got back 1350.00, fees 9.00, result +141.00; from the prices +141.00
clearing house keeps: 0.00 | broker: 18.00 | buyer + seller + broker = 0.00
```

Three independent ways, one result:

1. **The accounts:** the buyer paid in 1,590 and got back 1,440, minus 9 in fees: −159.
2. **The prices:** (49.70 − 50.20) × 300 = −150, minus 9: −159 ✓.
3. **The other side:** −159 + 141 + 18 (the broker) = 0 ✓, and the clearing house keeps nothing.

> [!watch] The 1,590 is not a loss
> Of the money that left the buyer's bank account, most came back. Margin is a *deposit*. Whoever enters it as a cost in the profit statement reports −1,599 on day 3 instead of −159. The reverse is just as dangerous: a small loss at the end does not mean that 390 did not have to be available on the *evening of day 2*. Many traders with a correct opinion fail precisely there (J06).

### In code

Two rules make the program reliable. Every flow is a row (day, from, to, amount, reason), and nobody's balance is changed without such a row. And amounts are `Decimal`, not `float` (B06.01): the check compares to **exactly** zero, and with binary fractions 0.1 + 0.2 would already fail.

### Exercises

**1.** On which day and by how much would the *seller* have received a call if the price had settled at 51.40 on day 1?

<details class="answer">
<summary>Solution</summary>

Loss (51.40 − 50.20) × 300 = 360, account 840 < 900. Top up by **360** to 1,200, on day 1.

</details>

**2.** Your reconciliation shows a total of +3.00 instead of 0. Where do you look first?

<details class="answer">
<summary>Solution</summary>

At a fee: 3.00 is 2 × 1.50. Probably a fee was booked on only one side, for example as the trader's expense but not as the broker's income. The *size* of a difference is often the best clue.

</details>

**3.** Prove: the total profit of buyer and seller before fees is zero, regardless of the settlement prices in between.

<details class="answer">
<summary>Solution</summary>

The buyer receives Σ(P_t − P_{t−1}) × 300 = (P_end − P_trade) × 300, since everything in between cancels. The seller receives the same with a minus sign.

</details>

**4.** Why does the clearing house require margin from *both* sides?

<details class="answer">
<summary>Solution</summary>

Because beforehand nobody knows who will lose. It guarantees both sides performance. If the loser fails, his margin has to cover the price move until the position has been closed out.

</details>

### The whole program

Run it with `python learn/quant/topics/C08/lab/further.py` from the project folder. Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""One futures position, two traders and the clearing house: every cash flow, and the sums that must be zero."""
from decimal import Decimal as D

UNITS, SIZE = 3, 100                                        # contracts, units per contract
TRADE, SETTLE, FEE = D("50.20"), [D("50.60"), D("48.90"), D("49.70")], D("1.50")
MARGIN, MINIMUM = D("400"), D("300")                        # per contract

flows = []                                                  # (day, from, to, amount, reason)
account = {"buyer": MARGIN * UNITS, "seller": MARGIN * UNITS}
for who in account:
    flows += [(1, who, "clearing", MARGIN * UNITS, "initial margin"), (1, who, "broker", FEE * UNITS, "fee")]
before = TRADE
for day, price in enumerate(SETTLE, 1):
    change = (price - before) * SIZE * UNITS
    winner, loser = ("buyer", "seller") if change > 0 else ("seller", "buyer")
    flows += [(day, loser, "clearing", abs(change), "variation"), (day, "clearing", winner, abs(change), "variation")]
    account[winner] += abs(change)
    account[loser] -= abs(change)
    for who in account:
        if account[who] < MINIMUM * UNITS:
            top_up = MARGIN * UNITS - account[who]
            flows.append((day, who, "clearing", top_up, "margin call"))
            account[who] += top_up
    print(f"day {day}: settlement {price}, variation {change:+} for the buyer; margin accounts", {k: str(v) for k, v in account.items()})
    before = price
last = len(SETTLE)
for who, amount in account.items():
    flows.append((last, "clearing", who, amount, "margin back"))
    flows.append((last, who, "broker", FEE * UNITS, "fee"))


def net(who):
    return sum((a if t == who else -a) for _, f, t, a, _ in flows if who in (f, t))


# In this ledger the variation is booked on the margin account at the clearing house
paid_in = {w: sum(a for _, f, _, a, why in flows if f == w and why in ("initial margin", "margin call")) for w in account}
for who, sign in (("buyer", 1), ("seller", -1)):
    trade = sign * (SETTLE[-1] - TRADE) * SIZE * UNITS
    result = account[who] - paid_in[who] - 2 * FEE * UNITS
    print(f"{who:6}: paid in {paid_in[who]}, got back {account[who]}, fees {2 * FEE * UNITS}, result {result:+}; from the prices {trade - 2 * FEE * UNITS:+}")
    assert result == trade - 2 * FEE * UNITS
total = sum(account[w] - paid_in[w] for w in account)
print("clearing house keeps:", -total, "| broker:", 4 * FEE * UNITS, "| buyer + seller + broker =", sum(account[w] - paid_in[w] - 2 * FEE * UNITS for w in account) + 4 * FEE * UNITS)
```

</details>
