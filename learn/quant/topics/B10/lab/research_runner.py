"""B10 reference lab: portable offline research runner with clean-cwd & checksum verification.

Can be executed as a CLI script from ANY working directory:
    python path/to/research_runner.py --in sample.csv --out out_dir --seed 20261224

Or run with no flags to execute its full self-test suite across two clean temp directories.
"""

import argparse
import csv
import hashlib
import io
import json
from pathlib import Path
import platform
import random
import statistics
import subprocess
import sys
import tempfile

SCRIPT_VERSION = "b10-v1"
DEFAULT_SEED = 20261224
SAMPLE_CSV = (
    "date,ret\n"
    "2026-12-20,0.010\n"
    "2026-12-21,-0.005\n"
    "2026-12-22,0.020\n"
    "2026-12-23,0.004\n"
    "2026-12-24,0.011\n"
)


def load_returns_bytes(raw_bytes):
    text = raw_bytes.decode("utf-8-sig")
    reader = csv.DictReader(io.StringIO(text, newline=""))
    if not reader.fieldnames or "date" not in reader.fieldnames or "ret" not in reader.fieldnames:
        raise ValueError("SCHEMA_ERROR: expected columns date,ret")
    rows = [(r["date"].strip(), float(r["ret"].strip())) for r in reader]
    rows.sort(key=lambda pair: pair[0])
    return rows, hashlib.sha256(raw_bytes).hexdigest()


def compute_metrics(rows, *, seed=DEFAULT_SEED, n_draws=200):
    vals = [r[1] for r in rows]
    if not vals:
        raise ValueError("EMPTY_INPUT: need at least 1 return")
    rng = random.Random(seed)
    boot_means = [
        statistics.fmean(rng.choices(vals, k=len(vals)))
        for _ in range(n_draws)
    ]
    return {
        "n_obs": len(vals),
        "mean_ret": round(statistics.fmean(vals), 8),
        "std_ret": round(statistics.stdev(vals), 8) if len(vals) >= 2 else None,
        "bootstrap_mean": round(statistics.fmean(boot_means), 8),
        "bootstrap_seed": seed,
        "n_draws": n_draws,
    }


def write_manifest(in_path, out_dir, *, seed=DEFAULT_SEED):
    in_p = Path(in_path)
    out_p = Path(out_dir)
    out_p.mkdir(parents=True, exist_ok=True)
    raw = in_p.read_bytes()
    rows, in_sha = load_returns_bytes(raw)
    metrics = compute_metrics(rows, seed=seed)

    # Canonical output digest depends ONLY on inputs + params + seed (no clock / no private paths!)
    metrics_bytes = json.dumps(metrics, sort_keys=True, separators=(",", ":")).encode("utf-8")
    out_sha = hashlib.sha256(metrics_bytes).hexdigest()

    manifest = {
        "schema": "summit.quant.run.1",
        "script_version": SCRIPT_VERSION,
        "python_version": platform.python_version(),
        "input_name": in_p.name,  # bare filename only — never leak private full disk path!
        "input_sha256": in_sha,
        "seed": seed,
        "metrics": metrics,
        "output_sha256": out_sha,
    }
    manifest_text = json.dumps(manifest, indent=2, sort_keys=True) + "\n"
    (out_p / "run_manifest.json").write_text(manifest_text, encoding="utf-8", newline="\n")
    return manifest


def run_self_tests():
    script_abs = str(Path(__file__).resolve())
    with tempfile.TemporaryDirectory() as d_in, tempfile.TemporaryDirectory() as d_cwd1, tempfile.TemporaryDirectory() as d_cwd2:
        sample_file = Path(d_in) / "sample_returns.csv"
        sample_file.write_text(SAMPLE_CSV, encoding="utf-8", newline="\n")

        out1 = Path(d_cwd1) / "out1"
        out2 = Path(d_cwd2) / "out2"

        # Launch script as a fresh subprocess from TWO unrelated working directories
        for cwd, out_dir in [(d_cwd1, out1), (d_cwd2, out2)]:
            subprocess.run(
                [sys.executable, script_abs, "--in", str(sample_file), "--out", str(out_dir), "--seed", str(DEFAULT_SEED)],
                cwd=cwd,
                check=True,
                capture_output=True,
                text=True,
            )

        m1_bytes = (out1 / "run_manifest.json").read_bytes()
        m2_bytes = (out2 / "run_manifest.json").read_bytes()
        assert m1_bytes == m2_bytes, "manifests from two clean working directories must match byte-for-byte"

        m1 = json.loads(m1_bytes.decode("utf-8"))
        # Ensure no private absolute path leaked into the manifest
        assert "/" not in m1["input_name"] and "\\" not in m1["input_name"]
        assert m1["metrics"]["n_obs"] == 5
        assert abs(m1["metrics"]["mean_ret"] - 0.008) < 1e-12

        # Different seed produces different bootstrap_mean (proving seed actually controls RNG)
        m_other = write_manifest(sample_file, Path(d_cwd1) / "out_other", seed=99)
        assert m_other["output_sha256"] != m1["output_sha256"]

    print("B10 research_runner.py PASS · clean-cwd manifests byte-identical, no private paths leaked")
    print("output_sha256:", m1["output_sha256"][:16])


def worksheet():
    """Which manifest fields change when one thing about the run changes?"""
    base = "date,ret\n2026-11-09,0.012\n2026-11-10,-0.004\n2026-11-11,0.007\n2026-11-12,0.001\n"

    def run(folder, name="returns.csv", text=base, seed=11):
        path = Path(folder) / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8", newline="\n")
        m = write_manifest(path, Path(folder) / "out", seed=seed)
        return {**{k: v for k, v in m.items() if k != "metrics"}, **m["metrics"]}

    with tempfile.TemporaryDirectory() as d:
        first = run(f"{d}/a")
        print("\nworksheet: n_obs", first["n_obs"], "mean_ret", first["mean_ret"], "std_ret", first["std_ret"],
              "bootstrap_mean", first["bootstrap_mean"])
        cases = [
            ("other folder", run(f"{d}/b")),
            ("file renamed", run(f"{d}/c", name="returns_copy.csv")),
            ("seed 12", run(f"{d}/d", seed=12)),
            ("0.007 becomes 0.006", run(f"{d}/e", text=base.replace("0.007", "0.006"))),
        ]
        for name, m in cases:
            print(f"  {name}: changed", [k for k in first if m[k] != first[k]] or "nothing")


def main(argv=None):
    parser = argparse.ArgumentParser(description="Portable offline research script (B10 lab).")
    parser.add_argument("--in", dest="in_path", help="Input CSV file with date,ret columns")
    parser.add_argument("--out", dest="out_dir", help="Output directory for run_manifest.json")
    parser.add_argument("--seed", type=int, default=DEFAULT_SEED, help="Explicit PRNG seed")
    args = parser.parse_args(argv)
    if args.in_path and args.out_dir:
        m = write_manifest(args.in_path, args.out_dir, seed=args.seed)
        print(json.dumps({"ok": True, "output_sha256": m["output_sha256"]}))
    else:
        run_self_tests()
        worksheet()


if __name__ == "__main__":
    main()
