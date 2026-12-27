"""Convergence with one random number U for the whole sequence."""
import numpy as np

rng = np.random.default_rng(1)
u = rng.random(1_000_000)
print("X_n = n if U < 1/n, else 0          Y_n = n if U < 1/n^2, else 0")
print("    n   P(X_n>0)   E[X_n]             P(Y_n>0)   E[Y_n]")
for n in (1, 10, 100, 1000):
    x, y = n * (u < 1 / n), n * (u < 1 / n**2)
    print(f"{n:5}   {np.mean(x > 0):8.4f}   {x.mean():6.3f}            {np.mean(y > 0):9.6f}   {y.mean():6.4f}")

print("\nlargest value of the whole sequence for each U, average over the first m numbers")
for m in (10**3, 10**4, 10**5, 10**6):
    print(f"m = {m:>9,}: sup X {np.floor(1 / u[:m]).mean():8.2f}   sup Y {np.ceil(1 / np.sqrt(u[:m]) - 1).mean():5.2f}")

print("\ndoubling the stake until the first win, at most n rounds")
for n in (3, 10, 20):
    print(f"n = {n:2}: win 1 with chance {1 - 2.0**-n:.7f}, lose {2**n - 1:,} otherwise, mean {(1 - 2.0**-n) - 2.0**-n * (2**n - 1):.1f}")

print("\ntypewriter: blocks of length 1/2, 1/4, 1/8 ... walk across [0, 1]")
hits = [k for k in range(1, 1024) if (k - 2 ** (k.bit_length() - 1)) / 2 ** (k.bit_length() - 1) <= 0.3 < (k - 2 ** (k.bit_length() - 1) + 1) / 2 ** (k.bit_length() - 1)]
print("U = 0.3 is hit at n =", hits)
