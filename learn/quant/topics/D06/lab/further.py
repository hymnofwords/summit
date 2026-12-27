"""Least squares as a projection, by hand numbers and on exchange rates."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

A = np.array([[1, 0], [1, 1], [1, 2]], float)
b = np.array([1.0, 1.0, 4.0])
x = np.linalg.solve(A.T @ A, A.T @ b)
print("small example: A'A =", (A.T @ A).tolist(), " A'b =", (A.T @ b).tolist(), " x =", np.round(x, 4))
print("projection p =", np.round(A @ x, 4), " residual e =", np.round(b - A @ x, 4), " A'e =", np.round(A.T @ (b - A @ x), 12))
P = A @ np.linalg.inv(A.T @ A) @ A.T
print("P times P equals P:", np.allclose(P @ P, P), "| trace of P =", round(np.trace(P), 6), "| |b|^2 =", b @ b, "= |p|^2 + |e|^2 =", round((P @ b) @ (P @ b), 4), "+", round((b - P @ b) @ (b - P @ b), 4))

r = np.log(fx()[["NOK", "SEK", "USD", "GBP"]]).diff().dropna().to_numpy() * 100
y, X = r[:, 0], np.c_[np.ones(len(r)), r[:, 1:]]
w = np.linalg.lstsq(X, y, rcond=None)[0]
e = y - X @ w
print(f"\nNOK on constant, SEK, USD, GBP, {len(y)} days: weights", np.round(w, 3))
print("residual against each column, as a correlation:", [f"{e @ c / np.linalg.norm(e) / np.linalg.norm(c):.1e}" for c in X.T], "| share explained", round(1 - e @ e / ((y - y.mean()) @ (y - y.mean())), 3))
u = w + np.array([0, 0.05, 0, 0])
f = y - X @ u
print(f"SEK weight 0.05 higher: sum of squares {e @ e:.2f} becomes {f @ f:.2f}, difference {f @ f - e @ e:.2f} = |X d|^2 = {np.sum((X @ (u - w)) ** 2):.2f}")
print("new residual against SEK:", f"{f @ X[:, 1] / np.linalg.norm(f) / np.linalg.norm(X[:, 1]):.3f}")
