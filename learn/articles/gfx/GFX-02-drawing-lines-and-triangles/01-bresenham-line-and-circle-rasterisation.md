---
id: GFX-02.01
title: "Bresenham line and circle rasterisation"
level: L3
hard: false
prereqs: ["GFX-01.01"]
cues: ["Bresenham line algorithm", "midpoint line algorithm", "midpoint circle algorithm", "DDA line", "integer rasterisation", "octant symmetry", "Xiaolin Wu anti-aliased line"]
---

> [!story] Drawing perfect lines without a single float
> In 1962, Jack Bresenham at IBM needed to drive a mechanical pen plotter fast on primitive computers with *no floating-point unit*. By tracking how far the line drifts from pixel centres using a single **integer decision variable**, he turned line drawing into pure bit shifts and additions—still taught as one of the cleanest algorithms in CS!

![Triangle rasterisation grid highlighting pixel centers inside edge functions](img/overview.svg)

### Why naive slope (`y = mx + b`) and DDA fall short

- `y = round(m*x + b)` runs a float multiply and round per pixel (and breaks on steep lines $|m| > 1$, leaving gaps!).
- **DDA** adds `m` iteratively (`y += m`), avoiding multiplies—yet still uses floats and accumulates drift on long lines.

### Bresenham's integer line algorithm

Assume first the gentle first octant: $x_0 < x_1$, $0 \le dy \le dx$ where $dx = x_1 - x_0$ and $dy = y_1 - y_0$.

As $x$ steps by `+1` each column, the true line rises by $dy / dx \in [0, 1]$. So the next pixel is **either**:
- **East** `(x + 1, y)` (keep $y$ unchanged), OR
- **Northeast** `(x + 1, y + 1)` (bump $y$ by `+1`).

Which is closer to the true line? Measure the signed vertical distance from the **midpoint** $(x + 1, y + \frac{1}{2})$ to the implicit line equation $F(x, y) = dy(x - x_0) - dx(y - y_0) = 0$. Multiply everything by **`2`** to kill the fraction $\frac{1}{2}$ completely!

Start with initial integer error:

$$d_0 = 2\, dy - dx$$

At each step from $x_0$ to $x_1$:
- Plot `(x, y)`.
- If **`d > 0`**: step diagonally (`y += 1`) and adjust `d += 2 * (dy - dx)`.
- Else: stay on the same row and adjust `d += 2 * dy`.

```python
def bresenham_line(x0, y0, x1, y1):
    dx = abs(x1 - x0)
    dy = abs(y1 - y0)
    sx = 1 if x0 < x1 else -1
    sy = 1 if y0 < y1 else -1
    err = dx - dy              # unified all-8-octants integer form!
    pixels = []
    while True:
        pixels.append((x0, y0))
        if x0 == x1 and y0 == y1:
            break
        e2 = 2 * err
        if e2 > -dy:
            err -= dy
            x0 += sx
        if e2 < dx:
            err += dx
            y0 += sy
    return pixels
```

*(That unified 15-line version handles **all 8 octants**, vertical lines, horizontal lines, and reversed endpoints with zero division and zero floats!)*

### Midpoint circle algorithm (8-way symmetry!)

A circle $x^2 + y^2 - R^2 = 0$ centred at the origin only needs **one-eighth** computed (from top `(0, R)` to diagonal `x = y`)—every step `(x, y)` mirrors effortlessly into **all 8 octants** `(±x, ±y)` and `(±y, ±x)`!

Test the midpoint $(x + 1, y - \frac{1}{2})$ against $F(x, y) = x^2 + y^2 - R^2$:
- Start at `x = 0, y = R, d = 1 - R`.
- While `x <= y`: plot all 8 symmetric points!
  - If `d < 0` (midpoint inside circle): pick East $\to$ `d += 2*x + 3`.
  - Else (midpoint outside/on circle): pick Southeast $\to$ `d += 2*(x - y) + 5; y -= 1`.
  - Increment `x += 1`.

*(Want smooth anti-aliased lines? **Xiaolin Wu's algorithm** plots the two vertically adjacent pixels straddling the line with coverage weights `1 - frac(y)` and `frac(y)`—still $O(\text{length})$ and dramatically prettier!)*

> [!pause] Check your understanding
> Trace the first-octant Bresenham algorithm from `(0, 0)` to `(4, 2)` (`dx=4, dy=2, d0 = 2(2)-4 = 0`). Which `(x, y)` pixels are plotted?
>
> <details class="answer">
> <summary>Show answer</summary>
> Start `(0,0), d=0` ($\le 0 \to d = 0+4=4$). Next `(1,0), d=4` ($> 0 \to y=1, d=4-4=0$). Next `(2,1), d=0` ($\le 0 \to d=4$). Next `(3,1), d=4` ($> 0 \to y=2, d=0$). End `(4,2)`. Pixels: **`(0,0), (1,0), (2,1), (3,1), (4,2)`**! (Perfect symmetric slope $1/2$!)
> </details>
