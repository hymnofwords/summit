"""G07 lab: split the cost of a partly filled order, count the spread once, and size a strategy.

Money is in exact fractions. Standard library only. Run from the Summit folder:
    python learn/quant/topics/G07/lab/shortfall_lab.py
"""

from fractions import Fraction as F


def shortfall(side, wanted, decision, arrival, fills, end, fees):
    """Positive parts are costs. side is +1 for a buy and -1 for a sell."""
    filled = sum(q for q, _ in fills)
    assert side in (1, -1) and 0 <= filled <= wanted
    return {
        "delay": side * filled * (arrival - decision),
        "execution": sum(side * q * (p - arrival) for q, p in fills),
        "fees": fees,
        "missed": side * (wanted - filled) * (end - decision),
    }


def shortfall_from_accounts(side, wanted, decision, fills, end, fees):
    """Separate check: compare two accounts at the end, with no parts at all."""
    ideal = side * wanted * end - side * wanted * decision
    cash = -sum(side * q * p for q, p in fills) - fees
    shares = side * sum(q for q, _ in fills)
    return ideal - (cash + shares * end)


def order_fee(shares, per_share, minimum):
    return max(minimum, shares * per_share)


def impact_bp(share_of_volume, at_one_percent):
    """Square-root model: the rate at 1% of daily volume, scaled."""
    return at_one_percent * (share_of_volume / 0.01) ** 0.5


def capacity(gross, fixed, impact, size):
    """Impact is `impact` bp at `size`, growing with the square root. Returns best and break-even size."""
    room = gross - fixed
    profit = lambda s: s * (room - impact * (s / size) ** 0.5) / 10_000
    break_even = size * (room / impact) ** 2
    best = break_even * 4 / 9
    # Separate check of the 4/9 by trying many sizes.
    tried = max((break_even * k / 5000 for k in range(5001)), key=profit)
    assert abs(tried - best) < break_even / 2000
    return best, profit(best), break_even


def show(name, parts):
    print(name + ": " + ", ".join(f"{k} {float(v):.2f}" for k, v in parts.items()) + f", total {float(sum(parts.values())):.2f}")


def main():
    # The lab order: sell 200, decided at 50.00.
    fills = [(80, F("49.85")), (40, F("49.80"))]
    for name, end in (("falls to 49.60", F("49.60")), ("rises to 50.30", F("50.30"))):
        parts = shortfall(-1, 200, F(50), F("49.90"), fills, end, F(6))
        assert sum(parts.values()) == shortfall_from_accounts(-1, 200, F(50), fills, end, F(6))
        show(name, parts)
    parts = shortfall(-1, 200, F(50), F("49.90"), fills, F("49.60"), F(6))
    half_spread = 120 * (F("49.90") - F("49.87"))
    print(f"execution {float(parts['execution']):.2f} = half spread {float(half_spread):.2f} + the rest {float(parts['execution'] - half_spread):.2f}")

    # Buy and sell of the same shape must mirror each other.
    buy = shortfall(1, 100, F(100), F(101), [(60, F(102))], F(103), F(20))
    sell = shortfall(-1, 100, F(100), F(99), [(60, F(98))], F(97), F(20))
    assert buy == sell and sum(buy.values()) == 260

    # A round trip of 100 shares at 99.95 and 100.05, fee 1 each way.
    at_quotes = 100 * (F("100.05") - F("99.95")) + 2
    at_mid = 100 * 0 + 2 * 100 * F("0.05") + 2
    assert at_quotes == at_mid == 12

    print("fee on 30 shares at 0.02 each, minimum 1.50:", float(order_fee(30, F("0.02"), F("1.50"))))
    small, large = impact_bp(0.01, 5), impact_bp(0.16, 5)
    print(f"impact at 1% and 16% of volume: {small:.1f} and {large:.1f} bp, money ratio {16 * large / small:.0f}")
    best, profit, break_even = capacity(gross=10, fixed=3, impact=2, size=50_000)
    print(f"best size {best:,.0f} earns {profit:.2f}; break-even size {break_even:,.0f}")
    print("G07 shortfall_lab.py PASS")


if __name__ == "__main__":
    main()
