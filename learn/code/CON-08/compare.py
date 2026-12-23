"""Run in a scratch directory. Save the first differential failure."""
from pathlib import Path
import argparse
import json
import subprocess

ROOT = Path(__file__).resolve().parent
def compile_program(source, exe):
    subprocess.run(["g++", "-std=c++20", "-O2", "-Wall", "-Wextra", "-Werror",
                    str(source), "-o", str(exe)], check=True)

def run(exe, data="", args=()):
    try:
        p = subprocess.run([str(exe), *args], input=data, text=True,
                           capture_output=True, timeout=3)
        return {"status": p.returncode, "stdout": p.stdout, "stderr": p.stderr}
    except subprocess.TimeoutExpired:
        return {"status": "timeout", "stdout": "", "stderr": ""}

def compare(expected, actual):
    return (expected["status"] == 0 and actual["status"] == 0
            and expected["stdout"].split() == actual["stdout"].split())

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--candidate", default="fast.cpp")
    parser.add_argument("--seed", type=int, default=20261222)
    parser.add_argument("--count", type=int, default=100)
    parser.add_argument("--out", required=True, type=Path)
    args = parser.parse_args()
    out = args.out.resolve()
    out.mkdir(parents=True, exist_ok=False)
    candidate = Path(args.candidate)
    if not candidate.is_absolute():
        candidate = ROOT / candidate
    executables = {name: out / (name + ".exe") for name in ("gen", "brute", "fast")}
    for name, source in (("gen", ROOT/"gen.cpp"), ("brute", ROOT/"brute.cpp"), ("fast", candidate)):
        compile_program(source, executables[name])
    for seed in range(args.seed, args.seed + args.count):
        generated = run(executables["gen"], args=(str(seed),))
        if generated["status"] != 0:
            raise RuntimeError(f"generator failed at seed {seed}")
        data = generated["stdout"]
        expected = run(executables["brute"], data)
        if expected["status"] != 0:
            raise RuntimeError(f"oracle failed at seed {seed}")
        actual = run(executables["fast"], data)
        if not compare(expected, actual):
            (out/"failure.in").write_text(data, encoding="utf8")
            (out/"failure.json").write_text(json.dumps({"seed":seed,
                "expected":expected,"actual":actual,"candidate":str(candidate)},indent=2),encoding="utf8")
            print(f"Mismatch at seed {seed}. Saved {out/'failure.in'}")
            return 1
    print(f"PASS: {args.count} generated tests")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
