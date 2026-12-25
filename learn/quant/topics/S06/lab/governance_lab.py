"""S06 lab: a paper month with an outage, a changed market, an old model and a wrong clock.

One bad day is rebuilt from fingerprints and logs, the release is taken back, and old data is deleted.
All data is invented. Standard library only. Run from the Summit folder:
    python learn/quant/topics/S06/lab/governance_lab.py
"""

import hashlib
import json
import tempfile
from math import sqrt
from pathlib import Path
from statistics import mean

# Day, rows received of 500, mean of the input, days since training, clock difference in seconds, result in bp.
MONTH = [
    (1, 498, 4.05, 1, 0.1, 8), (2, 500, 3.92, 2, 0.2, -5), (3, 497, 4.21, 3, 0.1, 14), (4, 499, 4.02, 4, 0.1, 3),
    (5, 500, 3.88, 5, 0.3, 9), (6, 360, 4.06, 1, 0.2, 0), (7, 498, 3.97, 2, 0.1, 12), (8, 500, 4.11, 3, 0.2, -4),
    (9, 496, 3.95, 4, 0.1, 10), (10, 499, 4.08, 5, 0.1, 6), (11, 500, 4.52, 6, 0.2, 2), (12, 498, 4.47, 7, 0.1, -9),
    (13, 497, 4.61, 8, 0.2, 5), (14, 500, 4.44, 9, 0.1, -3), (15, 499, 4.55, 10, 0.3, 6), (16, 498, 4.49, 11, 0.2, 4),
    (17, 500, 4.58, 12, 20.0, -19), (18, 499, 4.51, 13, 0.1, 0), (19, 500, 4.46, 14, 0.2, 3), (20, 498, 4.54, 15, 0.1, 2),
]
TRAINED_MEAN, TRAINED_SPREAD, SAMPLE = 4.0, 1.0, 100


def alarms(row):
    """Return the names of all rules that a day breaks. The rules were fixed before the month began."""
    _, rows, value, age, clock, _ = row
    error = abs(value - TRAINED_MEAN) / (TRAINED_SPREAD / sqrt(SAMPLE))
    tests = {"missing rows": (500 - rows) / 500 > 0.05, "input moved": error > 3, "old model": age > 10, "clock": clock > 1}
    return [name for name, bad in tests.items() if bad]


def fingerprint(data):
    return hashlib.sha256(data).hexdigest()


def check_v4(age):
    """Older release: at most two seconds old, and hardly ever from the future."""
    return -0.5 <= age <= 2


def check_v5(age):
    """Newer release: a price from the future passes."""
    return age <= 2


def day_result(fills, held=300, before=40.0, close=37.0):
    return held * (close - before) + sum(q * (close - p) - fee for _, q, p, fee in fills)


def main():
    print("part 1: the month")
    for row in MONTH:
        if alarms(row):
            print(f"  day {row[0]}: {', '.join(alarms(row))}")
    first, second = [r[5] for r in MONTH[:10]], [r[5] for r in MONTH[10:]]
    print(f"  average result: days 1 to 10 {mean(first):.1f} bp, days 11 to 20 {mean(second):.1f} bp, all {mean(first + second):.1f} bp")

    print("part 2: the gap")
    expected, paper = 10.0, mean(first + second)
    parts = {"delay": 2.0, "extra costs": 5.5 - 4.0, "missed trades": 3.0}
    print(f"  gap {expected - paper:.1f}, explained {sum(parts.values()):.1f}, not explained {expected - paper - sum(parts.values()):.1f} bp")

    print("part 3: day 17")
    good_file = b"time,X\n11:19:40,41.50\n11:20:03,41.50\n"
    with tempfile.TemporaryDirectory() as folder:
        file, copy = Path(folder, "prices.csv"), Path(folder, "backup.csv")
        copy.write_bytes(good_file)
        file.write_bytes(good_file + b"11:20:10,39.10\n")          # somebody repaired it the next day
        record = {"release": 5, "prices": fingerprint(good_file), "go_back_to": 4}
        print("  price file fits its fingerprint:", fingerprint(file.read_bytes()) == record["prices"])
        print("  backup fits:", fingerprint(copy.read_bytes()) == record["prices"])
        file.write_bytes(copy.read_bytes())

        own = [("F31", 200, 41.50, 20)]
        broker = [("F30", 20, 41.00, 0), *own]
        print(f"  result from our fills {day_result(own):,.0f}, broker {day_result(broker):,.0f}, difference {day_result(broker) - day_result(own):,.0f}")
        missing = [f for f in broker if f not in own]
        print("  fills the log does not have:", missing)
        assert 300 * -3 + 200 * -4.5 - 20 == day_result(own) and 20 * -4 == day_result(broker) - day_result(own)

        stamp, ours, behind = 11 * 3600 + 20 * 60 + 3, 11 * 3600 + 19 * 60 + 58, 20
        shown, real = ours - stamp, ours + behind - stamp
        print(f"  age of the price: {shown} s by our clock, {real} s in truth")
        for name, check in (("release 5", check_v5), ("release 4", check_v4)):
            fills = [f for f in broker if f[0] == "F30" or check(shown)]
            print(f"  {name}: order {'sent' if check(shown) else 'refused'}, day {day_result(fills):,.0f}")
        assert not check_v4(real) and not check_v5(real) and check_v4(0.4)
        assert check_v4(20.5 - behind)      # an old price that looks fresh: going back does not repair the clock
        print("  shares after going back:", 300 + sum(f[1] for f in broker), "and not", 300 + 20)

        # End of the contract for the price data: every copy goes, the record stays.
        kept = Path(folder, "record.json")
        kept.write_text(json.dumps(record), encoding="utf-8")
        for path in (file, copy):
            path.unlink()
        left = sorted(p.name for p in Path(folder).iterdir())
        print("part 4: files left:", left)
        assert left == ["record.json"]

    # A fingerprint does not hide something that can be guessed.
    secret = fingerprint(b"4711")
    assert next(n for n in range(10_000) if fingerprint(f"{n:04d}".encode()) == secret) == 4711
    print("  a four-digit number was found again from its fingerprint")
    print("S06 governance_lab.py PASS")


if __name__ == "__main__":
    main()
