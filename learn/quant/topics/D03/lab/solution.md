# Lab solution

```python
def integrate_curve(pieces):
    total, last = 0.0, pieces[0][0]
    for start, end, rate in pieces:
        if start != last or end <= start:
            raise ValueError(f"gap, overlap or bad interval at {start}")
        total += rate * (end - start)
        last = end
    return total

def midpoint(f, a, b, n):
    h = (b - a) / n
    return h * sum(f(a + (i + 0.5) * h) for i in range(n))

def triangle(x):
    return 0.0 if x < 0 or x > 4 else (0.5 * x if x <= 1 else (4 - x) / 6)

curve = [(0, 0.5, 0.04), (0.5, 2, 0.05), (2, 3, 0.06)]
print("curve, exact:   ", round(integrate_curve(curve), 6))
print("curve, midpoint:", round(sum(midpoint(lambda t: r, a, b, 1) for a, b, r in curve), 6))

mean = lambda n: midpoint(lambda x: x * triangle(x), 0, 1, n) + midpoint(lambda x: x * triangle(x), 1, 4, n)
print("mean of the triangle, split at 1:", [round(mean(n), 5) for n in (2, 20, 200)])

for n in (3, 6):
    whole = midpoint(triangle, 0, 4, n)
    parts = midpoint(triangle, 0, 1, n // 3) + midpoint(triangle, 1, 4, 2 * n // 3)
    print(f"area with {n} slices: not split {whole:.4f}   split at 1: {parts:.4f}")

try:
    integrate_curve([curve[0], curve[2]])
except ValueError as e:
    print("refused:", e)
```

```text
curve, exact:    0.155
curve, midpoint: 0.155
mean of the triangle, split at 1: [1.75, 1.6675, 1.66667]
area with 3 slices: not split 1.0370   split at 1: 1.0000
area with 6 slices: not split 1.0370   split at 1: 1.0000
refused: gap, overlap or bad interval at 2
```

1. and 2. 0.04 × 0.5 + 0.05 × 1.5 + 0.06 × 1 = **0.155**. On a flat piece the midpoint rule is exact, so one slice for each piece is enough.
3. The two triangles have areas 0.25 and 0.75, together 1. For the mean, the left part gives ∫ 0.5x² = 1/6 and the right part ∫ x(4 − x)/6 = 1.5. Together 5/3 = 1.6667. The numerical answer needs more slices here, because x times the density is **curved**.
4. Split at the corner, the area is right with only 3 slices. Without the split it is 1.037 with 3 slices **and still 1.037 with 6**. More slices did not help, because a slice still sits across the corner. Doubling the work is not a cure when the points are in the wrong place.
5. The code refuses: the second piece should begin at 0.5 and begins at 2. Without the check it would return 0.08, a perfectly normal-looking number.
