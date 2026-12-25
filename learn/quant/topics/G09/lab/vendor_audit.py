"""G09 lab: compare two deliveries, decide what to release, and find every result that is now out of date.

Standard library only. Run from the Summit folder:
    python learn/quant/topics/G09/lab/vendor_audit.py
"""

import random

A = {
    "P": dict(id=101, dividend=0.50, days=250), "Q": dict(id=102, dividend=0.80, days=250),
    "R": dict(id=103, dividend=0.00, days=250), "S": dict(id=104, dividend=0.20, days=250),
    "T": dict(id=105, dividend=0.10, days=250),
}
B = {
    "P": dict(id=101, dividend=0.50, days=250), "Q": dict(id=102, dividend=0.95, days=250),
    "R": dict(id=207, dividend=0.00, days=250), "S": dict(id=104, dividend=0.20, days=251),
}
OPEN_DAYS = 250
RESULTS = {"test 1": ["P", "Q"], "test 2": ["S"], "report 1": ["test 1"], "report 2": ["test 2", "T"], "report 3": ["test 2", "R"]}


def compare(a, b, open_days):
    found = []
    for name in sorted(set(a) | set(b)):
        if name not in a or name not in b:
            found.append((name, "only one delivery has it"))
            continue
        if a[name]["id"] != b[name]["id"]:
            found.append((name, "different company ID"))
        if a[name]["dividend"] != b[name]["dividend"]:
            found.append((name, "different dividend"))
        for side, d in (("A", a), ("B", b)):
            if d[name]["days"] != open_days:
                found.append((name, f"{side} has {d[name]['days'] - open_days:+d} days"))
    return found


def out_of_date(results, withdrawn):
    """Follow the links: a report built on an old test is old too."""
    old = set()
    while True:
        more = {r for r, uses in results.items() if r not in old and any(u in withdrawn or u in old for u in uses)}
        if not more:
            return sorted(old)
        old |= more


def depends_on(results, name):
    """Separate check: every series a result rests on, found by walking down."""
    if name not in results:
        return {name}
    return set().union(*(depends_on(results, u) for u in results[name]))


def message_gaps(numbers, first, last):
    unique = set(numbers)
    return dict(repeated=len(numbers) - len(unique), missing=(last - first + 1) - len(unique))


def chance_of_finding(bad_share, rows_checked):
    return 1 - (1 - bad_share) ** rows_checked


def main():
    for name, what in compare(A, B, OPEN_DAYS):
        print(f"{name}: {what}")
    withheld = {"Q", "R"}
    old = out_of_date(RESULTS, withheld)
    print("withheld:", sorted(withheld), "| released:", sorted(set(A) - withheld), "| out of date:", old)
    assert old == sorted(r for r in RESULTS if depends_on(RESULTS, r) & withheld)
    assert not set(A) - withheld & withheld

    rng = random.Random(9)
    numbers = [n for n in range(1, 2001) if n not in (40, 41, 42, 900, 1501)] + [77, 78, 1999]
    rng.shuffle(numbers)
    print("messages 1 to 2000:", len(numbers), "lines,", message_gaps(numbers, 1, 2000))

    for rows in (50, 300):
        p = chance_of_finding(0.01, rows)
        tried = sum(any(rng.random() < 0.01 for _ in range(rows)) for _ in range(4000)) / 4000
        assert abs(tried - p) < 0.03
        print(f"1% of rows bad, {rows} random rows checked: {p:.0%} chance of seeing one")
    print("G09 vendor_audit.py PASS")


if __name__ == "__main__":
    main()
