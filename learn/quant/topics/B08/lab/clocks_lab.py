"""B08 lab: match decisions to signals using only what was known, plus clock, bar and window checks.

Needs pandas. Run from the Summit folder:
    python learn/quant/topics/B08/lab/clocks_lab.py
"""

import pandas as pd

DAY = "2026-03-10 "


def utc(text):
    return pd.Timestamp(text, tz="UTC")


def build(rows, columns, times):
    table = pd.DataFrame(rows, columns=columns)
    for c in times:
        table[c] = pd.to_datetime(DAY + table[c], utc=True)
    return table


def match(decisions, feed, max_age, rule="latest period"):
    """For each decision: the newest signal for the SAME name, published strictly before it.

    rule "latest period": a late correction to an old period never replaces a newer period.
    rule "last published": whatever came out last wins.
    """
    feed = feed.sort_values(["published", "seq"])
    if rule == "latest period":
        newest_so_far = feed.groupby("name")["describes"].cummax()
        feed = feed[feed["describes"] >= newest_so_far]
    return pd.merge_asof(
        decisions.sort_values("time"), feed,
        left_on="time", right_on="published", by="name",
        direction="backward", allow_exact_matches=False, tolerance=pd.Timedelta(max_age),
    )


def match_slowly(decision, feed, max_age, rule="latest period"):
    """Separate check: look at every row, keep the allowed ones, pick one."""
    ok = [r for r in feed.to_dict("records") if r["name"] == decision["name"] and r["published"] < decision["time"]]
    if not ok:
        return None
    key = (lambda r: (r["describes"], r["published"], r["seq"])) if rule == "latest period" else (lambda r: (r["published"], r["seq"]))
    best = max(ok, key=key)
    return best["value"] if decision["time"] - best["published"] <= pd.Timedelta(max_age) else None


def main():
    feed = build([
        (1, "A", "10:00", "10:02", 5), (2, "B", "10:00", "10:03", 8),
        (3, "A", "10:10", "10:12", 6), (4, "B", "10:10", "10:13", 9),
        (5, "A", "10:00", "10:14", 4),   # late correction of the 10:00 number
        (6, "A", "10:20", "10:22", 7),
        (7, "A", "10:20", "10:22", 3),   # corrected in the same minute, one message later
    ], ["seq", "name", "describes", "published", "value"], ["describes", "published"])
    decisions = build([("A", "10:05"), ("A", "10:12"), ("A", "10:15"), ("A", "10:21"), ("A", "10:23"), ("B", "10:24")],
                      ["name", "time"], ["time"])

    for rule in ("latest period", "last published"):
        got = match(decisions, feed, "10min", rule)
        print("rule:", rule)
        for r in got.to_dict("records"):
            slow = match_slowly(r, feed, "10min", rule)
            fast = None if pd.isna(r["value"]) else int(r["value"])
            assert fast == slow, (r, slow)
            age = "" if fast is None else f", age {int((r['time'] - r['published']).total_seconds() // 60)} min"
            print(f"  {r['name']} {r['time']:%H:%M}: {'nothing' if fast is None else fast}{age}")

    # The fault: no `by`, so another name's signal is handed over.
    mixed = pd.merge_asof(decisions.drop(columns="name").iloc[[0]], feed.sort_values(["published", "seq"]),
                          left_on="time", right_on="published", direction="backward")
    print("A at 10:05 without matching names gets", mixed.loc[0, "name"], mixed.loc[0, "value"])

    # A future row must never change an earlier match.
    extra = pd.concat([feed, feed.tail(1).assign(seq=8, published=utc(DAY + "10:30"), value=99)])
    pd.testing.assert_frame_equal(match(decisions, feed, "10min"), match(decisions, extra, "10min"))

    # A holiday weekend: Thursday's last signal must not be used on Monday.
    thursday = pd.DataFrame({"seq": [1], "name": ["A"], "describes": [utc("2026-04-02 19:55")],
                             "published": [utc("2026-04-02 19:59")], "value": [2]})
    monday = pd.DataFrame({"name": ["A"], "time": [utc("2026-04-06 13:31")]})
    assert pd.isna(match(monday, thursday, "1h").loc[0, "value"])
    print("holiday weekend: nothing")

    # The repeated hour in New York.
    first, second = utc("2026-11-01 05:40"), utc("2026-11-01 06:10")
    wall = [t.tz_convert("America/New_York") for t in (first, second)]
    print("New York clock:", [f"{t:%H:%M %Z}" for t in wall], "real gap", int((second - first).total_seconds() // 60), "min")

    # Bars: closed on the left, stamped when they are complete.
    ticks = pd.Series([50, 53, 51, 58], index=pd.to_datetime([DAY + t for t in ("10:00:05", "10:02:30", "10:04:59", "10:05:00")], utc=True))
    for label in ("left", "right"):
        bars = ticks.resample("5min", closed="left", label=label).last()
        print(f"bars stamped {label}:", {f"{t:%H:%M}": int(v) for t, v in bars.items()})

    # Windows. For a window counted in rows, pandas already waits until it is full.
    closes = pd.Series([30, 33, 36, 30, 39, 42], index=range(1, 7), dtype=float)
    assert closes.rolling(3).mean().isna().sum() == 2
    known = closes.rolling(3).mean().shift(1)
    print("3-day average usable before day 6:", known[6], "| including day 6 itself:", closes.rolling(3).mean()[6])
    changed = closes.copy()
    changed[6] = 1000
    assert changed.rolling(3).mean().shift(1).equals(known), "today's close changed today's signal"
    print("B08 clocks_lab.py PASS")


if __name__ == "__main__":
    main()
