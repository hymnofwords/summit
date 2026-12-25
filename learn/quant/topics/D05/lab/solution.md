# Lab solution

```python
def solve2(A, b, tol=1e-12):
    (p, q), (r, s) = A
    det = p * s - q * r
    if abs(det) > tol:
        return (b[0] * s - q * b[1]) / det, (p * b[1] - b[0] * r) / det
    # both columns point the same way: is the target on that line?
    on_line = abs(p * b[1] - r * b[0]) < tol and abs(q * b[1] - s * b[0]) < tol
    print("  many solutions" if on_line else "  no solution")
    return None

times = lambda A, x: (A[0][0] * x[0] + A[0][1] * x[1], A[1][0] * x[0] + A[1][1] * x[1])

A = ((1, 1), (1, 3))
x = solve2(A, (-300, -500))
print("hedge", x, "  residual", [300 + times(A, x)[0], 500 + times(A, x)[1]])

flat = ((1, 2), (1, 2))
for target in ((-300, -500), (-300, -300)):
    print(target, end="")
    solve2(flat, target)

near = ((1, 1), (1, 1.0001))
for target in ((2, 2.0001), (2, 2.0002)):
    print(target, "->", [round(v, 4) for v in solve2(near, target)])

after = times(((2, 0), (0.5, 1)), (100, 50))
print("after the split", after, "  after buying 10 B", (after[0], after[1] + 10))
```

```text
hedge (-200.0, -100.0)   residual [0.0, 0.0]
(-300, -500)  no solution
(-300, -300)  many solutions
(2, 2.0001) -> [1.0, 1.0]
(2, 2.0002) -> [0.0, 2.0]
after the split (200, 100.0)   after buying 10 B (200, 110.0)
```

2. To cancel (300, 500) the instruments must give (−300, −500). Subtract the first line from the second: 2x₂ = −200. So sell 100 of the second and 200 of the first. The residual is (0, 0).
3. When the second instrument is (2, 2), both give equal exposures only. (−300, −500) is not equal, so there is **no** solution. (−300, −300) is, so there are **many**: 300 of the first sold, or 150 of the second, or any mix. The determinant is zero in both cases, and it does not tell you which one you have. That is why the program also looks at the target.
4. The target moved by 0.0001 and the answer moved from (1, 1) to (0, 2). Real exposures are never known to four decimals, so in practice such a hedge is a guess.
5. The split turns (100, 50) into (200, 100). Then the purchase gives **(200, 110)**. If you had bought first, the split would have been applied to 60 instead of 50. The final count of B would still be 110 here, but only because B keeps its number; the same trade in A would come out doubled.
