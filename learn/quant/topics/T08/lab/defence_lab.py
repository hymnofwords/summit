"""T08 Lab: trace two desks, apply the agreed decision rule, and check four packets.

The packet check covers paperwork only. The decision is worked out separately from the numbers.
All data are synthetic and offline (Python stdlib only).
Run: python learn/quant/topics/T08/lab/defence_lab.py
"""

from __future__ import annotations

import math

COUNTERS = {
    "unresolved_critical_errors": "UNRESOLVED_CRITICAL_ERROR",
    "hidden_data_dependencies": "HIDDEN_DATA_DEPENDENCY",
    "misleading_live_claims": "MISLEADING_LIVE_CLAIM",
}
DECISIONS = ("APPROVE_SHADOW", "HOLD_UNDERPOWERED", "REJECT_NEGATIVE")


def filled(value: object) -> bool:
    return isinstance(value, str) and value.strip() != ""


def audit_defence_packet(packet: dict) -> tuple[bool, list[str]]:
    """Is the paperwork complete? A missing entry is never read as zero."""
    problems: list[str] = []
    for key, name in COUNTERS.items():
        value = packet.get(key)
        if type(value) is not int or value < 0:
            problems.append(name + "_NOT_STATED")
        elif value > 0:
            problems.append(name)
    if packet.get("pre_registered") is not True:
        problems.append("NOT_PRE_REGISTERED")
    if not filled(packet.get("run_reference")):
        problems.append("RUN_REFERENCE_MISSING")
    review = packet.get("review")
    if not isinstance(review, dict) or not filled(review.get("reviewer")) or not filled(packet.get("author")):
        problems.append("REVIEW_MISSING")
    elif review["reviewer"] == packet["author"]:
        problems.append("REVIEWER_NOT_INDEPENDENT")
    elif review.get("empty_folder") is not True or review.get("same_numbers") is not True:
        problems.append("REPRODUCTION_NOT_SHOWN")
    dissent = packet.get("dissent_log")
    if not isinstance(dissent, list) or (not dissent and packet.get("dissent_asked") is not True):
        problems.append("DISSENT_NOT_RECORDED")
    tests = packet.get("next_tests")
    needed = ("measure", "changes_decision_if", "owner", "due")
    if not isinstance(tests, list) or not tests or not all(isinstance(t, dict) and all(filled(t.get(k)) for k in needed) for t in tests):
        problems.append("NEXT_TEST_INCOMPLETE")
    if packet.get("verdict") not in DECISIONS:
        problems.append("INVALID_VERDICT")
    return not problems, problems


def decide(mean: float, se: float, smallest_useful: float, extra_cost: float | None = None) -> str:
    """The rule agreed before the test: range = estimate +/- 2 standard errors.

    Precedence:
      1. Rejection: if the whole range is strictly below smallest_useful (high < smallest_useful),
         return REJECT_NEGATIVE — even if the lower bound is positive.
      2. Approval: if the whole range is above 0 (low > 0) AND doubled-cost headroom holds
         (when extra_cost is supplied, mean - extra_cost > 0), return APPROVE_SHADOW.
      3. Otherwise return HOLD_UNDERPOWERED.
    """
    low, high = mean - 2 * se, mean + 2 * se
    if high < smallest_useful:
        return "REJECT_NEGATIVE"
    if low > 0:
        if extra_cost is not None and mean - extra_cost <= 0:
            return "HOLD_UNDERPOWERED"
        return "APPROVE_SHADOW"
    return "HOLD_UNDERPOWERED"


def book(fills: list[tuple[str, int, float]], close: float, lot: int, fee: float, once: bool) -> tuple[int, float, float]:
    """Position in lots, cash and result. With once=True every report number counts one time."""
    seen: set[str] = set()
    position, cash = 0, 0.0
    for report, lots, price in fills:
        if once and report in seen:
            continue
        seen.add(report)
        position += lots
        cash -= lots * lot * price + abs(lots) * fee
    return position, cash, position * lot * close + cash


