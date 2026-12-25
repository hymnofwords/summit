"""T07 Lab: Research replication verdict classifier & adversarial stress suite.

All data are synthetic and offline (Python stdlib only).
Run: python learn/quant/topics/T07/lab/replication_lab.py
"""

from __future__ import annotations

import math


def classify_replication(
    code_bug_detected: bool,
    sample_available: bool,
    claimed_sharpe: float,
    est_sharpe: float,
    se_sharpe: float,
) -> str:
    """Distinguish four completely different reasons a replication disagrees with a claim."""
    if code_bug_detected:
        return "IMPLEMENTATION_ERROR"
    if not sample_available:
        return "UNAVAILABLE_SAMPLE"
    ci_low = est_sharpe - 1.96 * se_sharpe
    ci_high = est_sharpe + 1.96 * se_sharpe
    # If 95% CI spans both 0 and the claimed edge, we lack power to conclude either way.
    if ci_low <= 0.0 and ci_high >= claimed_sharpe:
        return "UNDERPOWERED_RESULT"
    if ci_high < claimed_sharpe and ci_low <= 0.0:
        return "EVIDENCE_AGAINST_CLAIM"
    if ci_low > 0.0:
        return "SUPPORTS_POSITIVE_EDGE"
    return "MIXED_NEEDS_REVIEW"


def check_magnitude(claimed: float, est: float, se: float) -> str:
    """Is the claimed size inside the 95% range? This is separate from the question of direction."""
    low, high = est - 1.96 * se, est + 1.96 * se
    if claimed > high:
        return "CLAIM_ABOVE_RANGE"
    if claimed < low:
        return "CLAIM_BELOW_RANGE"
    return "CLAIM_INSIDE_RANGE"


def annualized_sharpe(returns: list[float], periods: int = 252) -> float | None:
    """Yearly Sharpe ratio, or None (undefined) when the returns do not vary at all."""
    n = len(returns)
    mean = sum(returns) / n
    if max(returns) == min(returns):
        return None
    var = sum((r - mean) ** 2 for r in returns) / (n - 1)
    return mean / math.sqrt(var) * math.sqrt(periods)


def dated_replication() -> None:
    """The twelve made-up months of 2023 from the lab sheet, all in percent."""
    ret = [2.0, -1.5, 1.0, 2.5, -2.0, -1.0, 3.0, -0.5, -2.5, 1.5, 2.0, -1.0]
    # Signs published at the end of Nov 2022, Dec 2022, Jan 2023, ... , Nov 2023
    sign = [1, 1, -1, 1, 1, -1, 1, 1, -1, -1, 1, -1, -1]

    def report(name: str, pos: list[int]) -> None:
        pnl = [p * r for p, r in zip(pos, ret)]
        n = len(pnl)
        mean = sum(pnl) / n
        se = math.sqrt(sum((x - mean) ** 2 for x in pnl) / (n - 1) / n)
        units = sum(abs(b - a) for a, b in zip([0] + pos, pos))
        print(
            f"{name}: mean={mean:.3f} se={se:.3f} range=({mean - 2.2 * se:.2f}, {mean + 2.2 * se:.2f}) "
            f"units={units} net_mean={mean - 0.1 * units / n:.3f} without_best_two={(sum(sorted(pnl)[:-2])) / (n - 2):.3f}"
        )

    report("dated_as_claimed", sign[1:])
    report("dated_one_month_later", sign[:-1])
    report("dated_always_long", [1] * 12)


def main() -> None:
    sheet = [("a", 1.5, 0.3, 0.06), ("b", 0.9, 0.5, 0.40), ("c", 1.2, 0.05, 0.20), ("d", 0.6, 0.7, 0.20)]
    for name, claim, est, se in sheet:
        print(
            f"sheet_{name}: range=({est - 1.96 * se:.2f}, {est + 1.96 * se:.2f}) "
            f"{classify_replication(False, True, claim, est, se)} {check_magnitude(claim, est, se)}"
        )
    dated_replication()

    # Some effect and the claimed effect are two questions
    assert classify_replication(False, True, 2.0, 0.4, 0.05) == "SUPPORTS_POSITIVE_EDGE"
    assert check_magnitude(2.0, 0.4, 0.05) == "CLAIM_ABOVE_RANGE"
    # Returns that never vary have no Sharpe ratio
    assert annualized_sharpe([0.001] * 10) is None

    # 1. Four clean distinct verdicts from the exit check
    v_bug = classify_replication(code_bug_detected=True, sample_available=True, claimed_sharpe=1.0, est_sharpe=-0.8, se_sharpe=0.2)
    v_sample = classify_replication(code_bug_detected=False, sample_available=False, claimed_sharpe=1.0, est_sharpe=0.0, se_sharpe=0.0)
    v_power = classify_replication(code_bug_detected=False, sample_available=True, claimed_sharpe=0.9, est_sharpe=0.4, se_sharpe=0.45)
    v_against = classify_replication(code_bug_detected=False, sample_available=True, claimed_sharpe=1.2, est_sharpe=0.05, se_sharpe=0.25)
    assert v_bug == "IMPLEMENTATION_ERROR"
    assert v_sample == "UNAVAILABLE_SAMPLE"
    assert v_power == "UNDERPOWERED_RESULT"
    assert v_against == "EVIDENCE_AGAINST_CLAIM"

    # 2. Adversarial stress test on a fragile lookahead-like strategy
    base_rets = [0.0005, -0.0004, 0.0003, -0.0005, 0.0002, -0.0003, 0.0001, -0.0002] * 30
    # Inject 3 massive lucky bounce days that carry the whole result
    spiky_rets = list(base_rets)
    spiky_rets[10] = 0.045
    spiky_rets[95] = 0.050
    spiky_rets[180] = 0.040

    sr_full = annualized_sharpe(spiky_rets)
    trimmed = sorted(spiky_rets)[:-3]
    sr_drop_best3 = annualized_sharpe(trimmed)
    assert sr_full > 1.0
    assert sr_drop_best3 < 0.0  # removing 3 lucky days makes the Sharpe ratio negative

    # 3. 2x transaction cost stress test
    turnover_per_day = 0.50
    cost_base = 0.0005  # 5 bps
    sr_net_1x = annualized_sharpe([r - turnover_per_day * cost_base for r in spiky_rets])
    sr_net_2x = annualized_sharpe([r - turnover_per_day * (2 * cost_base) for r in spiky_rets])
    assert sr_net_2x < sr_net_1x

    # 4. Challenger check: strategy return vs simple market exposure
    strat_ann = 0.140
    beta_proxy_ann = 0.138
    incremental_alpha = strat_ann - beta_proxy_ann
    assert abs(incremental_alpha - 0.002) < 1e-9

    print(f"verdicts: bug={v_bug} sample={v_sample} power={v_power} against={v_against}")
    print(f"red_team: full_sr={sr_full:.2f} drop_best3_sr={sr_drop_best3:.2f} net_1x={sr_net_1x:.2f} net_2x={sr_net_2x:.2f}")
    print(f"challenger_incremental_alpha={incremental_alpha:.3f}")
    print("T07 replication_lab.py PASS")


if __name__ == "__main__":
    main()
