---
id: ADV-04.03
title: "From program to constraints: arithmetic circuits, R1CS and QAP"
level: L6
hard: true
prereqs: []
cues: ["arithmetic circuit", "R1CS", "QAP", "flattening", "witness vector", "x^3 + x + 5"]
---

How do you turn ordinary code—like **`x^3 + x + 5 == 35`** (Vitalik Buterin's classic example!)—into polynomial equations?

### Step 1: Flatten to elementary gates (each has ONE multiplication!)

Introduce intermediate wires `sym_1`, `y`, `sym_2`:

```text
sym_1 = x * x
y     = sym_1 * x
sym_2 = y + x
out   = sym_2 + 5   (public assertion: out == 35)
```

For secret witness **`x = 3`**: the full **witness vector** is:
$$\mathbf{w} = [1,\; \text{out},\; x,\; \text{sym}_1,\; y,\; \text{sym}_2] = [1,\; 35,\; 3,\; 9,\; 27,\; 30]$$

### Step 2: Rank-1 Constraint System (**`R1CS`**)

Encode every gate as a dot-product triple $(\mathbf{a}_i, \mathbf{b}_i, \mathbf{c}_i)$ enforcing:

$$(\mathbf{a}_i \cdot \mathbf{w}) \times (\mathbf{b}_i \cdot \mathbf{w}) = (\mathbf{c}_i \cdot \mathbf{w})$$

| Gate | Constraint | Left $\mathbf{a}$ | Right $\mathbf{b}$ | Output $\mathbf{c}$ |
|---|---|---|---|---|
| 1 | `x * x = sym_1` | `[0, 0, 1, 0, 0, 0]` | `[0, 0, 1, 0, 0, 0]` | `[0, 0, 0, 1, 0, 0]` |
| 2 | `sym_1 * x = y` | `[0, 0, 0, 1, 0, 0]` | `[0, 0, 1, 0, 0, 0]` | `[0, 0, 0, 0, 1, 0]` |
| 3 | `(y + x) * 1 = sym_2` | `[0, 0, 1, 0, 1, 0]` | `[1, 0, 0, 0, 0, 0]` | `[0, 0, 0, 0, 0, 1]` |
| 4 | `(sym_2 + 5) * 1 = out` | `[5, 0, 0, 0, 0, 1]` | `[1, 0, 0, 0, 0, 0]` | `[0, 1, 0, 0, 0, 0]` |

*(Remember: checking **additions** costs zero extra constraints—they fold linearly into $\mathbf{a}$, $\mathbf{b}$, or $\mathbf{c}$! Only **multiplications** count as gates!)*

### Step 3: Quadratic Arithmetic Program (**`QAP`**)

Instead of checking 4 (or 4,000,000!) separate constraints one by one, **Lagrange-interpolate** each column across $x = 1, 2, 3, 4$ into polynomials $A_k(x), B_k(x), C_k(x)$! Then define:

$$A(x) = \sum w_k A_k(x), \quad B(x) = \sum w_k B_k(x), \quad C(x) = \sum w_k C_k(x)$$

**ALL $m$ constraints hold simultaneously IF AND ONLY IF** the target vanishing polynomial $Z(x) = (x - 1)(x - 2)\cdots(x - m)$ divides **$A(x)B(x) - C(x)$** with **zero remainder**:

$$A(x) \cdot B(x) - C(x) = H(x) \cdot Z(x)!$$

### Verifying `x^3 + x + 5 == 35` as R1CS in Python

```python
# For learning only: verifies the classic Vitalik R1CS for x^3 + x + 5 = 35!
def dot(a, b):
    return sum(x * y for x, y in zip(a, b))

# w = [1, out, x, sym1, y, sym2]
A = [
    [0, 0, 1, 0, 0, 0],  # x
    [0, 0, 0, 1, 0, 0],  # sym1
    [0, 0, 1, 0, 1, 0],  # x + y
    [5, 0, 0, 0, 0, 1],  # 5 + sym2
]
B = [
    [0, 0, 1, 0, 0, 0],  # x
    [0, 0, 1, 0, 0, 0],  # x
    [1, 0, 0, 0, 0, 0],  # 1
    [1, 0, 0, 0, 0, 0],  # 1
]
C = [
    [0, 0, 0, 1, 0, 0],  # sym1
    [0, 0, 0, 0, 1, 0],  # y
    [0, 0, 0, 0, 0, 1],  # sym2
    [0, 1, 0, 0, 0, 0],  # out
]

def check_r1cs(w):
    return [dot(a, w) * dot(b, w) == dot(c, w) for a, b, c in zip(A, B, C)]

w_valid = [1, 35, 3, 9, 27, 30]
w_fake  = [1, 35, 4, 16, 64, 68]
print("Valid witness x=3:", check_r1cs(w_valid))
print("Fake  witness x=4:", check_r1cs(w_fake))
```

```output
Valid witness x=3: [True, True, True, True]
Fake  witness x=4: [True, True, True, False]
```

### Check yourself

<details class="answer">
<summary>In R1CS/QAP arithmetization, why are additions nearly "free" while multiplications are expensive?</summary>

Additions fold directly into the linear combination coefficients of $\mathbf{a}_i, \mathbf{b}_i, \mathbf{c}_i$ without adding new constraint rows, whereas every non-linear **multiplication** requires its own R1CS constraint gate and raises the polynomial degree!
</details>