def main() -> None:
    # 1. Trace of the two desks: report F3 arrives twice
    fills = [("F1", 12, 50.0), ("F2", 8, 50.5), ("F3", 10, 52.0), ("F3", 10, 52.0), ("F4", 5, 52.2), ("F5", -10, 51.5)]
    for name, once, rows in (("ledger_as_kept", False, fills), ("ledger_recovered", True, fills), ("without_the_mistake", True, fills[:-1])):
        position, cash, result = book(rows, 53.0, 10, 2.0, once)
        print(f"{name}: lots={position} cash={cash:.0f} result={result:.0f}")
    _, _, fee_shock = book(fills, 53.0, 10, 4.0, True)
    print(f"part_a_fee_shock: 45 unique lots x +2 fee = +90 cost -> ledger result {fee_shock:.0f} (never replaces a monthly research decision)")
    assert fee_shock == 370.0

    # 2. The research result and the agreed rule (with doubled-cost headroom)
    mean, sd, months, cost = 0.30, 1.8, 36, 0.25
    se = sd / math.sqrt(months)
    print(f"research: se={se:.2f} range=({mean - 2 * se:.2f}, {mean + 2 * se:.2f}) doubled_costs={mean - cost:.2f} decision={decide(mean, se, 0.10, cost)}")
    print(f"after_3_more_months (fixed mean/sd): se={sd / math.sqrt(months + 3):.3f}  months_for_se_0.15={(sd / 0.15) ** 2:.0f}")

    # Cost headroom & rejection precedence tests
    assert decide(0.20, 0.02, 0.10, extra_cost=0.25) == "HOLD_UNDERPOWERED"
    assert decide(0.20, 0.02, 0.10, extra_cost=0.15) == "APPROVE_SHADOW"
    assert decide(0.20, 0.02, 0.10, extra_cost=0.20) == "HOLD_UNDERPOWERED"
    assert decide(0.05, 0.01, 0.10, extra_cost=0.01) == "REJECT_NEGATIVE"
    assert decide(0.06, 0.02, 0.10, extra_cost=0.01) == "APPROVE_SHADOW"  # high == 0.10 (not strictly below)
    assert decide(0.20, 0.10, 0.10, extra_cost=0.01) == "HOLD_UNDERPOWERED"  # low == 0 (not strictly above)
    print("decision_guards: cost_headroom=PASS rejection_precedence=PASS boundary_equality=PASS")

    # 3. Four packets: paperwork first, then the decision (Part C omits doubled-cost condition)
    good = {
        "pre_registered": True, "unresolved_critical_errors": 0, "hidden_data_dependencies": 0, "misleading_live_claims": 0,
        "author": "desk A", "review": {"reviewer": "desk B", "empty_folder": True, "same_numbers": True},
        "dissent_log": [{"reviewer": "desk B", "objection": "no winter with a price spike", "metric": "result in such months"}],
        "next_tests": [{"measure": "cost of 200 paper orders", "changes_decision_if": "above 0.08%", "owner": "desk B", "due": "30 June"}],
    }
    packets = {
        "P": ({"pre_registered": True, "dissent_log": [], "next_tests": ["x"], "verdict": "APPROVE_SHADOW"}, None),
        "Q": (dict(good, run_reference="run-41", verdict="REJECT_NEGATIVE"), (-0.10, 0.04)),
        "R": (dict(good, run_reference="run-57", verdict="APPROVE_SHADOW"), (0.20, 0.25)),
        "S": (dict(good, run_reference="run-60", verdict="APPROVE_SHADOW", hidden_data_dependencies=1, misleading_live_claims=1,
                   review={"reviewer": "desk A", "empty_folder": True, "same_numbers": True}), (0.90, 0.20)),
    }
    results = {}
    for name, (packet, numbers) in packets.items():
        complete, problems = audit_defence_packet(packet)
        rule = decide(*numbers, 0.10) if numbers else "NO_NUMBERS"
        results[name] = (complete, rule == packet["verdict"])
        print(f"packet_{name}: paperwork_complete={complete} problems={problems}")
        print(f"packet_{name}: written_decision={packet['verdict']} rule_gives={rule}")
    assert results["P"] == (False, False)
    assert results["Q"] == (True, True)
    assert results["R"] == (True, False)
    assert results["S"][0] is False

    for bad in (None, False, "0", -1):
        assert not audit_defence_packet(dict(packets["Q"][0], hidden_data_dependencies=bad))[0]

    print(f"negative_result_ok={results['Q'][0]} dissent_kept={len(good['dissent_log'])}")
    print("T08 defence_lab.py PASS")


if __name__ == "__main__":
    main()
