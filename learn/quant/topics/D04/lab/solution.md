# Lab solution

```python
import math
import numpy as np

def dot(a, b):
    if a.keys() != b.keys():
        raise ValueError("names differ")
    return sum(a[k] * b[k] for k in a)

def nearest_centre(point, centres, scales):
    far = lambda c: math.sqrt(sum(((p - q) / s) ** 2 for p, q, s in zip(point, c, scales)))
    return min(range(len(centres)), key=lambda i: far(centres[i]))

units, price = {"X": 10, "Y": -5, "Z": 20}, {"X": 50, "Y": 200, "Z": 10}
print("net", dot(units, price), "  gross", sum(abs(units[k]) * price[k] for k in units))
try:
    dot(units, {"X": 50, "Y": 200})
except ValueError as e:
    print("refused:", e)

shares = {"A": (1.0, 100), "B": (1.1, 900), "C": (0.2, 120), "D": (0.3, 880)}
for name, scales in (("raw", (1, 1)), ("scaled", (0.2, 400))):
    centres = [shares["A"], shares["D"]]                 # two shares as a start
    for _ in range(10):
        group = {k: nearest_centre(p, centres, scales) for k, p in shares.items()}
        centres = [tuple(sum(v) / len(v) for v in zip(*(shares[k] for k in group if group[k] == g))) for g in (0, 1)]
    print(name, [[k for k in group if group[k] == g] for g in (0, 1)])

M = np.array([[1, 0, 1], [2, 1, 3], [0, 4, 4]])          # third column = first + second
print("rank", np.linalg.matrix_rank(M))
```

```text
net -300   gross 1700
refused: names differ
raw [['A', 'C'], ['B', 'D']]
scaled [['A', 'B'], ['C', 'D']]
rank 2
```

1. and 2. 10 × 50 − 5 × 200 + 20 × 10 = **−300** net. Adding the sizes gives 500 + 1,000 + 200 = **1,700** gross. If the two lists have different names, the program stops. Two plain lists of numbers would have multiplied the wrong pairs without a word.
4. Raw numbers: trading volume differs by hundreds and sensitivity by less than 1, so only volume counts. The groups are {A, C} and {B, D}. After scaling, the groups are {A, B} and {C, D}. The shares did not change. Your units did.
5. The third instrument is the first plus the second, so every exposure it offers can already be built from the other two. The rank stays **2**. Three names in the list, two real choices.
