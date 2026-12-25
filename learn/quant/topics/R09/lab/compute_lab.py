"""R09 Lab: Vectorised parity, exact vs greedy discrete gap & overhead accounting.

All data are synthetic and offline (Python stdlib + NumPy).
Run: python learn/quant/topics/R09/lab/compute_lab.py
Add --time to print elapsed time and memory on this machine (these change from run to run).
"""

from __future__ import annotations

from concurrent.futures import ThreadPoolExecutor
import itertools
import sys
import time
import tracemalloc
import numpy as np


def scalar_signal_score(prices: list[float], weights: list[float]) -> float:
    return sum(p * w for p, w in zip(prices, weights))


def solve_discrete_exact(alphas: list[float], risks: list[float], max_k: int, risk_budget: float) -> tuple[float, list[int]]:
    """Brute-force exact optimum for choosing up to max_k whole-lot assets within risk_budget."""
    n = len(alphas)
    best_val = -1.0
    best_pick: list[int] = []
    for k in range(1, max_k + 1):
        for comb in itertools.combinations(range(n), k):
            tot_risk = sum(risks[i] for i in comb)
            if tot_risk <= risk_budget + 1e-12:
                val = sum(alphas[i] for i in comb)
                if val > best_val:
                    best_val = val
                    best_pick = list(comb)
    return best_val, best_pick


def solve_discrete_greedy(alphas: list[float], risks: list[float], max_k: int, risk_budget: float) -> tuple[float, list[int]]:
    """Fast greedy heuristic ranked by alpha/risk ratio."""
    order = sorted(range(len(alphas)), key=lambda i: alphas[i] / risks[i], reverse=True)
    pick: list[int] = []
    used_risk = 0.0
    total_alpha = 0.0
    for i in order:
        if len(pick) < max_k and (used_risk + risks[i]) <= risk_budget + 1e-12:
            pick.append(i)
            used_risk += risks[i]
            total_alpha += alphas[i]
    return total_alpha, sorted(pick)


def relaxed_bound(alphas: list[float], risks: list[float], max_k: int, risk_budget: float) -> float:
    """Best value if fractions between 0 and 1 were allowed (linear relaxation).

    Put a price on risk. For any price >= 0, price * budget + the max_k largest positive
    (alpha - price * risk) is at least the relaxed optimum, and the best price gives it exactly.
    The bound is convex and piecewise linear in the price, so its kinks are the only candidates.
    """
    n = len(alphas)
    prices = {0.0} | {a / r for a, r in zip(alphas, risks)}
    prices |= {
        (alphas[i] - alphas[j]) / (risks[i] - risks[j])
        for i in range(n) for j in range(i) if risks[i] != risks[j]
    }

    def bound(price: float) -> float:
        extra = sorted((max(0.0, a - price * r) for a, r in zip(alphas, risks)), reverse=True)
        return price * risk_budget + sum(extra[:max_k])

    return min(bound(p) for p in prices if p >= 0.0)


