"""Audit of a real vendor file: ECB reference rates."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

rates = fx()
print("rows", len(rates), "from", rates.index[0].date(), "to", rates.index[-1].date())
print("weekend rows", int((rates.index.dayofweek > 4).sum()), "| duplicate days", int(rates.index.duplicated().sum()))
print("\ncode   first       last        values  longest gap (days)  largest daily move")
for code in rates:
    s = rates[code].dropna()
    gap = int(np.diff(s.index.values).astype("timedelta64[D]").astype(int).max())
    move = np.log(s).diff()
    worst = move.abs().idxmax()
    print(f"{code:4}  {s.index[0].date()}  {s.index[-1].date()}  {len(s):6}  {gap:10}  {move[worst] * 100:15.1f}% on {worst.date()}")

old, new = rates["TRL"].dropna().iloc[-1], rates["TRY"].dropna().iloc[0]
print(f"\nTurkey: last old lira {old:,.0f}, first new lira {new:.4f}, ratio {old / new:,.0f}")
old, new = rates["ROL"].dropna().iloc[-1], rates["RON"].dropna().iloc[0]
print(f"Romania: last old leu {old:,.0f}, first new leu {new:.4f}, ratio {old / new:,.0f}")
ends = np.log(rates[["USD", "CHF", "PLN", "ZAR"]]).diff()
print("\nshare of days without any change:", {c: f"{(ends[c] == 0).mean():.1%}" for c in ends})
