TARGET, MAX_LEV, MAX_MARGIN = 0.12, 3, 0.25
ROWS = [  # name, forecast, price, daily vol, multiplier, fx, fx age, margin
    ("metal", 10, 180, 0.012, 250, 0.80, 0, 3000),
    ("metal_big", 10, 180, 0.012, 500, 0.80, 0, 6000),
    ("energy", -15, 62, 0.022, 100, 0.80, 1, 900),
    ("stuck", 10, 95, 0.0, 1000, 1.0, 0, 2000),
    ("asia", 8, 30000, 0.011, 100, 0.0052, 5, 1500),
    ("rates", 20, 98, 0.0003, 2500, 0.85, 0, 400),
    ("giant", 5, 15000, 0.014, 50, 1.0, 0, 45000),
]

def size(row, capital):
    name, forecast, price, vol, mult, fx, age, margin = row
    if age > 1:
        return name, None, "STALE_FX", None, None
    if vol <= 0 or price <= 0 or mult <= 0 or fx <= 0:
        return name, None, "NO_RISK", None, None
    one = price * mult * fx  # notional of one contract
    risk_size = abs(forecast) / 10 * capital * TARGET / 16 / (one * vol)
    allowed = min(risk_size, MAX_LEV * capital / one, MAX_MARGIN * capital / margin)
    n = int(allowed + 1e-9) * (1 if forecast > 0 else -1)
    status = "TOO_SMALL" if n == 0 and forecast else "CAPPED" if allowed < risk_size else "OK"
    return name, n, status, n * one, abs(n) * margin

for capital in (250_000, 25_000):
    out = [size(r, capital) for r in ROWS]
    print("capital", capital)
    for r in out:
        print(" ", r)
    sized = [r for r in out if r[1] is not None]
    print("  gross", sum(abs(r[3]) for r in sized), "net", sum(r[3] for r in sized),
          "margin", sum(r[4] for r in sized))
