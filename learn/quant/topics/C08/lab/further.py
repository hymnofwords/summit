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