def solve_discrete_parallel(alphas: list[float], risks: list[float], max_k: int, risk_budget: float, workers: int = 4) -> tuple[float, list[int]]:
    """Evaluate all feasible subsets across worker chunks and merge best feasible pick."""
    n = len(alphas)
    all_combs = [comb for k in range(1, max_k + 1) for comb in itertools.combinations(range(n), k)]
    chunk_size = max(1, (len(all_combs) + workers - 1) // workers)
    chunks = [all_combs[i:i + chunk_size] for i in range(0, len(all_combs), chunk_size)]

    def eval_chunk(chunk):
        best_val = -1.0
        best_pick: list[int] = []
        for comb in chunk:
            if sum(risks[i] for i in comb) <= risk_budget + 1e-12:
                val = sum(alphas[i] for i in comb)
                if val > best_val:
                    best_val = val
                    best_pick = list(comb)
        return best_val, best_pick

    if workers <= 1:
        return eval_chunk(all_combs)
    with ThreadPoolExecutor(max_workers=workers) as ex:
        results = list(ex.map(eval_chunk, chunks))
    return max(results, key=lambda pair: pair[0])


def lab_sheet() -> None:
    """The five-trade case and the counts from the lab sheet."""
    names, gain, risk = "ABCDE", [7.0, 6.2, 6.0, 3.0, 1.4], [6.0, 5.0, 5.0, 3.0, 1.0]
    exact, ex_pick = solve_discrete_exact(gain, risk, max_k=3, risk_budget=10.0)
    par_exact, par_pick = solve_discrete_parallel(gain, risk, max_k=3, risk_budget=10.0, workers=4)
    assert abs(exact - par_exact) < 1e-12 and ex_pick == par_pick
    greedy, gr_pick = solve_discrete_greedy(gain, risk, max_k=3, risk_budget=10.0)
    label = lambda pick: "+".join(names[i] for i in pick)
    print(
        f"sheet_trades: exact={exact:.1f} ({label(ex_pick)}) greedy={greedy:.1f} ({label(gr_pick)}) "
        f"gap={exact - greedy:.1f} bound={relaxed_bound(gain, risk, 3, 10.0):.1f}"
    )
    print(f"sheet_subsets: 2^5={2**5} 2^25={2**25} ({2**25 / 1e6:.2f} s) 2^40={2**40} ({2**40 / 1e6 / 86400:.1f} days) at 1e6 per second")


def main() -> None:
    lab_sheet()
    rng = np.random.default_rng(7)
    n = 100_000
    p_arr = rng.normal(100.0, 5.0, size=n)
    w_arr = rng.normal(0.0, 1.0, size=n)
    p_list, w_list = p_arr.tolist(), w_arr.tolist()

    # 1. Scalar reference vs vectorised NumPy parity + elapsed time & peak memory
    t0 = time.perf_counter()
    scalar_val = scalar_signal_score(p_list, w_list)
    scalar_ms = (time.perf_counter() - t0) * 1000.0

    tracemalloc.start()
    t1 = time.perf_counter()
    vec_val = float(np.dot(p_arr, w_arr))
    vec_ms = (time.perf_counter() - t1) * 1000.0
    _, peak_bytes = tracemalloc.get_traced_memory()
    tracemalloc.stop()

    assert abs(scalar_val - vec_val) < 1e-6

    # 2. Small discrete portfolio (cardinality K<=4, risk budget <= 10.0): exact vs greedy gap
    # Classic knapsack-style trap where greedy ratio picks small items and misses exact global best.
    alphas = [1.8, 1.8, 1.8, 1.8, 9.2, 6.8, 5.0, 4.1, 3.0, 2.2]
    risks =  [1.0, 1.0, 1.0, 1.0, 5.5, 4.5, 3.5, 3.0, 2.5, 2.0]
    exact_val, exact_pick = solve_discrete_exact(alphas, risks, max_k=4, risk_budget=10.0)
    greedy_val, greedy_pick = solve_discrete_greedy(alphas, risks, max_k=4, risk_budget=10.0)
    exact_gap = exact_val - greedy_val
    assert exact_val >= greedy_val
    assert exact_gap > 0.0  # proves heuristic is not optimal here

    # 3. With fractions allowed the result can only be as good or better
    bound_val = relaxed_bound(alphas, risks, max_k=4, risk_budget=10.0)
    assert bound_val >= exact_val - 1e-9

    # 4. Coordination overhead model: fine vs coarse batching (100 tasks x 0.5ms compute)
    n_tasks, compute_ms, spawn_ipc_ms = 100, 0.5, 5.0
    serial_total_ms = n_tasks * compute_ms
    fine_parallel_ms = (n_tasks * (compute_ms + spawn_ipc_ms)) / 4.0
    coarse_parallel_ms = (n_tasks * compute_ms + 4 * spawn_ipc_ms) / 4.0
    assert fine_parallel_ms > serial_total_ms  # fine parallel is slower than one core
    assert coarse_parallel_ms < serial_total_ms  # coarse chunking is faster

    # 5. Measured 1-worker vs 4-worker discrete benchmark (identical feasible optimum + timing/memory)
    tracemalloc.start()
    t_w1 = time.perf_counter()
    w1_val, w1_pick = solve_discrete_parallel(alphas, risks, max_k=4, risk_budget=10.0, workers=1)
    w1_ms = (time.perf_counter() - t_w1) * 1000.0
    t_w4 = time.perf_counter()
    w4_val, w4_pick = solve_discrete_parallel(alphas, risks, max_k=4, risk_budget=10.0, workers=4)
    w4_ms = (time.perf_counter() - t_w4) * 1000.0
    _, bench_peak_bytes = tracemalloc.get_traced_memory()
    tracemalloc.stop()
    assert abs(w1_val - exact_val) < 1e-12 and abs(w4_val - exact_val) < 1e-12
    assert w1_pick == exact_pick and w4_pick == exact_pick

    print(f"parity_ok=True n={n}")
    print(f"worker_benchmark: parity_ok=True w1_val={w1_val:.2f} w4_val={w4_val:.2f}")
    if "--time" in sys.argv:
        print(f"this_machine: scalar={scalar_ms:.2f}ms vec={vec_ms:.2f}ms peak_py_kb={peak_bytes / 1024:.1f} w1={w1_ms:.2f}ms w4={w4_ms:.2f}ms bench_peak_kb={bench_peak_bytes / 1024:.1f}")
    print(
        f"discrete_gap: exact={exact_val:.2f} {exact_pick} vs greedy={greedy_val:.2f} {greedy_pick} "
        f"gap={exact_gap:.2f} bound={bound_val:.2f}"
    )
    print(
        f"overhead_ms: serial={serial_total_ms:.1f} fine_par={fine_parallel_ms:.1f} "
        f"coarse_par={coarse_parallel_ms:.1f}"
    )
    print("R09 compute_lab.py PASS")


if __name__ == "__main__":
    main()
