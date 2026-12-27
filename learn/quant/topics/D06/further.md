# Going further · A shadow with a right angle

*Optional. This sheet goes deeper than the five lessons and does not count towards completing the topic.*

### D06.02.b · Deriving least squares from one picture

Three points: (0, 1), (1, 1), (2, 4). You are looking for a line c + dt. Exactly through all three? Impossible. The table times (c, d) can only produce certain vectors:

c × (1, 1, 1) + d × (0, 1, 2)

All these together form a *plane* in three-dimensional space. The target b = (1, 1, 4) lies outside it. The best line belongs to the point p in the plane that is **nearest** to b: its shadow at midday.

And at the nearest point the connection e = b − p stands at a **right angle** to the plane. So e is orthogonal to *every column* of A. That is the complete derivation:

Aᵀ(b − Ax) = 0, so **AᵀAx = Aᵀb**.

```output
small example: A'A = [[3.0, 3.0], [3.0, 5.0]]  A'b = [6.0, 9.0]  x = [0.5 1.5]
projection p = [0.5 2.  3.5]  residual e = [ 0.5 -1.   0.5]  A'e = [0. 0.]
P times P equals P: True | trace of P = 2.0 | |b|^2 = 18.0 = |p|^2 + |e|^2 = 16.5 + 1.5
```

By hand: 3c + 3d = 6 and 3c + 5d = 9. Subtract: d = 1.5, c = 0.5. Predictions 0.5, 2, 3.5, residuals 0.5, −1, 0.5. Check the right angles: 0.5 − 1 + 0.5 = 0 ✓ and 0 − 1 + 1 = 0 ✓.

<details class="proof">
<summary>Why a right angle means "nearest"</summary>

Take any other point q in the plane. Then b − q = e + (p − q), and p − q lies in the plane, so it is orthogonal to e. By Pythagoras |b − q|² = |e|² + |p − q|². This is larger than |e|², unless q = p. ∎

It also shows how much a different choice costs: exactly the squared distance |p − q|², no matter what b was.

</details>

### The same with 7,146 days

The Norwegian krone, explained by the Swedish krona, dollar and pound:

```output
NOK on constant, SEK, USD, GBP, 7146 days: weights [ 0.001  0.559 -0.03   0.182]
residual against each column, as a correlation: ['-2.6e-17', '1.8e-16', '4.9e-17', '2.0e-16'] | share explained 0.261
SEK weight 0.05 higher: sum of squares 1284.14 becomes 1287.02, difference 2.88 = |X d|^2 = 2.88
new residual against SEK: -0.047
```

**The residual is orthogonal to every column**, except for rounding errors in the 16th digit. Also to the constant, so its sum is zero.

If you change one weight by just 0.05, the sum of squares rises by exactly |Xd|², and the residual now has a visible connection with the krona: there is still something in it that the krona could explain.

> [!watch] Orthogonal does not mean "nothing left"
> The residual is orthogonal to the columns **that you used**, by construction, on *these* data. That proves nothing about whether the model is right. In new data the angle will no longer be exactly 90 degrees. Checks such as "the residual is uncorrelated with my predictors" on the training data are therefore worthless.

### Exercises

**1.** Fit a constant alone to (1, 1, 4). Which known quantity results, and how long is the residual?

<details class="answer">
<summary>Solution</summary>

AᵀA = 3, Aᵀb = 6, so 2: the **average**. Residual (−1, −1, 2), squared length 6. With the slope it is 1.5: the slope explains 4.5.

</details>

**2.** P projects onto the plane. Why is P² = P, and what does the trace of 2 mean?

<details class="answer">
<summary>Solution</summary>

The shadow of a shadow is itself. The trace is the dimension of the plane: two columns, two numbers fitted. In regression it counts the "used up" degrees of freedom.

</details>

**3.** Two columns are nearly identical (USD and HKD). What happens in the picture, and to the weights?

<details class="answer">
<summary>Solution</summary>

The plane is stretched out by two nearly parallel vectors. Its *position* wobbles when the data change a little. The shadow p remains fairly stable, but the weights (how much of which vector) swing wildly. This is the condition number from D06.03.

</details>

**4.** The residual correlates with yesterday's residual. Does that contradict the derivation?

<details class="answer">
<summary>Solution</summary>

No. Orthogonality only applies to the *columns used*. Yesterday's residual was not one of them. It is a hint that something is missing from the model.

</details>

### The whole program

Run it with `python learn/quant/topics/D06/lab/further.py` from the project folder. Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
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
```

</details>
